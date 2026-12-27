#include "rigel/graphics/camera.hpp"

namespace rigel::graphics {

Camera::Camera(const std::uint32_t width, const std::uint32_t height)
    : aspect_ratio_(static_cast<float>(width) / static_cast<float>(height)) {
  UpdateProjection();
}

void Camera::Resize(const std::uint32_t width, const std::uint32_t height) {
  aspect_ratio_ = static_cast<float>(width) / static_cast<float>(height);
  UpdateProjection();
}

void Camera::SetVerticalFieldOfView(const float angle_degrees) {
  vertical_field_of_view_ = angle_degrees;
  UpdateProjection();
}

void Camera::SetNear(const float near_z) {
  near_z_ = near_z;
  UpdateProjection();
}

void Camera::StrafeLeft(const float scale) {
  math::vec3f position = GetPosition();
  position -= math::vec3f{camera_to_world_.column(0)} * scale;
  camera_to_world_.SetColumn(3, position.Homogeneous());
}

void Camera::StrafeRight(const float scale) {
  math::vec3f position = GetPosition();
  position += math::vec3f{camera_to_world_.column(0)} * scale;
  camera_to_world_.SetColumn(3, position.Homogeneous());
}

void Camera::MoveForward(const float scale) {
  math::vec4f column = camera_to_world_.column(3);
  column += camera_to_world_.column(2) * scale;
  camera_to_world_.SetColumn(3, column);
}

void Camera::MoveBackward(const float scale) {
  math::vec4f column = camera_to_world_.column(3);
  column -= camera_to_world_.column(2) * scale;
  camera_to_world_.SetColumn(3, column);
}

void Camera::Orient(const float heading_degrees, const float pitch_degrees) {
  heading_angle_ += heading_degrees;
  pitch_angle_ += pitch_degrees;

  const math::vec4f position = camera_to_world_.column(3);

  camera_to_world_ = math::mat4x4f(
      math::mat3x3f(math::MakeYRotation, math::ToRadians(heading_angle_)) *
      math::mat3x3f(math::MakeXRotation, math::ToRadians(pitch_angle_)));

  camera_to_world_.SetColumn(3, position);
}

void Camera::LookAt(const math::vec3f &eye, const math::vec3f &target, const math::vec3f &up) {
  const math::vec3f z_axis = (target - eye).Normalized();
  const math::vec3f x_axis = up.Cross(z_axis).Normalized();
  const math::vec3f y_axis = z_axis.Cross(x_axis);

  camera_to_world_.SetColumn(0, math::vec4f(x_axis, 0));
  camera_to_world_.SetColumn(1, math::vec4f(y_axis, 0));
  camera_to_world_.SetColumn(2, math::vec4f(z_axis, 0));
  camera_to_world_.SetColumn(3, eye.Homogeneous());

  // todo: these angles need to be calculated based on the lookat
  heading_angle_ = 0;
  pitch_angle_ = 0;
}

void Camera::SetPosition(const math::vec3f &position) {
  camera_to_world_.SetColumn(3, position.Homogeneous());
}

math::vec3f Camera::GetPosition() const {
  return math::vec3f(camera_to_world_.column(3));
}

math::mat4x4f Camera::world_to_camera() const {
  math::mat3x3f orientation(camera_to_world_);
  orientation.Transpose();

  math::mat4x4f world_to_camera(orientation);
  world_to_camera.SetColumn(3, math::vec4f(-(orientation * GetPosition()), 1));

  return world_to_camera;
}

const math::mat4x4f &Camera::camera_to_world() const {
  return camera_to_world_;
}

const math::mat4x4f &Camera::camera_to_projection() const {
  return camera_to_projection_;
}

float Camera::vertical_field_of_view() const {
  return vertical_field_of_view_;
}

float Camera::aspect_ratio() const {
  return aspect_ratio_;
}

float Camera::near_z() const {
  return near_z_;
}

void Camera::UpdateProjection() {
  camera_to_projection_ =
      math::mat4x4f(math::ToRadians(vertical_field_of_view_), aspect_ratio_, near_z_, far_z_);
}

} // namespace rigel::graphics