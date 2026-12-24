#include "rigel/graphics/index_buffer.hpp"

#include "build_buffer.hpp"

namespace rigel::graphics {

IndexBuffer CPUIndexBuffer::Build(const webgpu::Device &device) const {
  return BuildIndexBuffer(device, format, *buffer);
}

std::uint32_t CPUIndexBuffer::Append( // NOLINT(readability-make-member-function-const)
    const CPUIndexBuffer &index_buffer) {
  const std::size_t offset = buffer->size();

#pragma warning(push)
#pragma warning(disable : 26813)
  const auto first_index =
      static_cast<std::uint32_t>(offset / (WGPUIndexFormat_Uint16 == format ? 2 : 4));
#pragma warning(pop)

  buffer->resize(offset + index_buffer.buffer->size());
  std::memcpy(buffer->data() + offset, index_buffer.buffer->data(), index_buffer.buffer->size());

  return first_index;
}

} // namespace rigel::graphics
