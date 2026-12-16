#pragma once

#include "rigel/math/math.hpp"
#include "rigel/utilities/binary_input_stream.hpp"
#include "rigel/utilities/binary_output_stream.hpp"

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

  [[nodiscard]] bool Intersects(const Sphere &sphere) const;

  [[nodiscard]] const math::vec3f &center() const;

  [[nodiscard]] float radius() const;

  void Load(utilities::BinaryInputStream &stream);

  void Save(utilities::BinaryOutputStream &stream) const;

public:
  math::vec3f center_;
  float radius_ = 0;
};

} // namespace bounding_volume

} // namespace rigel
