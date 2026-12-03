#include "rigel/geometry/geometry_exporter.hpp"

#include "rigel/exception.hpp"
#include "rm_exporter.hpp"

namespace rigel::geometry {

void GeometryExporter::Export(
    const std::filesystem::path &path,
    const Geometry &geometry,
    const GeometryExporter::Options &) {
  const std::string extension = path.extension().generic_string();

  if (".rm" == extension) {
    ExportRigelMesh(path, geometry);
  } else {
    throw Exception("Unknown geometry export extension: " + extension);
  }
}

} // namespace rigel::geometry
