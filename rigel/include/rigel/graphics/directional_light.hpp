#pragma once

#include <array>

#include "rigel/math/math.hpp"

namespace rigel::graphics {

class DirectionalLight {
public:
  // direction points towards the light
  explicit DirectionalLight(const math::vec3f &direction, const math::vec3f &color);

  DirectionalLight &direction(const math::vec3f &direction);

  DirectionalLight &color(const math::vec3f &color);

  [[nodiscard]] const math::vec3f &direction() const;

  [[nodiscard]] const math::vec3f &color() const;

  void Validate() const;

private:
  // This is specifically done to match the WGSL memory layout in the shader. Size = 32 bytes
  // Order matters.
  alignas(16) math::vec3f direction_;
  std::array<std::byte, 4> padding1_ = {};
  alignas(16) math::vec3f color_;
  std::array<std::byte, 4> padding2_ = {};
};

} // namespace rigel::graphics
