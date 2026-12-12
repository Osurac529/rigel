#pragma once

#include <memory>
#include <vector>

#include "rigel/graphics/index_buffer.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel {

namespace geometry {

class Geometry;

}

namespace graphics {

class IndexBufferBuilder {
public:
  IndexBufferBuilder &Add(const geometry::Geometry &mesh);

  IndexBufferBuilder &SetBuffer(std::vector<std::byte> &&buffer);

  IndexBufferBuilder &SetFormat(WGPUIndexFormat format);

  [[nodiscard]] IndexBuffer Build(const webgpu::Device &device);

  [[nodiscard]] CPUIndexBuffer Build();

private:
  WGPUIndexFormat format_ = WGPUIndexFormat_Undefined;
  std::shared_ptr<std::vector<std::byte>> buffer_ = std::make_shared<std::vector<std::byte>>();
};

} // namespace graphics

} // namespace rigel
