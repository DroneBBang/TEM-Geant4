#include "ImageTarget.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4ios.hh"

#include <png.h>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>

/*
 * Build an image specimen from a PNG file or a saved matrix of material numbers.
 * DetectorConstruction supplies the pixel pitch, material list and common tile thickness.
 * Both inputs produce the same row-major map, so they share the geometry builder.
 *
 * For an 8-bit PNG pixel (R, G, B, A), the weighted gray value Y and opacity a
 * are normalized to the range [0, 1].
 *
 *   Y = (0.2126 R + 0.7152 G + 0.0722 B) / 255
 *   a = A / 255
 *   D = a (1 - Y)
 *
 * D is the darkness after compositing the pixel over white. For N materials,
 * a pixel with A > 0 gets material number 1 + round((N - 1) D).
 * Opaque white maps to the lightest level 1, and opaque black maps to N.
 * A pixel with A = 0 gets material number 0, which uses G4_Galactic.
 * The numbers select tiles. The detector signal comes from subsequent particle
 * transport and energy deposition in silicon.
 *
 * PNG decoding uses the libpng simplified read API.
 * https://www.libpng.org/pub/png/libpng-manual.txt
 */

namespace
{
// Owns the libpng read state so it is released on return and on any read error.
struct PNGReader
{
    png_image image{};
    ~PNGReader() { png_image_free(&image); }
};

struct ImageShades
{
    G4int columns = 0;
    G4int rows = 0;
    std::vector<G4int> cells;  // The entry at (row, col) is cells[row*columns + col].
};

G4String TargetFilePath(const G4String& fileName)
{
    // An explicit absolute path or an existing working-directory file takes priority.
    const std::filesystem::path path(fileName.c_str());
    if (path.is_absolute() || std::filesystem::exists(path)) {
        return fileName;
    }
    // CMake copies the supplied inputs into the build directory for runs from other locations.
    return (std::filesystem::path(TEM_TARGET_DATA_DIR)/path.filename()).string();
}

std::size_t PixelCount(const ImageShades& shades, const G4String& path)
{
    // Multiply in 64 bits before checking the limits for G4int indices and
    // the size of an RGBA buffer, which needs four bytes per pixel.
    const std::int64_t count = std::int64_t{shades.columns}*shades.rows;
    if (shades.columns <= 0 || shades.rows <= 0 ||
        count > std::numeric_limits<G4int>::max() ||
        static_cast<std::uint64_t>(count) > std::numeric_limits<std::size_t>::max()/4) {
        throw std::runtime_error(path + ": invalid image dimensions");
    }
    return static_cast<std::size_t>(count);
}

ImageShades ReadPNG(const G4String& path, G4int numberOfShades)
{
    PNGReader reader;
    png_image& image = reader.image;
    image.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&image, path.c_str())) {
        throw std::runtime_error(path + ": " + image.message);
    }

    // The header supplies the dimensions. Request 8-bit RGBA for the decoded pixels.
    ImageShades shades{static_cast<G4int>(image.width), static_cast<G4int>(image.height), {}};
    shades.cells.resize(PixelCount(shades, path));
    image.format = PNG_FORMAT_RGBA;
    std::vector<png_byte> pixels(shades.cells.size()*4);
    if (!png_image_finish_read(&image, nullptr, pixels.data(), 0, nullptr)) {
        throw std::runtime_error(path + ": " + image.message);
    }

    for (std::size_t pixel = 0; pixel < shades.cells.size(); ++pixel) {
        const png_byte* rgba = &pixels[pixel*4];
        if (rgba[3] == 0) continue;  // Index 0 is vacuum.

        // A smaller opacity moves the material number toward the light end of the list.
        const G4double luminance = (0.2126*rgba[0] + 0.7152*rgba[1] + 0.0722*rgba[2])/255.;
        const G4double darkness = (rgba[3]/255.)*(1. - luminance);
        shades.cells[pixel] = 1 + static_cast<G4int>(std::lround(darkness*(numberOfShades - 1)));
    }
    return shades;
}

