#include "rigel/bounding_volume/sphere.hpp"

#include <algorithm>

#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"

namespace rigel::bounding_volume {

Sphere::Sphere(const math::vec3f &center, const float radius) : center_(center), radius_(radius) {}

Sphere::Sphere(const geometry::Geometry &geometry) {
  if (0 == geometry.GetVertexCount()) {
    throw Exception("geomtry is empty");
  }

  geometry.VisitAttribute(
      geometry::POSITION_ATTRIBUTE,
      [this](std::uint32_t, const math::vec3f &position) { center_ += position; });

  center_ /= static_cast<float>(geometry.GetVertexCount());

  geometry.VisitAttribute(
      geometry::POSITION_ATTRIBUTE, [this](std::uint32_t, const math::vec3f &position) {
        radius_ = std::max(radius_, (position - center_).LengthSquared());
      });

  radius_ = std::sqrt(radius_);
}

bool Sphere::Intersects(const Sphere &other) const {
  return (center_ - other.center_).LengthSquared() <
         radius_ * radius_ + other.radius_ * other.radius_;
}

const math::vec3f &Sphere::center() const {
  return center_;
}

float Sphere::radius() const {
  return radius_;
}

void Sphere::Merge(const Sphere &other) {
  if (0 == radius_) {
    *this = other;
    return;
  }

  radius_ = (radius_ + other.radius_ + center_.Distance(other.center_)) * 0.5f;
  center_ = (center_ + other.center_) * 0.5f;
}

} // namespace rigel::bounding_volume
