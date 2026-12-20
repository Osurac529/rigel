#pragma once

#include <array>

#include "rigel/math/math.hpp"

namespace rigel::graphics {

//
// Attenuation parameters:
//
// Constant: Prevents clipping, usually kept at 1.0. Setting it lower than 1.0 makes the light
//           mathematically blow up (intensity goes to infinity) as the distance d approaches 0.
//
// Linear: Controls medium distance fade. Higher values create a distinct, sharp linear
//         fallback. Setting it to 0.0 removes linear fade entirely.
//
// Exponential: Controls the falloff steepness. A value of 1.0 perfectly mimics the real-world
//              physical behavior of light (inverse-square law). Higher values wrap the light
//              tightly around its source.
//
// Constant dominant: Light maintains the same intensity regardless of distance.
// Linear dominant: Light fades at a steady, constant rate as it moves away.
// Exponential dominant : Light fades very quickly at first, then tapers off slowly at longer
//                        distances(matching real - world physics).
//
class PointLight {
public:
  explicit PointLight(
      const math::vec3f &position,
      const math::vec3f &color,
      float constant_attenuation = 1.0f,
      float linear_attenuation = 0.09f,
      float exponential_attenuation = 0.032f);

  explicit PointLight(float radius, const math::vec3f &position, const math::vec3f &color);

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

private:
  void UpdateRadius();

  [[nodiscard]] float ComputeDiscriminant() const;

  // This is specifically done to match the WGSL memory layout in the shader. Size = 48 bytes.
  // Order matters.
  alignas(16) math::vec3f position_;
  alignas(4) float radius_;
  alignas(16) math::vec3f color_;
  alignas(4) float constant_attenuation_;
  alignas(4) float linear_attenuation_;
  alignas(4) float exponential_attenuation_;
  std::array<std::byte, 8> padding_ = {};
};

} // namespace rigel::graphics
