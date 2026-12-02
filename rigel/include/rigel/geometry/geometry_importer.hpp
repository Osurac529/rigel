#pragma once

#include <filesystem>

namespace rigel::geometry {

class Geometry;

class GeometryImporter {
public:
  GeometryImporter() = delete;

   [[nodiscard]] static Geometry Import(const std::filesystem::path &path);
};

} // namespace rigel::geometry
