#include "rigel/geometry/compute_tangents_operator.hpp"

#include <iostream>

#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"

namespace rigel::geometry {

bool ComputeTangentsOperator::operator()(Geometry &geometry) {
  if (!geometry.HasAttribute(TEXTURE_ATTRIBUTE) || !geometry.HasAttribute(NORMAL_ATTRIBUTE)) {
    std::cout << "Tangets require texture and normal attributes." << std::endl;
    return true;
  }

  const auto vertex_count = geometry.GetVertexCount();
  std::vector<math::vec3f> accumulated_tangets(vertex_count);
  std::vector<math::vec3f> accumulated_bi_tangets(vertex_count);

  // https://marti.works/posts/post-calculating-tangents-for-your-mesh/post/
  geometry.VisitTriangleIndices(
      [&geometry, &accumulated_tangets, &accumulated_bi_tangets](
          const std::uint32_t index_a, const std::uint32_t index_b, std::uint32_t index_c) {
        const auto position_a = geometry.Get<math::vec3f>(POSITION_ATTRIBUTE, index_a);
        const auto edge_ba = geometry.Get<math::vec3f>(POSITION_ATTRIBUTE, index_b) - position_a;
        const auto edge_ca = geometry.Get<math::vec3f>(POSITION_ATTRIBUTE, index_c) - position_a;

        const auto texture_coordinate_a = geometry.Get<math::vec2f>(TEXTURE_ATTRIBUTE, index_a);
        const auto texture_ba =
            geometry.Get<math::vec2f>(TEXTURE_ATTRIBUTE, index_b) - texture_coordinate_a;
        const auto texture_ca =
            geometry.Get<math::vec2f>(TEXTURE_ATTRIBUTE, index_c) - texture_coordinate_a;

        auto determinant_factor = texture_ba.Cross(texture_ca);

        if (0 == std::abs(determinant_factor)) {
          return;
        }

        determinant_factor = 1.0f / determinant_factor;

        const math::vec3f tangent(
            determinant_factor * (texture_ca.y() * edge_ba.x() - texture_ba.y() * edge_ca.x()),
            determinant_factor * (texture_ca.y() * edge_ba.y() - texture_ba.y() * edge_ca.y()),
            determinant_factor * (texture_ca.y() * edge_ba.z() - texture_ba.y() * edge_ca.z()));

        accumulated_tangets[index_a] += tangent;
        accumulated_tangets[index_b] += tangent;
        accumulated_tangets[index_c] += tangent;

        const math::vec3f bi_tangent(
            determinant_factor * (texture_ba.x() * edge_ca.x() - texture_ca.x() * edge_ba.x()),
            determinant_factor * (texture_ba.x() * edge_ca.y() - texture_ca.x() * edge_ba.y()),
            determinant_factor * (texture_ba.x() * edge_ca.z() - texture_ca.x() * edge_ba.z()));

        accumulated_bi_tangets[index_a] += bi_tangent;
        accumulated_bi_tangets[index_b] += bi_tangent;
        accumulated_bi_tangets[index_c] += bi_tangent;
      });

  for (std::uint32_t i = 0; i < vertex_count; ++i) {
    // Gram-Schmidt orthogonalize, todo: make this a function in vec3
    const auto normal = geometry.Get<math::vec3f>(NORMAL_ATTRIBUTE, i);
    auto tangent = accumulated_tangets[i] - normal * normal.Dot(accumulated_tangets[i]);

    // normalize the accumulated values
    tangent.Normalize();

    // handedness
    geometry.Set(
        TANGENT_ATTRIBUTE, i,
        math::vec4f(
            tangent, normal.Cross(accumulated_tangets[i]).Dot(accumulated_bi_tangets[i]) < 0
                         ? -1.0f
                         : 1.0f));
  }

  return true;
}

} // namespace rigel::geometry
