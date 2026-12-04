#pragma once

#include <filesystem>

namespace rigel {

namespace graphics {

class CPUMaterial;

}

namespace geometry {

class Geometry;

struct GeometryExporter {
  struct Options {
    // if the format supports binary use it
    bool binary = true;
  };

  GeometryExporter() = delete;

  static void
  Export(const std::filesystem::path &path, const Geometry &geometry, const Options &options = {});

  static void Export(
      const std::filesystem::path &path,
      const Geometry &geometry,
      const graphics::CPUMaterial &material,
      const Options &options = {});
};

} // namespace geometry

} // namespace rigel
