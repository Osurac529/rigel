
#include "rigel/geometry/texture_coordinate_vertical_flip_operator.hpp"

#include "rigel/geometry/geometry.hpp"

namespace rigel::geometry {

bool TextureCoordinateVerticalFlipOperator::operator()(Geometry &geometry) {
  geometry.VisitAttribute(TEXTURE_ATTRIBUTE, [](std::uint32_t, math::vec2f &texture_coordinate) {
    texture_coordinate.y() = 1.0f - texture_coordinate.y();
  });

  return true;
}

} // namespace rigel::geometry
