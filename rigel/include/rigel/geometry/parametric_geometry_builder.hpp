#pragma once

#include <cstdint>

#include "rigel/math/math.hpp"

namespace rigel::geometry {

class Geometry;

struct ParametricGeometryBuilderOptions {
  bool texture_coordinates = false;
  bool normals = false;
  bool tangents = false; // requires texture_coordinates and normals
};

struct ParametricGeometryBuilder {
  ParametricGeometryBuilder() = delete;

  // static Mesh BuildSphere(float radius, std::uint32_t subdivisions);

  [[nodiscard]] static Geometry BuildCube(
      const math::vec3f &size = math::vec3f{1, 1, 1},
      const ParametricGeometryBuilderOptions &options = {});

  [[nodiscard]] static Geometry BuildCube(const ParametricGeometryBuilderOptions &options);
};

} // namespace rigel::geometry
