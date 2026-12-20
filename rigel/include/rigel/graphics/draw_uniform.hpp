#pragma once

#include "rigel/math/math.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

class DrawUniform {
public:
  explicit DrawUniform(const webgpu::Device &device);

  void local_to_world(webgpu::Queue &queue, const math::mat4x4f &local_to_world_matrix);

  [[nodiscard]] const webgpu::Buffer &buffer() const { return buffer_; }

private:
  webgpu::Buffer buffer_;
};

} // namespace rigel::graphics
