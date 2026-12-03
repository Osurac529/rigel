#pragma once

#include <filesystem>

namespace rigel::geometry {

class Geometry;

struct GeometryExporter {
  struct Options {
    // if the format supports binary use it
    bool binary = true;
  };

  GeometryExporter() = delete;

  static void
  Export(const std::filesystem::path &path, const Geometry &geometry, const Options &options = {});
};

} // namespace rigel::geometry
