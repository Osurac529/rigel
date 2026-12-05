#pragma once

#include <filesystem>

namespace rigel {

namespace geometry {

class Geometry;

}

namespace graphics {

class CPUMaterial;

}

namespace asset {

class AssetExporter {
public:
  AssetExporter() = delete;

  static void Export(
      const std::filesystem::path &path,
      const geometry::Geometry &geometry,
      const graphics::CPUMaterial &material);
};

} // namespace asset

} // namespace rigel
