#pragma once

#include <filesystem>

namespace rigel::mesh {

class Geometry;

Geometry ImportOBJ(const std::filesystem::path &path);

} // namespace rigel::mesh
