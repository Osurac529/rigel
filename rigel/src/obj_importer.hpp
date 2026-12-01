#pragma once

#include <filesystem>

namespace rigel::mesh {

class Mesh;

Mesh ImportOBJ(const std::filesystem::path &path);

} // namespace rigel::mesh
