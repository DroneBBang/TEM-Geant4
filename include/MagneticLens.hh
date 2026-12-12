
#ifndef MagneticLens_h
#define MagneticLens_h 1

#include "G4MagneticField.hh"
#include "globals.hh"

class MagneticLens : public G4MagneticField
{
public:
    MagneticLens(
        G4double B0,
        G4double sigma,
        G4double z0
    );

    ~MagneticLens() override = default;

    void GetFieldValue(
        const G4double point[4],
        G4double* Bfield
    ) const override;

private:
    G4double fB0;           // magnetic field
    G4double fSigma;        // Spatial dispersion of magnetic field
    G4double fZ0;           // center of lens
};

#endif
