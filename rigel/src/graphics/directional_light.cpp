#include "rigel/graphics/directional_light.hpp"

#include "rigel/exception.hpp"

namespace rigel::graphics {

DirectionalLight::DirectionalLight(const math::vec3f &direction, const math::vec3f &color)
    : direction_(direction), color_(color) {}

DirectionalLight &DirectionalLight::direction(const math::vec3f &direction) {
  direction_ = direction;

  return *this;
}

DirectionalLight &DirectionalLight::color(const math::vec3f &color) {
  color_ = color;

  return *this;
}

const math::vec3f &DirectionalLight::direction() const {
  return direction_;
}

const math::vec3f &DirectionalLight::color() const {
  return color_;
}

void DirectionalLight::Validate() const {
  if (std::abs(1 - direction_.Length()) > 0.001f) {
    throw Exception("Direction must be normalized.");
  }

  if (color_.r() < 0 || color_.r() > 1 || color_.g() < 0 || color_.g() > 1 || color_.b() < 0 ||
      color_.b() > 1) {
    throw Exception("Color must be in range [0,1].");
  }
}

} // namespace rigel::graphics
