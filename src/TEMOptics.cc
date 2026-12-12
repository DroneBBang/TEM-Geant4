#include "TEMOptics.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>

/*
 * Paraxial conversion from effective focal length to an axial Gaussian field.
 *
 * Let s increase along the beam (toward -z in DetectorConstruction).
 * The coordinate r is a signed transverse displacement in the rotating Larmor frame, 
 * so it can change sign when a ray crosses the axis.
 * For an axially symmetric magnetic lens,
 *
 *   d^2r/ds^2 + [Bz(s)/(2 B_rho)]^2 r = 0,    B_rho = p/|q|.
 *
 * See Khan and Jagannathan, sections 4-6, for the ray equation and its transfer matrix. 
 * The present model uses a Gaussian axial profile.
 * https://arxiv.org/abs/2009.13943
 *
 * If L is the bore half-length and U is the cutoff in units of sigma, 
 * then sigma = L/U and Bz = B0 exp(-u^2/2) with u = (s - s_center)/sigma.
 * Here B0 is the field at the lens center and k is dimensionless.
 * The equation integrated from -U to U is
 *
 *   d^2r/du^2 + k^2 exp(-u^2) r = 0,           k = B0 sigma/(2 B_rho).
 *
 * At the bore ends the transfer matrix maps (r, dr/ds)_in to (r, dr/ds)_out.
 * A parallel input ray gives A = M11 = r_out/r_in
 * and C = M21 = (dr/ds)_out/r_in.
 * Drifts leave C unchanged, so the effective focal length is f = -1/C.
 * The solver varies k to match this relation on the first focusing branch.
 *
 * See B. Wandell, Lenses and ray transfer, section 12.5.4.
 * https://wandell.github.io/FISE-git/chapters/optics-06-morelenses.html#effective-and-back-focal-lengths
 *
 * As a weak-lens check, keeping r constant in the integral for its slope
 * gives 1/f approx integral(Bz^2 ds)/(4 B_rho^2)
 *                 = B0^2 sigma sqrt(pi) erf(U)/(4 B_rho^2).
 * The numerical integration accounts for r changing through the field.
 */

