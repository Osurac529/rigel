#include "rigel/geometry/parametric_geometry_builder.hpp"

#include "rigel/geometry/compute_tangents_operator.hpp"
#include "rigel/geometry/geometry.hpp"
#include "rigel/geometry/geometry_builder.hpp"
#include "rigel/math/math.hpp"

namespace rigel::geometry {

// Mesh BuildSphere(float radius, std::uint32_t subdivisions);

Geometry ParametricGeometryBuilder::BuildCube(
    const math::vec3f &size,
    const ParametricGeometryBuilderOptions &options) {
  const std::vector<math::vec3f> positions = {
      // clang-format off
      math::vec3f{-0.5f, -0.5f, -0.5f},
      math::vec3f{0.5f, -0.5f, -0.5f},
      math::vec3f{0.5f, 0.5f, -0.5f},
      math::vec3f{-0.5f, 0.5f, -0.5f},

      math::vec3f{-0.5f, -0.5f, 0.5f},
      math::vec3f{0.5f, -0.5f, 0.5f},
      math::vec3f{0.5f, 0.5f, 0.5f},
      math::vec3f{-0.5f, 0.5f, 0.5f},
      // clang-format on
  };

  std::vector<std::uint16_t> indices = {
      // clang-format off
      // front
      0, 3, 1,
      1, 3, 2,

      // right
      2, 5, 1,
      6, 5, 2,

      // top
      7, 2, 3,
      6, 2, 7,

      // left
      3, 0, 7,
      7, 0, 4,

      // back
      7, 4, 6,
      6, 4, 5,

      // bottom
      1, 5, 0,
      0, 5, 4,
      // clang-format on
  };

  const std::vector<math::vec2f> texture_coordinates = {
      math::vec2f{0, 0},
      math::vec2f{1, 0},
      math::vec2f{1, 1},
      math::vec2f{0, 1},
  };

  const std::vector<std::uint16_t> texture_coordinate_indices = {
      // clang-format off
      // front
      3, 0, 2,
      2, 0, 1,

      // right
      0, 2, 3,
      1, 2, 0,

      // top
      0, 2, 3,
      1, 2, 0,

      // left
      1, 2, 0,
      0, 2, 3,

      // back
      1, 2, 0,
      0, 2, 3,

      // bottom
      3, 0, 2,
      2, 0, 1,
      // clang-format on
  };

  const std::vector<math::vec3f> normals = {
      math::vec3f{1, 0, 0},  math::vec3f{-1, 0, 0}, math::vec3f{0, 1, 0},
      math::vec3f{0, -1, 0}, math::vec3f{0, 0, 1},  math::vec3f{0, 0, -1},
  };

  const std::vector<std::uint16_t> normal_indices = {
      // clang-format off
      // front
      5, 5, 5,
      5, 5, 5,

      // right
      0, 0, 0,
      0, 0, 0,

      // top
      2, 2, 2,
      2, 2, 2,

      // left
      1, 1, 1,
      1, 1, 1,

      // back
      4, 4, 4,
      4, 4, 4,

      // bottom
      3, 3, 3,
      3, 3, 3,
      // clang-format on
  };

  GeometryBuilder builder;
  Vertex vertex;

  for (std::size_t i = 0; i < indices.size(); ++i) {
    vertex.Set(POSITION_ATTRIBUTE, positions[indices[i]] * size);

    if (options.texture_coordinates) {
      vertex.Set(TEXTURE_ATTRIBUTE, texture_coordinates[texture_coordinate_indices[i]]);
    }

    if (options.normals) {
      vertex.Set(NORMAL_ATTRIBUTE, normals[normal_indices[i]]);
    }

    builder.Add(vertex);
  }

  auto mesh = builder.Build();

  if (options.tangents) {
    ComputeTangentsOperator{}(mesh);
  }

  return mesh;
}

Geometry ParametricGeometryBuilder::BuildCube(const ParametricGeometryBuilderOptions &options) {
  return BuildCube(math::vec3f{1, 1, 1}, options);
}

} // namespace rigel::geometry
