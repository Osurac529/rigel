#pragma once

#include <filesystem>

namespace rigel::mesh {

class Geometry;

class MeshImporter {
public:
  MeshImporter() = delete;

  static Geometry Import(const std::filesystem::path &path);
};

} // namespace rigel::mesh
