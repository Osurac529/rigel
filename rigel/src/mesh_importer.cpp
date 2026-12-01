#include "rigel/mesh/mesh_importer.hpp"

#include "rigel/exception.hpp"
#include "rigel/mesh/mesh.hpp"

#include "obj_importer.hpp"

namespace rigel::mesh {

Mesh MeshImporter::Import(const std::filesystem::path &path) {
  const auto extension = path.extension();

  if (".obj" == extension) {
    return ImportOBJ(path);
  } else {
    throw Exception("No exporter for image extension: " + extension.string());
  }
}

} // namespace rigel::mesh
