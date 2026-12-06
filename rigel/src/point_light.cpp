#include "rigel/graphics/point_light.hpp"

#include <algorithm>
#include <cmath>

#include "rigel/exception.hpp"

namespace rigel::graphics {

PointLight::PointLight(
    const math::vec3f &position,
    const math::vec3f &color,
    const float constant_attenuation,
    const float linear_attenuation,
    const float exponential_attenuation)
    : position_(position), radius_(0), color_(color), constant_attenuation_(constant_attenuation),
      linear_attenuation_(linear_attenuation), exponential_attenuation_(exponential_attenuation) {
  UpdateRadius();
}

PointLight &PointLight::position(const math::vec3f &position) {
  position_ = position;

  return *this;
}

PointLight &PointLight::color(const math::vec3f &color) {
  color_ = color;
  UpdateRadius();

  return *this;
}

PointLight &PointLight::constant_attenuation(const float constant_attenuation) {
  constant_attenuation_ = constant_attenuation;
  UpdateRadius();

  return *this;
}

PointLight &PointLight::linear_attenuation(const float linear_attenuation) {
  linear_attenuation_ = linear_attenuation;
  UpdateRadius();

  return *this;
}

PointLight &PointLight::exponential_attenuation(const float exponential_attenuation) {
  exponential_attenuation_ = exponential_attenuation;
  UpdateRadius();

  return *this;
}

const math::vec3f &PointLight::position() const {
  return position_;
}

const math::vec3f &PointLight::color() const {
  return color_;
}

float PointLight::constant_attenuation() const {
  return constant_attenuation_;
}

float PointLight::linear_attenuation() const {
  return linear_attenuation_;
}

float PointLight::exponential_attenuation() const {
  return exponential_attenuation_;
}

float PointLight::radius() const {
  return radius_;
}

void PointLight::Validate() const {
  if (constant_attenuation_ < 0 || constant_attenuation_ > 1) {
    throw Exception("Constant attenuation must be in range [0,1].");
  }

  if (linear_attenuation_ < 0 || linear_attenuation_ > 1) {
    throw Exception("Constant attenuation must be in range [0,1].");
  }

  // Exponential attenuation cannot be zero because it is in the denominator of the radius formula.
  if (exponential_attenuation_ <= 0 || exponential_attenuation_ > 1) {
    throw Exception("Constant attenuation must be in range (0,1].");
  }

  if (color_.r() < 0 || color_.r() > 1 || color_.g() < 0 || color_.g() > 1 || color_.b() < 0 ||
      color_.b() > 1) {
    throw Exception("Color must be in range [0,1].");
  }
}

void PointLight::UpdateRadius() {
  const float max_channel = std::max(std::max(color_.r(), color_.g()), color_.b());

  radius_ = (-linear_attenuation_ +
             std::sqrt(
                 linear_attenuation_ * linear_attenuation_ -
                 4 * exponential_attenuation_ * (constant_attenuation_ - 256 * max_channel))) /
            (2 * exponential_attenuation_);
}

} // namespace rigel::graphics
