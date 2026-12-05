#include "rigel/geometry/invert_handedness_operator.hpp"

#include "rigel/geometry/geometry.hpp"

namespace rigel::geometry {

bool InvertHandednessOperator::operator()(Geometry &geometry) {
  switch (geometry.topology()) {
  case Topology::TRIANGLE_LIST:
    geometry.VisitAttribute(POSITION_ATTRIBUTE, [](std::uint32_t, math::vec3f &position) {
      position.z() = -position.z();
    });

    geometry.VisitAttribute(
        NORMAL_ATTRIBUTE, [](std::uint32_t, math::vec3f &normal) { normal.z() = -normal.z(); });

    geometry.VisitAttribute(TANGENT_ATTRIBUTE, [](std::uint32_t, math::vec4f &tangent) {
      tangent.z() = -tangent.z();
      tangent.w() = -tangent.w();
    });

    geometry.VisitTriangleIndices([](std::uint32_t &, std::uint32_t &index_b,
                                     std::uint32_t &index_c) { std::swap(index_b, index_c); });

    break;
  }

  return true;
}

} // namespace rigel::geometry
