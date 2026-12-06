#pragma once

#include <array>

#include "rigel/math/math.hpp"

namespace rigel::graphics {

class PointLight {
public:
  explicit PointLight(
      const math::vec3f &position,
      const math::vec3f &color,
      float constant_attenuation = 0,
      float linear_attenuation = 0,
      float exponential_attenuation = 1);

  PointLight &position(const math::vec3f &position);

  PointLight &color(const math::vec3f &color);

  PointLight &constant_attenuation(float constant_attenuation);

  PointLight &linear_attenuation(float linear_attenuation);

  PointLight &exponential_attenuation(float exponential_attenuation);

  [[nodiscard]] const math::vec3f &position() const;

  [[nodiscard]] const math::vec3f &color() const;

  [[nodiscard]] float constant_attenuation() const;

  [[nodiscard]] float linear_attenuation() const;

  [[nodiscard]] float exponential_attenuation() const;

  [[nodiscard]] float radius() const;

  void Validate() const;

public:
  void UpdateRadius();

  // This is specifically done to match the WGSL memory layout in the shader. Size = 48 bytes.
  // Order matters.
  alignas(16) math::vec3f position_;
  alignas(4) float radius_;
  alignas(16) math::vec3f color_;
  alignas(4) float constant_attenuation_;
  alignas(4) float linear_attenuation_;
  alignas(4) float exponential_attenuation_;
  std::array<std::byte, 8> padding_;
};

} // namespace rigel::graphics
