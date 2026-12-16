#pragma once

#include <memory>

#include "rigel/utilities/binary_input_stream.hpp"
#include "rigel/utilities/binary_output_stream.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct IndexBuffer {
  WGPUIndexFormat format;
  webgpu::Buffer buffer;
};

struct CPUIndexBuffer {
  WGPUIndexFormat format;
  std::shared_ptr<std::vector<std::byte>> buffer;

  [[nodiscard]] IndexBuffer Build(const webgpu::Device &device) const;

  [[nodiscard]] std::uint32_t Append(const CPUIndexBuffer &index_buffer);

  void Load(utilities::BinaryInputStream &stream);

  void Save(utilities::BinaryOutputStream &stream) const;
};

} // namespace rigel::graphics