ImageShades ReadMatrix(const G4String& path, G4int numberOfShades)
{
    // The first two integers give the width and height. 
    // Each following integer is already a material number, so the PNG conversion is skipped.
    std::ifstream input(path.c_str());
    ImageShades shades;
    if (!(input >> shades.columns >> shades.rows)) {
        throw std::runtime_error(path + ": expected the matrix width and height");
    }
    shades.cells.resize(PixelCount(shades, path));

    // Accept exactly one number in [0, N] per pixel, in rows from top to bottom.
    for (G4int& shade : shades.cells) {
        if (!(input >> shade) || shade < 0 || shade > numberOfShades) {
            throw std::runtime_error(path + ": expected one valid material number per pixel");
        }
    }
    G4String extra;
    if (input >> extra) {
        throw std::runtime_error(path + ": extra data after the last pixel");
    }
    return shades;
}

G4LogicalVolume* PlaceImageTarget(const ImageShades& shades, const G4String& path,
    G4double pixelPitch, G4double tileThickness, G4double envelopeHalfThickness, G4Material* vacuum,
    const std::vector<G4Material*>& shadeMaterials, const G4VisAttributes* visibleStyle,
    G4bool checkOverlaps)
{
    // Every pixel is a square of side pixelPitch and shares the same depth.
    // Keep the specimen inside the envelope with vacuum along the beam on both sides.
    const G4double tileHalfThickness = tileThickness/2.;
    if (!std::isfinite(pixelPitch) || pixelPitch <= 0. ||
        !std::isfinite(envelopeHalfThickness) || envelopeHalfThickness <= 0. ||
        !std::isfinite(tileHalfThickness) || tileHalfThickness <= 0. ||
        tileHalfThickness >= envelopeHalfThickness ||
        shadeMaterials.empty()) {
        throw std::invalid_argument("Image target needs a positive pixel pitch, a thickness inside the envelope and a material list");
    }

    // G4Box takes half-lengths along x, y and z.
    // https://geant4.web.cern.ch/documentation/dev/bfad_html/ForApplicationDevelopers/Detector/Geometry/geomSolids.html#box
    const G4double halfWidth = shades.columns*pixelPitch/2.;
    const G4double halfHeight = shades.rows*pixelPitch/2.;
    // SteppingAction uses the vacuum envelope's Target boundary to record incoming tracks.
    G4Box* targetBox = new G4Box("ImageTarget", halfWidth, halfHeight, envelopeHalfThickness);
    G4LogicalVolume* target = new G4LogicalVolume(targetBox, vacuum, "Target");
    target->SetVisAttributes(G4VisAttributes::GetInvisible());

    // The viewer shows the vacuum specimen box as a uniformly colored red slab.
    // DaughtersInvisible is a drawing attribute. 
    // Geant4 transport still uses the individual daughter volumes and their materials.
    G4Box* specimenBox = new G4Box("ImageTargetSpecimen", halfWidth, halfHeight, tileHalfThickness);
    G4LogicalVolume* specimen = new G4LogicalVolume(specimenBox, vacuum, "ImageTargetSpecimen");
    G4VisAttributes specimenStyle = visibleStyle ? *visibleStyle : G4VisAttributes();
    specimenStyle.SetDaughtersInvisible(true);
    specimen->SetVisAttributes(specimenStyle);
    new G4PVPlacement(nullptr, G4ThreeVector(), specimen, "ImageTargetSpecimen",
                      target, false, 0, checkOverlaps);

    // Every logical tile shares the same box. 
    // Material 0 fills transparent pixels with vacuum, and each other material has its own logical volume.
    const G4double tileHalfWidth = pixelPitch/2.;
    G4Box* tile = new G4Box("ImageTargetTile", tileHalfWidth, tileHalfWidth, tileHalfThickness);
    G4LogicalVolume* logicVacuumTile = new G4LogicalVolume(tile, vacuum, "ImageTargetVacuumTile");
    logicVacuumTile->SetVisAttributes(visibleStyle);
    std::vector<G4LogicalVolume*> tiles{logicVacuumTile};
    for (G4Material* material : shadeMaterials) {
        G4LogicalVolume* logicTile = new G4LogicalVolume(tile, material, "ImageTargetTile");
        logicTile->SetVisAttributes(visibleStyle);
        tiles.push_back(logicTile);
    }

    // A vacuum mother for each row keeps the tile overlap checks local to that row.
    // Place each row inside the specimen, then place the tiles inside that row.
    G4Box* rowBox = new G4Box("ImageTargetRow", halfWidth, tileHalfWidth, tileHalfThickness);
    std::vector<G4int> counts(tiles.size(), 0);
    for (G4int row = 0; row < shades.rows; ++row) {
        G4LogicalVolume* logicRow = new G4LogicalVolume(rowBox, vacuum, "ImageTargetRow");
        logicRow->SetVisAttributes(G4VisAttributes::GetInvisible());
        // Row 0 starts at the top, and Geant4 y increases upward.
        // Adding 0.5 places the row center half a pixel below its upper edge.
        const G4double y = halfHeight - (row + 0.5)*pixelPitch;
        new G4PVPlacement(nullptr, G4ThreeVector(0., y, 0.), logicRow, "ImageTargetRow",
                          specimen, false, row, checkOverlaps);

        for (G4int col = 0; col < shades.columns; ++col) {
            // Columns start at the left edge. 
            // The placement uses a shared logical tile, centered at z = 0, and the column supplies its copy number.
            const G4int shade = shades.cells[row*shades.columns + col];
            ++counts[shade];
            const G4double x = (col + 0.5)*pixelPitch - halfWidth;
            G4LogicalVolume* logicTile = tiles[shade];
            new G4PVPlacement(nullptr, G4ThreeVector(x, 0., 0.), logicTile, logicTile->GetName(),
                              logicRow, false, col, checkOverlaps);
        }
    }
    G4cout << "Image target " << path << ": " << shades.columns << " x " << shades.rows
           << ", pixel pitch " << pixelPitch/mm << " mm"
           << ", common tile thickness " << tileThickness/um << " um" << G4endl;
    G4cout << "Image target pixels: " << counts[0] << ' ' << vacuum->GetName();
    for (std::size_t shade = 1; shade < counts.size(); ++shade) {
        G4cout << ", " << counts[shade] << ' ' << shadeMaterials[shade - 1]->GetName();
    }
    G4cout << G4endl;
    return target;
}
}

