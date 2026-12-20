#pragma once

#include <cstdint>

#include "rigel/math/math.hpp"

namespace rigel::graphics {

class Camera {
public:
  explicit Camera(std::uint32_t width, std::uint32_t height);

  void Resize(std::uint32_t width, std::uint32_t height);

  void SetVerticalFieldOfView(float angle_degrees);

  void SetNear(float near_z);

  void StrafeLeft(float scale = 1);

  void StrafeRight(float scale = 1);

  void MoveForward(float scale = 1);

  void MoveBackward(float scale = 1);

  void Orient(float heading_degrees, float pitch_degrees);

  void LookAt(
      const math::vec3f &eye,
      const math::vec3f &target,
      const math::vec3f &up = math::vec3f::Y_AXIS);

  void SetPosition(const math::vec3f &position);

  [[nodiscard]] math::vec3f GetPosition() const;

  [[nodiscard]] math::mat4x4f world_to_camera() const;

  [[nodiscard]] const math::mat4x4f &camera_to_world() const;

  [[nodiscard]] const math::mat4x4f &camera_to_projection() const;

  [[nodiscard]] float vertical_field_of_view() const;

  [[nodiscard]] float aspect_ratio() const;

  [[nodiscard]] float near_z() const;

private:
  void UpdateProjection();

  float near_z_ = 0.1f;
  float far_z_ = 10'000;
  float vertical_field_of_view_ = 60;
  float aspect_ratio_ = 1;
  float heading_angle_ = 0;
  float pitch_angle_ = 0;
  math::mat4x4f camera_to_world_;
  math::mat4x4f camera_to_projection_;
};

} // namespace rigel::graphics
