#ifndef ImageTarget_h
#define ImageTarget_h 1

#include "globals.hh"
#include <vector>

class G4LogicalVolume;
class G4Material;
class G4VisAttributes;

// tileThickness is the common full thickness, including the vacuum pixels.
// The material list runs from the brightest nontransparent pixel to the darkest.
G4LogicalVolume* BuildPNGTarget(const G4String& fileName, G4double pixelPitch,
    G4double tileThickness, G4double envelopeHalfThickness, G4Material* vacuum,
    const std::vector<G4Material*>& shadeMaterials, const G4VisAttributes* visibleStyle,
    G4bool checkOverlaps);

G4LogicalVolume* BuildMatrixTarget(const G4String& fileName, G4double pixelPitch,
    G4double tileThickness, G4double envelopeHalfThickness, G4Material* vacuum,
    const std::vector<G4Material*>& shadeMaterials, const G4VisAttributes* visibleStyle,
    G4bool checkOverlaps);

#endif
