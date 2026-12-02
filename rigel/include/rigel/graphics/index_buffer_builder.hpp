#pragma once

#include <vector>

#include "webgpu/webgpu.hpp"

namespace rigel {

namespace geometry {

class Geometry;

}

namespace graphics {

struct IndexBuffer {
  WGPUIndexFormat format;
  webgpu::Buffer buffer;
};

class IndexBufferBuilder {
public:
  IndexBufferBuilder &Add(const geometry::Geometry &mesh);

  [[nodiscard]] IndexBuffer Build(webgpu::Device &device);

private:
  WGPUIndexFormat format_ = WGPUIndexFormat_Undefined;
  std::vector<std::byte> buffer_;
};

} // namespace graphics

} // namespace rigel
