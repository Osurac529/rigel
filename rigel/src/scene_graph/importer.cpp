#include "rigel/scene_graph/importer.hpp"

#include "glb_importer.hpp"
#include "rigel/exception.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Group> Importer::Import(const std::filesystem::path &path) {
  const std::filesystem::path extension = path.extension();

  if (".glb" == extension) {
    return glb::Import(path);
  }

  throw Exception(
      "Unknown scene graph import extension: " + extension.generic_string() +
      " from path: " + path.generic_string());
}

} // namespace rigel::scene_graph
