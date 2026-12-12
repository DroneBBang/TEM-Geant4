#ifndef TEMOptics_h
#define TEMOptics_h 1

#include "globals.hh"

#include <optional>

namespace TEMOptics
{
struct MagneticField
{
    G4double peakField;
    G4double sigma;
    G4double principalPlaneOffset;
};

struct Ray
{
    G4double radius;
    G4double slope;  // dr/ds, with s increasing along the beam
};

struct RayTrace
{
    Ray exit;
    G4double maxRadius;
};

MagneticField CalculateMagneticField(const char* lensName, G4double kineticEnergy, G4double focalLength,
                                     G4double fieldHalfLength, G4double fieldExtentInSigmas);

                                     
RayTrace TraceLens(const MagneticField& field, G4double kineticEnergy, G4double fieldHalfLength, Ray ray);


G4double CalculateBoreRadius(const char* lensName, G4double focalLength, std::optional<G4double> fNumber,
                            G4double minimumRadius, G4double beamRadius,
                            G4double clearanceFactor, G4double clearanceMargin);
}

#endif
