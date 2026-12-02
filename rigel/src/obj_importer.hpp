#pragma once

#include <filesystem>

namespace rigel::geometry {

class Geometry;

Geometry ImportOBJ(const std::filesystem::path &path);

} // namespace rigel::geometry
