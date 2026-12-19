//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file DetectorConstruction.cc
/// \brief Implementation of the DetectorConstruction class
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
// 
// ------------------------------------------------------------------ TEM structure schematics -----------------------------------------------------
// 
//                          +┏━━┓----------------┏━━┓+                                                    +┏━━┓----------------┏┓+
//                        /  ┃    ┃ ============== ┃    ┃  \                                                /  ┃    ┃ ============== ┃┃
//                      /    ┃    ┃ ============== ┃    ┃     \                                          /     ┃    ┃ ============== ┃┃
//                    /      ┃    ┃ ============== ┃    ┃  \     \                                    /      / ┃    ┃ ============== ┃┃
//                  /       /┃    ┃ ============== ┃    ┃     \    +┏━┓---------------------┏━┓+    /    ┃    ┃ ============== ┃┃
//                /      /   ┃    ┃ ============== ┃    ┃        \ |┃  ┃ =================== ┃  ┃  /     - ┃    ┃ -------------- ┃┃
//              /     /      ┃    ┃ ============== ┃    ┃          |┃  ┃ =================== ┃  ┃    -     ┃    ┃ -------------- ┃┃
//            /    /         ┃    ┃ ============== ┃    ┃          |┃  ┃ =========┏┓------ ┃  ┃  -       ┃    ┃                ┃┃
//          (★)             ┃    ┃ ============== ┃    ┃          |┃  ┃ =========┃┃       ┃  ┃          ┃    ┃                ┃┃
//            \    \         ┃    ┃ ============== ┃    ┃          |┃  ┃ =========┗┛------ ┃  ┃  -       ┃    ┃                ┃┃
//              \     \      ┃    ┃ ============== ┃    ┃          |┃  ┃ =================== ┃  ┃    -     ┃    ┃ -------------- ┃┃
//                \      \   ┃    ┃ ============== ┃    ┃        / |┃  ┃ =================== ┃  ┃  \    -  ┃    ┃ -------------- ┃┃
//                  \       \┃    ┃ ============== ┃    ┃     /    +┗━┛---------------------┗━┛+    \    ┃    ┃ ============== ┃┃
//                    \      ┃    ┃ ============== ┃    ┃  /     /                                    \      \ ┃    ┃ ============== ┃┃
//                      \    ┃    ┃ ============== ┃    ┃     /                                          \     ┃    ┃ ============== ┃┃
//                        \  ┃    ┃ ============== ┃    ┃  /                                                \  ┃    ┃ ============== ┃┃
//                          +┗━━┛----------------┗━━┛+                                                    +┗━━┛----------------┗┛+
//  [ e-beam source ]       [ Lens1 ]                [ Lens2 ]        [ Lens3 ]     [ Target ]    [ Lens4 ]        [ Lens5 ]           [ Detector ]
// 
// 
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......


// Basement of Geant4 codes from "13th International Geant4 Tutorial in Korea 2026 (November 30, 2026 - December 4, 2026)"
// Basic Geant4 code form : https://github.com/asytov00/examplekorea

#include "DetectorConstruction.hh"

// ----Additional custom function for TEM build----
// Magfield inside of magnetic lens
#include "MagneticLens.hh"
// Parameter calculation about conversion from Optics to Magnetic lens.
#include "TEMOptics.hh"
// Target pattern generator from png image or matrix data set
#include "ImageTarget.hh"

#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4ExtrudedSolid.hh"
#include "G4Orb.hh"
#include "G4UImanager.hh"

//MODIFY - ADD FOR THE MAGNET VOLUME

#include "G4Tubs.hh"
#include "G4AutoDelete.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4UniformMagField.hh"
#include "G4FieldManager.hh"
#include "G4TransportationManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4SystemOfUnits.hh"

//MODIFY - ADD FOR FAST SIMULATION
/*
#include "FastSimModel.hh"
#include "G4Region.hh"
#include "G4RegionStore.hh"
*/

#include "G4LogicalVolume.hh"
#include "G4VisAttributes.hh"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

