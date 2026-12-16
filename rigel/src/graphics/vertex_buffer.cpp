#include "rigel/graphics/vertex_buffer.hpp"

#include "build_buffer.hpp"

namespace rigel::graphics {

VertexBuffer CPUVertexBuffer::Build(const webgpu::Device &device) const {
  return BuildVertexBuffer(device, layout, *buffer);
}

std::int32_t CPUVertexBuffer::Append(const CPUVertexBuffer &vertex_buffer) {
  const std::size_t offset = buffer->size();
  const std::int32_t base_vertex = static_cast<std::int32_t>(offset / layout.array_stride());

  buffer->resize(offset + vertex_buffer.buffer->size());
  std::memcpy(buffer->data() + offset, vertex_buffer.buffer->data(), vertex_buffer.buffer->size());

  return base_vertex;
}

} // namespace rigel::graphics
