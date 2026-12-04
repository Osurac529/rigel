#include "rigel/geometry/geometry_exporter.hpp"

#include "rigel/exception.hpp"
#include "rigel/graphics/material.hpp"
#include "rm_exporter.hpp"

namespace rigel::geometry {

void GeometryExporter::Export(
    const std::filesystem::path &path,
    const Geometry &geometry,
    const graphics::CPUMaterial &material,
    const GeometryExporter::Options &) {
  const std::string extension = path.extension().generic_string();

  if (".rm" == extension) {
    ExportRigelMesh(path, geometry, material);
  } else {
    throw Exception(
        "Unknown geometry export extension: " + extension + " from path: " + path.generic_string());
  }
}

} // namespace rigel::geometry