namespace
{
// Physical sizes and reference plane of the source, specimen and detector.
constexpr G4double sourceMarkerRadius = 2.*mm;
constexpr G4double targetZ = 0.*mm;
constexpr G4double targetHalfThickness = 2.5*mm;
constexpr G4double detectorHalfWidth = 250.*mm;
constexpr G4double detectorHalfThickness = 0.15*mm;

struct LensDesign
{
    const char* name;
    const char* boreName;
    G4double focalLength{};
    G4double minimumBoreRadius{};
    G4double wallThickness{};
    G4double ringHalfLength{};
    G4double fieldHalfLength{};
    std::optional<G4double> fNumber{};
    TEMOptics::MagneticField field{};
    G4double z{};
    G4double boreRadius{};
};

// Definition of Column data structure for containing source, lens and detector parameters
struct Column
{
    LensDesign lens1;
    LensDesign lens2;
    LensDesign lens3;
    LensDesign lens4;
    LensDesign lens5;
    DetectorConstruction::SourceParameters source;
    G4double detectorZ;
};

// Definitions of source, Lens, detector structure parameters with using c++ struct
Column DesignColumn()
{
    // Basic structure and E-beam parameters
    const G4double kineticEnergy = 200.*keV;
    const G4double targetBeamRadius = 23.*mm;
    const G4double fieldExtentInSigmas = 4.5;
    const G4double boreClearanceFactor = 1.2;
    const G4double boreClearanceMargin = 5.*mm;

    // Lens 1 - point-source collimator
    const G4double gapBetweenFirstTwoFields = 150.*mm;
    LensDesign lens1{"Lens1", "Lens1Bore"};
    lens1.focalLength = 1200.*mm;
    lens1.minimumBoreRadius = 0.*mm;
    lens1.wallThickness = 50.*mm;
    lens1.ringHalfLength = 20.*mm;
    lens1.fieldHalfLength = 450.*mm;
    lens1.fNumber = std::nullopt;
    lens1.field = TEMOptics::CalculateMagneticField(
        lens1.name, kineticEnergy, lens1.focalLength, lens1.fieldHalfLength, fieldExtentInSigmas);

    // Lens 2 - condenser
    LensDesign lens2{"Lens2", "Lens2Bore"};
    lens2.focalLength = 1550.*mm;
    lens2.minimumBoreRadius = 200.*mm;
    lens2.wallThickness = 100.*mm;
    lens2.ringHalfLength = 20.*mm;
    lens2.fieldHalfLength = 360.*mm;
    lens2.fNumber = std::nullopt;
    lens2.field = TEMOptics::CalculateMagneticField(
        lens2.name, kineticEnergy, lens2.focalLength, lens2.fieldHalfLength, fieldExtentInSigmas);

    // Lens 3 - target collimator
    const G4double gapBeforeTarget = 62.5*mm;
    LensDesign lens3{"Lens3", "Lens3Bore"};
    lens3.focalLength = 700.*mm;
    lens3.minimumBoreRadius = 0.*mm;
    lens3.wallThickness = 50.*mm;
    lens3.ringHalfLength = 20.*mm;
    lens3.fieldHalfLength = 1620.*mm;
    lens3.fNumber = std::nullopt;
    lens3.field = TEMOptics::CalculateMagneticField(
        lens3.name, kineticEnergy, lens3.focalLength, lens3.fieldHalfLength, fieldExtentInSigmas);

    // Lens 4 - projection expander
    LensDesign lens4{"Lens4", "Lens4Bore"};
    lens4.focalLength = 650.*mm;
    lens4.minimumBoreRadius = 0.*mm;
    lens4.wallThickness = 50.*mm;
    lens4.ringHalfLength = 20.*mm;
    lens4.fieldHalfLength = 427.5*mm;
    lens4.fNumber = std::nullopt;
    lens4.field = TEMOptics::CalculateMagneticField(
        lens4.name, kineticEnergy, lens4.focalLength, lens4.fieldHalfLength, fieldExtentInSigmas);

    // Lens 5 - projector
    const G4double projectionMagnification = 8.;
    const G4double gapBeforeDetector = 350.*mm;
    LensDesign lens5{"Lens5", "Lens5Bore"};
    lens5.focalLength = lens4.focalLength*projectionMagnification;
    lens5.minimumBoreRadius = 250.*mm;
    lens5.wallThickness = 50.*mm;
    lens5.ringHalfLength = 20.*mm;
    lens5.fieldHalfLength = 1575.*mm;
    lens5.fNumber = std::nullopt;
    lens5.field = TEMOptics::CalculateMagneticField(
        lens5.name, kineticEnergy, lens5.focalLength, lens5.fieldHalfLength, fieldExtentInSigmas);

    if (targetBeamRadius <= 0. || targetBeamRadius*projectionMagnification >= detectorHalfWidth) {
        throw std::invalid_argument("The illumination radius must be positive and its image must fit on the detector");
    }

    // Work upstream from the target. The condenser and target collimator share a focus.
    lens3.z = targetZ + targetHalfThickness + gapBeforeTarget + lens3.fieldHalfLength;
    lens2.z = lens3.z + lens3.field.principalPlaneOffset + lens3.focalLength
              + lens2.focalLength + lens2.field.principalPlaneOffset;
    lens1.z = lens2.z + lens2.fieldHalfLength + gapBetweenFirstTwoFields + lens1.fieldHalfLength;

    // The source is at the front focus. The illumination pair reduces the beam radius by f3/f2.
    const G4double sourceZ =
        lens1.z + lens1.field.principalPlaneOffset + lens1.focalLength;
    const G4double inputSlope =
        targetBeamRadius*lens2.focalLength/(lens3.focalLength*lens1.focalLength);

    // Object and image distances are measured from the front and rear principal planes.
    // Choose the object distance so M12 = 0 from the target to the detector entrance.
    const G4double imageDistance =
        lens5.fieldHalfLength + gapBeforeDetector - lens5.field.principalPlaneOffset;
    const G4double objectDistance = (lens4.focalLength + lens5.focalLength
                                     - imageDistance/projectionMagnification)/projectionMagnification;
    lens4.z = targetZ - objectDistance - lens4.field.principalPlaneOffset;
    lens5.z = lens4.z - lens4.field.principalPlaneOffset - lens4.focalLength
              - lens5.focalLength - lens5.field.principalPlaneOffset;
    const G4double detectorZ = lens5.z - lens5.fieldHalfLength - gapBeforeDetector - detectorHalfThickness;

    if (lens3.fieldHalfLength <=
        lens3.focalLength + lens3.field.principalPlaneOffset) {
        throw std::invalid_argument("Lens3 field must begin upstream of the condenser focus");
    }
    if (lens3.z - std::max(lens3.fieldHalfLength, lens3.ringHalfLength) <=
        targetZ + targetHalfThickness) {
        throw std::invalid_argument("Lens3 needs clearance in front of the specimen");
    }
    if (lens4.z + std::max(lens4.fieldHalfLength, lens4.ringHalfLength) >=
        targetZ - targetHalfThickness) {
        throw std::invalid_argument("Lens4 needs clearance behind the specimen");
    }
    const G4double projectionFocusZ =
        lens4.z - lens4.field.principalPlaneOffset - lens4.focalLength;
    if (lens5.z + lens5.fieldHalfLength >= projectionFocusZ) {
        throw std::invalid_argument("Lens5 field must begin downstream of the projection focus");
    }
    if (detectorZ + detectorHalfThickness >= lens5.z - std::max(lens5.fieldHalfLength, lens5.ringHalfLength)) {
        throw std::invalid_argument("Lens5 needs clearance in front of the detector");
    }

    // Propagate the edge of the beam to determine the required aperture of each bore.
    TEMOptics::Ray edge{0., inputSlope};
    G4double previousFieldExit = sourceZ;
    G4double previousSolidExit = sourceZ - sourceMarkerRadius;
    LensDesign* const lenses[]{&lens1, &lens2, &lens3, &lens4, &lens5};
    for (LensDesign* lens : lenses) {
        if (!std::isfinite(lens->ringHalfLength) || lens->ringHalfLength <= 0. ||
            !std::isfinite(lens->wallThickness) || lens->wallThickness <= 0.) {
            throw std::invalid_argument(std::string(lens->name) + " has invalid ring dimensions");
        }
        const G4double solidHalfLength = std::max(lens->fieldHalfLength, lens->ringHalfLength);
        if (previousSolidExit <= lens->z + solidHalfLength) {
            throw std::invalid_argument(std::string(lens->name) + " overlaps the upstream element");
        }
        edge.radius += edge.slope*(previousFieldExit - (lens->z + lens->fieldHalfLength));
        const TEMOptics::RayTrace trace =
            TEMOptics::TraceLens(lens->field, kineticEnergy, lens->fieldHalfLength, edge);
        edge = trace.exit;

        lens->boreRadius = TEMOptics::CalculateBoreRadius(
            lens->name, lens->focalLength, lens->fNumber, lens->minimumBoreRadius, trace.maxRadius,
            boreClearanceFactor, boreClearanceMargin);
        previousFieldExit = lens->z - lens->fieldHalfLength;
        previousSolidExit = lens->z - solidHalfLength;
    }

    return {lens1, lens2, lens3, lens4, lens5,
            {kineticEnergy, sourceZ, std::atan(inputSlope)}, detectorZ};
}

const Column& GetColumn()
{
    // Share one calculated design between geometry, magnetic fields and the source.
    static const Column column = DesignColumn();
    return column;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// Print lens parameters in command lines
void PrintLensOptics(const LensDesign& lens)
{
    G4cout << lens.name << " | z = " << lens.z/mm << " mm, f = " << lens.focalLength/mm
           << " mm, sigma = " << lens.field.sigma/mm << " mm, B0 = " << lens.field.peakField/tesla
           << " T, bore radius = " << lens.boreRadius/mm << " mm, F-number = "
           << lens.focalLength/(2.*lens.boreRadius) << ", H1/H2 offset = "
           << lens.field.principalPlaneOffset/mm << " mm" << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// Function of generating magnetic field forms from lens's parameters struct data in "DetectorConstruction::ConstructSDandField()"
void AttachLensField(const LensDesign& lens)
{
    G4VPhysicalVolume* bore = G4PhysicalVolumeStore::GetInstance()->GetVolume(lens.boreName);
    // The field is evaluated in world coordinates.
    MagneticLens* field = new MagneticLens(lens.field.peakField, lens.field.sigma, bore->GetTranslation().z());
    G4FieldManager* fieldManager = new G4FieldManager(field);
    bore->GetLogicalVolume()->SetFieldManager(fieldManager, false);
    G4AutoDelete::Register(field);
}
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::DetectorConstruction()
{}

const DetectorConstruction::SourceParameters& DetectorConstruction::GetSourceParameters()
{
    return GetColumn().source;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    const Column& column = GetColumn();
    const LensDesign& lens1 = column.lens1;
    const LensDesign& lens2 = column.lens2;
    const LensDesign& lens3 = column.lens3;
    const LensDesign& lens4 = column.lens4;
    const LensDesign& lens5 = column.lens5;

    //Check overlap option
    G4bool checkOverlaps = true;

    //Materials
    G4NistManager* nist = G4NistManager::Instance();

    //MODIFY - CHANGE VACUUM TO AIR
    G4Material* world_mat = nist->FindOrBuildMaterial("G4_Galactic");       // vaccum
    //G4Material* world_mat = nist->FindOrBuildMaterial("G4_AIR");


    G4Material* silicon = nist->FindOrBuildMaterial("G4_Si");

    //World
    //MODIFY - DETERMINE DIMENSIONS with LENS POSITION and SIZES
    const G4double worldHalfWidth = std::max(1.*m, 100.*mm + std::max({
        detectorHalfWidth,
        lens1.boreRadius + lens1.wallThickness,
        lens2.boreRadius + lens2.wallThickness,
        lens3.boreRadius + lens3.wallThickness,
        lens4.boreRadius + lens4.wallThickness,
        lens5.boreRadius + lens5.wallThickness
    }));
    const G4double worldHalfLength =
        std::max(10.*m, std::max(std::abs(column.source.z), std::abs(column.detectorZ)) + 1.*m);
    G4Box* solidWorld = new G4Box("World", worldHalfWidth, worldHalfWidth, worldHalfLength);
    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, world_mat, "World");  
    G4VPhysicalVolume* physWorld = new G4PVPlacement
                                    (0,                    // no rotation
                                    G4ThreeVector(),       // centre position
                                    logicWorld,            // its logical volume
                                    "World",               // its name
                                    0,                     // its mother volume
                                    false,                 // no boolean operation
                                    0,                     // copy number
                                    checkOverlaps);        // overlaps checking
    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    // --------------- Electron point source ------------------------------------
    // The vacuum sphere marks the GPS point in the geometry view.
    G4Orb* solidBeam = new G4Orb("Beam", sourceMarkerRadius);
    G4LogicalVolume* logicBeam = new G4LogicalVolume(solidBeam, world_mat, "Beam");
    new G4PVPlacement(nullptr, G4ThreeVector(0., 0., column.source.z),
                      logicBeam, "Beam", logicWorld, false, 0, checkOverlaps);

    G4VisAttributes* beamVisAttribute = new G4VisAttributes(G4Colour(0.5, 0.5, 0.));
    beamVisAttribute->SetForceSolid(true);
    logicBeam->SetVisAttributes(beamVisAttribute);

    G4Material* steel = nist->FindOrBuildMaterial("G4_Fe");
    G4VisAttributes* ringVisAttribute = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5));
    ringVisAttribute->SetForceSolid(true);

