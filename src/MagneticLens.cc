/*
 * This function generates "axially symmetric Gaussian field" near the optical axis.
 * With dz = z - z0, Bz = B0 exp(-dz^2/(2 sigma^2)) to zeroth order in radius.
 * The condition div B = 0 gives Br = -(r/2) dBz/dz to first order in radius.
 * Substituting the Gaussian derivative gives Bx = x dz Bz/(2 sigma^2) and
 * By = y dz Bz/(2 sigma^2). The bore volume defines the field's extent.
 *
 * B. Nash, Solenoid Fringe Optics, SLAC-AP-136, section 1, equations (3)-(8).
 * https://inspirehep.net/files/26dd27efcdae7e4fc724569146ce4b52
 *
 * Magnetic lens overview
 * https://www.sciencedirect.com/topics/physics-and-astronomy/magnetic-lens
 * 
 * This makes Gaussian form approximation about magnetic lens, 
 * actual magnetic field form is slightly differ from this approxiation 
 * but I use Gaussian distribution form because it is easy to build.
 */
#include "MagneticLens.hh"
#include "G4SystemOfUnits.hh"

#include <cmath>

MagneticLens::MagneticLens(
                            G4double B0,        // Magnetic field
                            G4double sigma,     // Spatial dispersion of magnetic field
                            G4double z0         // center of lens
                        ): 
                        G4MagneticField(),      // magnetic field x y z
                        fB0(B0),                // magnetic field intensity
                        fSigma(sigma),
                        fZ0(z0)
{
}

void MagneticLens::GetFieldValue(
    const G4double point[4],                    // field x y z vector + intensity
    G4double* Bfield
) const
{
    G4double x = point[0];
    G4double y = point[1];
    G4double z = point[2] - fZ0;

    G4double sigma2 = fSigma * fSigma;

    // Axial magnetic field
    G4double Bz = fB0 * std::exp(-z * z / (2.0 * sigma2));

    // Radial fringe field components
    G4double Bx = x * z * Bz / (2.0 * sigma2);

    G4double By = y * z * Bz / (2.0 * sigma2);

    // Return magnetic field vector
    Bfield[0] = Bx;
    Bfield[1] = By;
    Bfield[2] = Bz;
}
