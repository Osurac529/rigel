#include "rigel/geometry/geometry_importer.hpp"

#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"

#include "../import_export/obj_importer.hpp"

namespace rigel::geometry {

Geometry GeometryImporter::Import(const std::filesystem::path &path) {
  const std::filesystem::path extension = path.extension();

  if (".obj" == extension) {
    return obj::Import(path);
  }

  throw Exception(
      "Unknown geometry import extension: " + extension.generic_string() +
      " from path: " + path.generic_string());
}

} // namespace rigel::geometry
