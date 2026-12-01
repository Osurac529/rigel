#pragma once

#include <filesystem>

namespace rigel::mesh {

class Mesh;

class MeshImporter {
public:
  MeshImporter() = delete;

  static Mesh Import(const std::filesystem::path &path);
};

} // namespace rigel::mesh
