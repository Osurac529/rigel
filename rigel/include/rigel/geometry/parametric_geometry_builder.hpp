#pragma once

#include <cstdint>

#include "rigel/math/math.hpp"

namespace rigel::geometry {

class Geometry;

struct ParametricGeometryBuilder {
  struct Options {
    bool texture_coordinates = false;
    bool normals = false;
    bool tangents = false; // requires texture_coordinates and normals
  };

  ParametricGeometryBuilder() = delete;

  // static Mesh BuildSphere(float radius, std::uint32_t subdivisions);

  [[nodiscard]] static Geometry
  BuildCube(const math::vec3f &size = math::vec3f{1, 1, 1}, const Options &options = {});

  [[nodiscard]] static Geometry BuildCube(const Options &options);
};

} // namespace rigel::geometry
