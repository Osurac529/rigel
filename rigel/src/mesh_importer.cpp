#include "rigel/geometry/mesh_importer.hpp"

#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"

#include "obj_importer.hpp"

namespace rigel::mesh {

Geometry MeshImporter::Import(const std::filesystem::path &path) {
  const auto extension = path.extension();

  if (".obj" == extension) {
    return ImportOBJ(path);
  } else {
    throw Exception("No exporter for image extension: " + extension.string());
  }
}

} // namespace rigel::mesh
