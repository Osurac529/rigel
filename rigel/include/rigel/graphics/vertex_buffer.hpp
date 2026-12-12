#pragma once

#include <memory>

#include "rigel/graphics/vertex_buffer_layout.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct VertexBuffer {
  VertexBufferLayout layout;
  webgpu::Buffer buffer;
};

struct CPUVertexBuffer {
  VertexBufferLayout layout;
  std::shared_ptr<std::vector<std::byte>> buffer;

  [[nodiscard]] VertexBuffer Build(const webgpu::Device &device) const;

  [[nodiscard]] std::int32_t Append(const CPUVertexBuffer &vertex_buffer);
};

} // namespace rigel::graphics
