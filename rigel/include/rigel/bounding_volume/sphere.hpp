#pragma once

#include "rigel/math/math.hpp"

namespace rigel {

namespace geometry {

class Geometry;

}

namespace bounding_volume {

class Sphere {
public:
  Sphere() = default;

  explicit Sphere(const math::vec3f &center, float radius);

  explicit Sphere(const geometry::Geometry &geometry);

  [[nodiscard]] bool Intersects(const Sphere &other) const;

  void Merge(const Sphere &other);

  [[nodiscard]] const math::vec3f &center() const;

  [[nodiscard]] float radius() const;

  template <typename Archive> void operator()(Archive &archive) {
    archive(center_.data(), center_.BytesSize());
    archive(radius_);
  }

private:
  math::vec3f center_;
  float radius_ = 0;
};

} // namespace bounding_volume

} // namespace rigel
