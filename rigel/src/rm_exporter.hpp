#pragma once

#include <filesystem>

namespace rigel::geometry {

class Geometry;

void ExportRigelMesh(const std::filesystem::path &path, const Geometry &geometry);

} // namespace rigel::geometry
