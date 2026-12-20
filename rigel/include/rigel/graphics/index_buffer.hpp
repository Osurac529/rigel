#pragma once

#include <memory>
#include <vector>

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct IndexBuffer {
  WGPUIndexFormat format = WGPUIndexFormat_Undefined;
  webgpu::Buffer buffer;
};

struct CPUIndexBuffer {
  WGPUIndexFormat format = WGPUIndexFormat_Undefined;
  std::shared_ptr<std::vector<std::byte>> buffer;

  [[nodiscard]] IndexBuffer Build(const webgpu::Device &device) const;

  [[nodiscard]] std::uint32_t Append(const CPUIndexBuffer &index_buffer);

  template <typename Archive> void operator()(Archive &archive) {
    archive(format);

    if (!buffer) {
      buffer = std::make_shared<std::vector<std::byte>>();
    }

    archive(*buffer);
  }
};

} // namespace rigel::graphics
