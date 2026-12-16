#pragma once

#include <memory>
#include <vector>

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

  template <typename Archive> void operator()(Archive &archive) {
    archive(layout);

    if (!buffer) {
      buffer = std::make_shared<std::vector<std::byte>>();
    }

    archive(*buffer);
  }
};

} // namespace rigel::graphics