// Build the target from decoded PNG pixels and return its outer Target logical volume. 
// DetectorConstruction places that volume in the TEM column.
G4LogicalVolume* BuildPNGTarget(const G4String& fileName, G4double pixelPitch,
    G4double tileThickness, G4double envelopeHalfThickness, G4Material* vacuum,
    const std::vector<G4Material*>& shadeMaterials, const G4VisAttributes* visibleStyle,
    G4bool checkOverlaps)
{
    const G4String path = TargetFilePath(fileName);
    return PlaceImageTarget(ReadPNG(path, static_cast<G4int>(shadeMaterials.size())), path,
                            pixelPitch, tileThickness, envelopeHalfThickness, vacuum,
                            shadeMaterials, visibleStyle, checkOverlaps);
}

// Build the same geometry from a saved map. 
// The matrix entries select the current materials supplied by DetectorConstruction.
G4LogicalVolume* BuildMatrixTarget(const G4String& fileName, G4double pixelPitch,
    G4double tileThickness, G4double envelopeHalfThickness, G4Material* vacuum,
    const std::vector<G4Material*>& shadeMaterials, const G4VisAttributes* visibleStyle,
    G4bool checkOverlaps)
{
    const G4String path = TargetFilePath(fileName);
    return PlaceImageTarget(ReadMatrix(path, static_cast<G4int>(shadeMaterials.size())), path,
                            pixelPitch, tileThickness, envelopeHalfThickness, vacuum,
                            shadeMaterials, visibleStyle, checkOverlaps);
}
