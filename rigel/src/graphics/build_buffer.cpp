#include "build_buffer.hpp"

#include "rigel/exception.hpp"

namespace rigel::graphics {

VertexBuffer BuildVertexBuffer(
    const webgpu::Device &device,
    const VertexBufferLayout &layout,
    const std::vector<std::byte> &buffer) {
  if (buffer.empty()) {
    throw Exception("Vertex buffer is empty.");
  }

  VertexBuffer vertex_buffer;
  vertex_buffer.buffer =
      webgpu::Buffer(device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Vertex, buffer.size());
  vertex_buffer.layout = layout;

  device.GetQueue().WriteBuffer(vertex_buffer.buffer, buffer.data());

  return vertex_buffer;
}

IndexBuffer BuildIndexBuffer(
    const webgpu::Device &device,
    const WGPUIndexFormat format,
    const std::vector<std::byte> &buffer) {
  if (buffer.empty()) {
    throw Exception("Index buffer is empty.");
  }

  IndexBuffer index_buffer;
  index_buffer.buffer =
      webgpu::Buffer(device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Index, buffer.size());
  index_buffer.format = format;

  device.GetQueue().WriteBuffer(index_buffer.buffer, buffer.data());

  return index_buffer;
}

} // namespace rigel::graphics