    // --------------- Lens 1 - point-source collimator ------------------------------------
    {
        const G4double innerRadius = lens1.boreRadius;
        const G4double outerRadius = innerRadius + lens1.wallThickness;
        const G4double ringHalfLength = lens1.ringHalfLength;
        const G4double boreHalfLength = lens1.fieldHalfLength;
        const G4ThreeVector position(0., 0., lens1.z);

        G4Tubs* solidLens = new G4Tubs(lens1.name, innerRadius, outerRadius, ringHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicLens = new G4LogicalVolume(solidLens, steel, lens1.name);
        new G4PVPlacement(nullptr, position, logicLens, lens1.name, logicWorld, false, 0, checkOverlaps);
        logicLens->SetVisAttributes(ringVisAttribute);

        G4Tubs* solidBore = new G4Tubs(lens1.boreName, 0., innerRadius, boreHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicBore = new G4LogicalVolume(solidBore, world_mat, lens1.boreName);
        new G4PVPlacement(nullptr, position, logicBore, lens1.boreName, logicWorld, false, 0, checkOverlaps);
        logicBore->SetVisAttributes(G4VisAttributes::GetInvisible());
    }

    // --------------- Lens 2 - condenser ------------------------------------
    {
        const G4double innerRadius = lens2.boreRadius;
        const G4double outerRadius = innerRadius + lens2.wallThickness;
        const G4double ringHalfLength = lens2.ringHalfLength;
        const G4double boreHalfLength = lens2.fieldHalfLength;
        const G4ThreeVector position(0., 0., lens2.z);

        G4Tubs* solidLens = new G4Tubs(lens2.name, innerRadius, outerRadius, ringHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicLens = new G4LogicalVolume(solidLens, steel, lens2.name);
        new G4PVPlacement(nullptr, position, logicLens, lens2.name, logicWorld, false, 0, checkOverlaps);
        logicLens->SetVisAttributes(ringVisAttribute);

        G4Tubs* solidBore = new G4Tubs(lens2.boreName, 0., innerRadius, boreHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicBore = new G4LogicalVolume(solidBore, world_mat, lens2.boreName);
        new G4PVPlacement(nullptr, position, logicBore, lens2.boreName, logicWorld, false, 0, checkOverlaps);
        logicBore->SetVisAttributes(G4VisAttributes::GetInvisible());
    }

    // --------------- Lens 3 - target collimator ------------------------------------
    {
        const G4double innerRadius = lens3.boreRadius;
        const G4double outerRadius = innerRadius + lens3.wallThickness;
        const G4double ringHalfLength = lens3.ringHalfLength;
        const G4double boreHalfLength = lens3.fieldHalfLength;
        const G4ThreeVector position(0., 0., lens3.z);

        G4Tubs* solidLens = new G4Tubs(lens3.name, innerRadius, outerRadius, ringHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicLens = new G4LogicalVolume(solidLens, steel, lens3.name);
        new G4PVPlacement(nullptr, position, logicLens, lens3.name, logicWorld, false, 0, checkOverlaps);
        logicLens->SetVisAttributes(ringVisAttribute);

        G4Tubs* solidBore = new G4Tubs(lens3.boreName, 0., innerRadius, boreHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicBore = new G4LogicalVolume(solidBore, world_mat, lens3.boreName);
        new G4PVPlacement(nullptr, position, logicBore, lens3.boreName, logicWorld, false, 0, checkOverlaps);
        logicBore->SetVisAttributes(G4VisAttributes::GetInvisible());
    }

    // --------------- Target ------------------------------------

    G4Material* tungsten = nist->FindOrBuildMaterial("G4_W");

    //MODIFY - TRY TO ROTATE
    G4double angleX = 0.; //rad
    G4RotationMatrix* targetRotationMatrix = new G4RotationMatrix;
    targetRotationMatrix->rotateY(angleX);

    // Every specimen material uses the same red in the GUI.
    G4VisAttributes* targetVisAttribute = new G4VisAttributes(G4Colour(1., 0., 0.));
    targetVisAttribute->SetForceSolid(true);

    // Image specimen settings shared by the PNG and saved matrix blocks.
    const G4double imagePixelPitch = 0.32*mm;
    const G4double imageTileThickness = 0.75*um;  // Full thickness of every tile.
    G4Material* air = nist->FindOrBuildMaterial("G4_AIR");
    G4Material* lithiumHydride = nist->FindOrBuildMaterial("G4_LITHIUM_HYDRIDE");
    G4Material* flesh = nist->FindOrBuildMaterial("G4_ADIPOSE_TISSUE_ICRP");
    G4Material* sugar = nist->FindOrBuildMaterial("G4_SUCROSE");
    G4Material* carbon = nist->FindOrBuildMaterial("G4_C");
    G4Material* teflon = nist->FindOrBuildMaterial("G4_TEFLON");
    G4Material* silica = nist->FindOrBuildMaterial("G4_SILICON_DIOXIDE");
    G4Material* titanium = nist->FindOrBuildMaterial("G4_Ti");

    // Material number and Geant4 density in g/cm^3.
    // The order follows the measured detector signal at 200 keV, from light to dark.
    // Level 0 is the existing G4_Galactic vacuum.
    const std::vector<G4Material*> shadeMaterials = {
        air,            //  1   0.0012
        lithiumHydride, //  2   0.82
        flesh,          //  3   0.95
        sugar,          //  4   1.58
        carbon,         //  5   2.00
        teflon,         //  6   2.20
        silica,         //  7   2.32
        silicon,        //  8   2.33
        titanium,       //  9   4.54
        tungsten        // 10  19.30
    };

    // Uncomment one complete target block and comment out the other two.

    // --------------- Target generation method 1 - original tungsten F shape target pattern -------------------
    
    // // Clockwise F outline seen from +z. One grid unit is one 5 mm stroke.
    // std::vector<G4TwoVector> targetOutline = {
    //     {-2., -3.}, {-2., 3.}, {2., 3.}, {2., 2.}, {-1., 2.},
    //     {-1., 0.5}, {1.5, 0.5}, {1.5, -0.5}, {-1., -0.5}, {-1., -3.}
    // };
    // for (G4TwoVector& vertex : targetOutline) vertex *= 5.*CLHEP::mm;

    // G4ExtrudedSolid* solidTarget = new G4ExtrudedSolid("Target", targetOutline, targetHalfThickness,
    //                                         G4TwoVector(), 1., G4TwoVector(), 1.);
    // G4LogicalVolume* logicTarget = new G4LogicalVolume(solidTarget,
    //                                    tungsten,
    //                                    "Target");
    // logicTarget->SetVisAttributes(targetVisAttribute);
    // const char* detectorImage = "planar_detector";          // set detection file name
    // const char* detectorColorMap = "defaultLinearColorMap";
    // const char* imageEvents = "250000";

    // --------------- Target generation method 2 - PNG image based target ------------------------------------
    
    G4LogicalVolume* logicTarget =
        BuildPNGTarget("docs/pump-1.png", imagePixelPitch, imageTileThickness,
                       targetHalfThickness, world_mat, shadeMaterials, targetVisAttribute, checkOverlaps);
    const char* detectorImage = "planar_detector";          // set detection file name
    const char* detectorColorMap = "temGrayscale";
    const char* imageEvents = "850000";
    
    /* You can change reference image file with changing file path in code*/

    // --------------- Target generation method 3 - target mapping based saved matrix ---------------------------
    
    // G4LogicalVolume* logicTarget =
    //     BuildMatrixTarget("docs/speaki-3.matrix", imagePixelPitch, imageTileThickness,
    //                       targetHalfThickness, world_mat, shadeMaterials, targetVisAttribute, checkOverlaps);
    // const char* detectorImage = "planar_detector";          // set detection file name
    // const char* detectorColorMap = "temGrayscale";
    // const char* imageEvents = "850000";
    


    // -------------------------------------------------------------------------------------------


    G4ThreeVector posTarget(0., 0., targetZ);
    new G4PVPlacement(targetRotationMatrix,
                      posTarget,
                      logicTarget,
                      "Target",
                      logicWorld,
                      false,
                      0,
                      checkOverlaps);


    // --------------- Lens 4 - projection expander ------------------------------------
    {
        const G4double innerRadius = lens4.boreRadius;
        const G4double outerRadius = innerRadius + lens4.wallThickness;
        const G4double ringHalfLength = lens4.ringHalfLength;
        const G4double boreHalfLength = lens4.fieldHalfLength;
        const G4ThreeVector position(0., 0., lens4.z);

        G4Tubs* solidLens = new G4Tubs(lens4.name, innerRadius, outerRadius, ringHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicLens = new G4LogicalVolume(solidLens, steel, lens4.name);
        new G4PVPlacement(nullptr, position, logicLens, lens4.name, logicWorld, false, 0, checkOverlaps);
        logicLens->SetVisAttributes(ringVisAttribute);

        G4Tubs* solidBore = new G4Tubs(lens4.boreName, 0., innerRadius, boreHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicBore = new G4LogicalVolume(solidBore, world_mat, lens4.boreName);
        new G4PVPlacement(nullptr, position, logicBore, lens4.boreName, logicWorld, false, 0, checkOverlaps);
        logicBore->SetVisAttributes(G4VisAttributes::GetInvisible());
    }

    // --------------- Lens 5 - projector ------------------------------------
    {
        const G4double innerRadius = lens5.boreRadius;
        const G4double outerRadius = innerRadius + lens5.wallThickness;
        const G4double ringHalfLength = lens5.ringHalfLength;
        const G4double boreHalfLength = lens5.fieldHalfLength;
        const G4ThreeVector position(0., 0., lens5.z);

        G4Tubs* solidLens = new G4Tubs(lens5.name, innerRadius, outerRadius, ringHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicLens = new G4LogicalVolume(solidLens, steel, lens5.name);
        new G4PVPlacement(nullptr, position, logicLens, lens5.name, logicWorld, false, 0, checkOverlaps);
        logicLens->SetVisAttributes(ringVisAttribute);

        G4Tubs* solidBore = new G4Tubs(lens5.boreName, 0., innerRadius, boreHalfLength, 0., 360.*deg);
        G4LogicalVolume* logicBore = new G4LogicalVolume(solidBore, world_mat, lens5.boreName);
        new G4PVPlacement(nullptr, position, logicBore, lens5.boreName, logicWorld, false, 0, checkOverlaps);
        logicBore->SetVisAttributes(G4VisAttributes::GetInvisible());
    }

    // Print optical parameters of each lens
    PrintLensOptics(lens1);
    PrintLensOptics(lens2);
    PrintLensOptics(lens3);
    PrintLensOptics(lens4);
    PrintLensOptics(lens5);
    G4cout << "TEM point source at z = " << column.source.z/mm << " mm, cone half-angle = "
           << column.source.coneHalfAngle/deg << " deg, detector at z = " << column.detectorZ/mm
           << " mm" << G4endl;

    // --------------- Detector -----------------------------------
    //Setting detector position
    //MODIFY - CHANGE THE DETECTOR POSITION - BE CAREFUL WITH THE WORLD DIMENSIONS
    G4ThreeVector posDetector(0., 0., column.detectorZ);

    // Keep the scoring mesh and visualization aligned with the silicon volume.
    std::ostringstream detectorZ, detectorSize, detectorExtent;
    detectorZ << "temDetectorZ " << std::setprecision(12) << column.detectorZ/mm;
    detectorSize << "temDetectorSize " << std::setprecision(12)
                 << detectorHalfWidth/mm << ' ' << detectorHalfWidth/mm << ' ' << detectorHalfThickness/mm;
    const G4double displayHalfThickness = std::max(1.*mm, detectorHalfThickness);
    const G4double halfWidthMM = detectorHalfWidth/mm;
    detectorExtent << "temDetectorZExtent " << std::setprecision(12)
                   << (column.detectorZ - displayHalfThickness)/mm << ' '
                   << (column.detectorZ + displayHalfThickness)/mm;
    std::ostringstream detectorXYExtent;
    detectorXYExtent << "temDetectorXYExtent " << std::setprecision(12)
                     << -halfWidthMM << ' ' << halfWidthMM << ' ' << -halfWidthMM << ' ' << halfWidthMM;
    G4UImanager* ui = G4UImanager::GetUIpointer();
    ui->SetAlias(detectorZ.str().c_str());
    ui->SetAlias(detectorSize.str().c_str());
    ui->SetAlias(detectorExtent.str().c_str());
    ui->SetAlias(detectorXYExtent.str().c_str());
    ui->SetAlias((G4String("temDetectorImage ") + detectorImage).c_str());
    ui->SetAlias((G4String("temDetectorColorMap ") + detectorColorMap).c_str());
    ui->SetAlias((G4String("temImageEvents ") + imageEvents).c_str());

    //particle detector volume
    //MODIFY - CHANGE THE DETECTOR DIMENSIONS
    G4Box* detector = new G4Box("Detector",
                                detectorHalfWidth,
                                detectorHalfWidth,
                                detectorHalfThickness);
    
    //MODIFY - PUT ANOTHER MATERIAL
    G4LogicalVolume* logicDetector = new G4LogicalVolume(detector,
                                                         silicon,
                                                         "Detector");
    new G4PVPlacement(0, 
                      posDetector, 
                      logicDetector,
                      "Detector", 
                      logicWorld, 
                      false, 
                      0, 
                      checkOverlaps);

    //visualization attributes
    //MODIFY - CHANGE COLOR OF THE DETECTOR
    G4VisAttributes* detectorVisAttribute =
        new G4VisAttributes(G4Colour(0., 0., 1));
    detectorVisAttribute->SetForceSolid(true);
    logicDetector->SetVisAttributes(detectorVisAttribute);

//  MODIFY - ADD THE DIPOLE MAGNET VOLUME; STUDY THE CODE, TRY TO CHANGE
    /*
    G4double innerRadius = 0.*CLHEP::cm;
    G4double outerRadius = 30.*CLHEP::cm;
    G4double height = 25.*CLHEP::cm; // half-height
    G4double startAngle = 0.*CLHEP::deg;
    G4double spanningAngle = 360.*CLHEP::deg;

    G4ThreeVector posMagnet = G4ThreeVector(0., 0., 0.5*CLHEP::m);

    G4Tubs* magnet = new G4Tubs("Magnet",innerRadius,outerRadius,height,startAngle,spanningAngle);
    G4RotationMatrix *xRot = new G4RotationMatrix;
    xRot->rotateX(90.*CLHEP::deg);
    G4LogicalVolume* logicMagnet = new G4LogicalVolume(magnet,world_mat,"Magnet");
    new G4PVPlacement(xRot,posMagnet,logicMagnet,"Magnet",logicWorld,false,0,checkOverlaps);

    //visualization attributes
    G4VisAttributes* magnetVisAttribute =
        new G4VisAttributes(G4Colour(0., 1., 1, 0.3));//MODIFY - CHANGE OPACITY
                                                      //(HINT - COMPARE WITH THE PREVIOUS CASE)
    magnetVisAttribute->SetForceSolid(true);
    logicMagnet->SetVisAttributes(magnetVisAttribute);
    */
    
    //MODIFY - add G4region for fast simulation
    /*
    G4Region* regionFS = new G4Region("FastSim");
    regionFS->AddRootLogicalVolume(logicMagnet);
    */

    //always return the physical World
    return physWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ConstructSDandField()
{
       
    
    // MODIFY - CREATE AND ATTACH A SENSITIVE DETECTOR TO logicDetector
    
    // DetectorSensitiveDetector* detectorSD = new DetectorSensitiveDetector("DetectorSD");
    // G4SDManager::GetSDMpointer()->AddNewDetector(detectorSD);
    // SetSensitiveDetector("Detector", detectorSD);
    
    // DEFINE magnetic field form of lenses
    const Column& column = GetColumn();
    AttachLensField(column.lens1);
    AttachLensField(column.lens2);
    AttachLensField(column.lens3);
    AttachLensField(column.lens4);
    AttachLensField(column.lens5);

    /*
    G4double fieldValue = 0.5*CLHEP::tesla; //MODIFY THE MAGNETIC FIELD VALUE
    G4UniformMagField* myField = new G4UniformMagField(G4ThreeVector(0., fieldValue, 0.));
    G4FieldManager* fieldMgr =
        G4TransportationManager::GetTransportationManager()->GetFieldManager();
    G4LogicalVolume* logicBox1 = G4LogicalVolumeStore::GetInstance()->GetVolume("Magnet");
    G4FieldManager* localfieldMgr = new G4FieldManager(myField);
    logicBox1->SetFieldManager(localfieldMgr,true);
    fieldMgr->CreateChordFinder(myField);
    */


    //MODIFY - add Fast simulation mode
    /*
    G4RegionStore* regionStore = G4RegionStore::GetInstance();
    G4Region* regionFS = regionStore->GetRegion("FastSim");

    ///create the channeling model for this region
    FastSimModel* fastSimModel =
        new FastSimModel("FastSimModel", regionFS);
    */
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

