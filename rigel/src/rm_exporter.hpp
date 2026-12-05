#pragma once

#include <filesystem>

namespace rigel {

namespace geometry {

class Geometry;

}

namespace graphics {

class CPUMaterial;

}

namespace rm {
void ExportRigelMesh(
    const std::filesystem::path &path,
    const geometry::Geometry &geometry,
    const graphics::CPUMaterial &material);

} // namespace rm

} // namespace rigel
