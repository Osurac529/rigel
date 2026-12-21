#include "rigel/geometry/center_operator.hpp"

#include "rigel/bounding_volume/sphere.hpp"
#include "rigel/geometry/geometry.hpp"

namespace rigel::geometry {

bool CenterOperator::operator()(Geometry &geometry) {
  const math::vec3f center = bounding_volume::Sphere(geometry).center();

  geometry.VisitAttribute<math::vec3f>(
      geometry::POSITION_ATTRIBUTE,
      [&center](std::uint32_t, math::vec3f &position) { position -= center; });

  return true;
}

} // namespace rigel::geometry
