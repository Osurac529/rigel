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
};

} // namespace geometry

} // namespace rigel
