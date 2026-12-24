#include "rigel/graphics/vertex_buffer.hpp"

#include "rigel/utilities/numeric_cast.hpp"

#include "build_buffer.hpp"

namespace rigel::graphics {

VertexBuffer CPUVertexBuffer::Build(const webgpu::Device &device) const {
  return BuildVertexBuffer(device, layout, *buffer);
}

std::int32_t CPUVertexBuffer::Append( // NOLINT(readability-make-member-function-const)
    const CPUVertexBuffer &vertex_buffer) {
  const std::size_t offset = buffer->size();
  const auto base_vertex = utilities::NumericCast<std::int32_t>(offset / layout.array_stride());

  buffer->resize(offset + vertex_buffer.buffer->size());
  std::memcpy(buffer->data() + offset, vertex_buffer.buffer->data(), vertex_buffer.buffer->size());

  return base_vertex;
}

} // namespace rigel::graphics
