#pragma once

#include "rigel/math/math.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

class FrameUniform {
public:
  explicit FrameUniform(const webgpu::Device &device);

  void world_to_camera(webgpu::Queue &queue, const math::mat4x4f &value);

  void camera_to_projection(webgpu::Queue &queue, const math::mat4x4f &value);

  [[nodiscard]] const webgpu::Buffer &buffer() const { return buffer_; }

private:
  webgpu::Buffer buffer_;
};

} // namespace rigel::graphics