namespace TEMOptics
{
namespace
{
G4double MagneticRigidity(G4double kineticEnergy)
{
    // The input is kinetic energy K. 
    // Substituting E = K + m_e c^2 into
    // E^2 = (pc)^2 + (m_e c^2)^2 gives pc = sqrt(K(K + 2 m_e c^2)).
    // Divide pc by |q|c to obtain B_rho = p/|q|. 
    // Geant4's eplus is |q| for an electron. 
    // B_rho sets how strongly a given field bends the beam.
    const G4double momentumTimesC = std::sqrt(kineticEnergy*(kineticEnergy + 2.*electron_mass_c2));
    return momentumTimesC/(eplus*c_light);
}

RayTrace TraceGaussian(G4double sigma, G4double extent, G4double dimensionlessField, Ray ray)
{
    // U = L/sigma   => distance border of bores
    // extent is U and dimensionlessField is k. 
    // Integrate from u(current location) = -U at the bore entrance to u = +U at its exit. 
    // Use at least 512 steps and keep du = 2U/steps at or below 0.02 to resolve the Gaussian along u.
    const G4int steps = std::max(512, static_cast<G4int>(std::ceil(2.*extent/0.02)));
    const G4double du = 2.*extent/steps;
    const G4double fieldSquared = dimensionlessField*dimensionlessField;

    // Fourth-order Runge-Kutta advances two first-order equations together
    // with v = dr/du = sigma*(dr/ds), they are dr/du = v and dv/du = -k^2 exp(-u^2)*r. 
    // Ray stores the slope with respect to s.
    G4double radius = ray.radius;
    G4double derivative = ray.slope*sigma;
    G4double maxRadius = std::abs(radius);
    for (G4int i = 0; i < steps; ++i) {
        const G4double start = -extent + i*du;
        const G4double middle = start + 0.5*du;
        const G4double end = start + du;

        // Multiplying these coefficients by r gives dv/du at each stage.
        const G4double startCoefficient = -fieldSquared*std::exp(-start*start);
        const G4double middleCoefficient = -fieldSquared*std::exp(-middle*middle);
        const G4double endCoefficient = -fieldSquared*std::exp(-end*end);

        // r1 ~ r4 estimate dr/du and d1 ~ d4 estimate dv/du. 
        // The stages use the start state, two midpoint predictions, then an end prediction.
        // Each prediction advances the start state using the preceding slope.
        const G4double r1 = derivative;
        const G4double d1 = startCoefficient*radius;
        const G4double r2 = derivative + 0.5*du*d1;
        const G4double d2 = middleCoefficient*(radius + 0.5*du*r1);
        const G4double r3 = derivative + 0.5*du*d2;
        const G4double d3 = middleCoefficient*(radius + 0.5*du*r2);
        const G4double r4 = derivative + du*d3;
        const G4double d4 = endCoefficient*(radius + du*r3);

        // For either state component y, apply the RK4 update
        // y_next = y + du*(slope1 + 2*slope2 + 2*slope3 + slope4)/6.
        radius += du*(r1 + 2.*r2 + 2.*r3 + r4)/6.;
        derivative += du*(d1 + 2.*d2 + 2.*d3 + d4)/6.;
        // Track the largest sampled distance from the axis for bore sizing.
        maxRadius = std::max(maxRadius, std::abs(radius));
    }
    // Return the exit ray in physical coordinates (r, dr/ds), plus max |r| sampled at the entrance and step endpoints.
    return {{radius, derivative/sigma}, maxRadius};
}

Ray ParallelRayResponse(G4double sigma, G4double extent, G4double field)
{
    // Probe the matrix with a parallel ray at r_in = 1 mm. Linearity makes the choice of height a normalization. 
    // The returned exit height and slope, each divided by r_in, give A and C for the trial strength k.
    return TraceGaussian(sigma, extent, field, {1.*mm, 0.}).exit;
}
}

// DesignColumn calls this once per lens. 
// MagneticLens uses the returned peakField (B0) and sigma. 
// DesignColumn uses the principal-plane offset to place the lens so that focal distances are measured from those planes.
MagneticField CalculateMagneticField(const char* lensName, G4double kineticEnergy, G4double focalLength,
                                     G4double fieldHalfLength, G4double fieldExtentInSigmas)
{
    // The fit assumes a moving electron, a positive (converging) focal length and a Gaussian with a positive physical and normalized half-length.
    // lensName identifies the input block in error messages.
    if (!std::isfinite(kineticEnergy) || kineticEnergy <= 0. ||
        !std::isfinite(focalLength) || focalLength <= 0. ||
        !std::isfinite(fieldHalfLength) || fieldHalfLength <= 0. ||
        !std::isfinite(fieldExtentInSigmas) || fieldExtentInSigmas <= 0.) {
        throw std::invalid_argument(std::string(lensName) +
                                    " needs positive, finite energy, focal length and field extent");
    }

    // The Gaussian reaches the bore ends at u = +/-U, so sigma = L/U.
    // Check the derived width and that the RK4 step count fits in G4int.
    const G4double sigma = fieldHalfLength/fieldExtentInSigmas;
    const G4double extent = fieldExtentInSigmas;
    if (!std::isfinite(sigma) || sigma <= 0. ||
        std::ceil(2.*extent/0.02) > std::numeric_limits<G4int>::max()) {
        throw std::invalid_argument(std::string(lensName) + " has a Gaussian extent outside the numerical range");
    }

    // scanStep sets the spacing between trial strengths k. 
    // For U < 1 the field acts over a shorter u interval, so scale this spacing by 1/U to keep changes in the product kU comparable.
    const G4double scanStep = 0.05/std::min(1., extent);
    if (!std::isfinite(scanStep)) {
        throw std::invalid_argument(std::string(lensName) + " has a Gaussian extent outside the numerical range");
    }
    // Focusing power is 1/f = -C. A more negative exit slope for the same positive r_in therefore means stronger focusing. 
    // Low and high bracket trial values of k. 
    // Slide the interval until the right sample stops improving on the middle sample, bracketing the first power maximum.
    G4double low = 0.;
    G4double high = 2.*scanStep;
    G4double middleSlope = ParallelRayResponse(sigma, extent, scanStep).slope;
    G4double rightSlope = ParallelRayResponse(sigma, extent, high).slope;
    while (rightSlope < middleSlope) {
        low += scanStep;
        high += scanStep;
        middleSlope = rightSlope;
        rightSlope = ParallelRayResponse(sigma, extent, high).slope;
    }
    // Refine the slope minimum with a ternary search. 
    // Compare the response at two interior points and retain the side with the lower slope.
    for (G4int i = 0; i < 40; ++i) {
        const G4double left = (2.*low + high)/3.;
        const G4double right = (low + 2.*high)/3.;
        if (ParallelRayResponse(sigma, extent, left).slope <
            ParallelRayResponse(sigma, extent, right).slope) {
            high = right;
        } else {
            low = left;
        }
    }
    // Keep the branch from k = 0 to the first maximum of -C. 
    // This selects the lowest field if stronger fields also give the requested focal length.
    high = (low + high)/2.;
    low = 0.;
    // For the 1 mm reference ray, slope_out = C*r_in = -r_in/f.
    // A target slope more negative than strongestSlope is out of reach on this branch. 
    // The message gives f_min = -r_in/strongestSlope in mm.
    const G4double desiredSlope = -1.*mm/focalLength;
    const G4double strongestSlope = ParallelRayResponse(sigma, extent, high).slope;
    if (strongestSlope > desiredSlope) {
        throw std::invalid_argument(std::string(lensName) +
            " needs a longer focal length or smaller sigma (minimum focal length for this sigma is " +
            std::to_string(-1.*mm/strongestSlope/mm) + " mm)");
    }
    // Bisect on k. 
    // If the slope is above the target, focusing is too weak and the root lies at a higher field. 
    // Otherwise lower the upper bound.
    for (G4int i = 0; i < 48; ++i) {
        const G4double middle = (low + high)/2.;
        if (ParallelRayResponse(sigma, extent, middle).slope > desiredSlope) {
            low = middle;
        } else {
            high = middle;
        }
    }

    // Field is the fitted k. 
    // Convert it back to B0 = 2*B_rho*k/sigma.
    // The same reference ray gives A = r_out/(1 mm).
    const G4double field = (low + high)/2.;
    const G4double matrixA = ParallelRayResponse(sigma, extent, field).radius/mm;
    const G4double peakField = 2.*MagneticRigidity(kineticEnergy)*field/sigma;

    // Symmetry gives M = P(h) F(f) P(h), where P(h) = [[1,h],[0,1]] is a drift 
    // and F(f) = [[1,0],[-1/f,1]] is the equivalent thin lens.
    // Multiplication gives A = 1 - h/f, hence h = f(1 - A) measured inward from each bore end. 
    // The signed offset from the center is L - h.
    // With the beam traveling along -z, H1 is at z_center + offset and H2 is at z_center - offset.
    const G4double principalPlaneOffset = fieldHalfLength - focalLength*(1. - matrixA);
    return {peakField, sigma, principalPlaneOffset};
}

RayTrace TraceLens(const MagneticField& field, G4double kineticEnergy, G4double fieldHalfLength, Ray ray)
{
    // The input ray is at the bore entrance. 
    // Normalize the fitted field back to k = B0*sigma/(2*B_rho) and set U = L/sigma. 
    // DesignColumn carries the exit ray toward the next bore and uses maxRadius to size this one. 
    // The fit and the aperture trace use the same Gaussian equation.
    const G4double dimensionlessField = field.peakField*field.sigma/(2.*MagneticRigidity(kineticEnergy));
    return TraceGaussian(field.sigma, fieldHalfLength/field.sigma, dimensionlessField, ray);
}

G4double CalculateBoreRadius(const char* lensName, G4double focalLength, std::optional<G4double> fNumber,
                            G4double minimumRadius, G4double beamRadius,
                            G4double clearanceFactor, G4double clearanceMargin)
{
    // minimumRadius is the mechanical lower bound. 
    // BeamRadius comes from TraceLens and represents the largest sampled |r| inside this bore.
    // Either can be zero, while a physical bore must have positive radius.
    if (!std::isfinite(minimumRadius) || minimumRadius < 0. ||
        !std::isfinite(beamRadius) || beamRadius < 0.) {
        throw std::invalid_argument(std::string(lensName) + " needs finite, nonnegative bore and beam radii");
    }
    if (!fNumber) {
        // Automatic sizing uses the larger of the mechanical minimum and the expanded beam envelope, 
        // R = max(R_min, factor*R_beam + margin).
        // The factor is dimensionless and the margin is a length.
        const G4double boreRadius = std::max(minimumRadius, clearanceFactor*beamRadius + clearanceMargin);
        if (!std::isfinite(boreRadius) || boreRadius <= 0. || boreRadius < beamRadius) {
            throw std::invalid_argument(std::string(lensName) + " needs a bore clearance that passes the beam");
        }
        return boreRadius;
    }
    if (!std::isfinite(*fNumber) || *fNumber <= 0.) {
        throw std::invalid_argument(std::string(lensName) + " needs a positive, finite F-number");
    }

    // A specified F-number sets the clear diameter through N = f/(2R).
    // Reject that aperture if it cannot pass the traced beam or if it is smaller than the mechanical minimum.
    const G4double boreRadius = focalLength/(2.*(*fNumber));
    if (!std::isfinite(boreRadius) || boreRadius <= 0. || boreRadius < std::max(minimumRadius, beamRadius)) {
        throw std::invalid_argument(std::string(lensName) +
                                    " F-number does not provide the required bore clearance");
    }
    return boreRadius;
}
}
