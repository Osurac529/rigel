#include "rigel/graphics/index_buffer.hpp"

#include "build_buffer.hpp"

namespace rigel::graphics {

IndexBuffer CPUIndexBuffer::Build(const webgpu::Device &device) const {
  return BuildIndexBuffer(device, format, *buffer);
}

std::uint32_t CPUIndexBuffer::Append(const CPUIndexBuffer &index_buffer) {
  const std::size_t offset = buffer->size();
  const std::uint32_t first_index =
      static_cast<std::uint32_t>(offset / (WGPUIndexFormat_Uint16 == format ? 2 : 4));

  buffer->resize(offset + index_buffer.buffer->size());
  std::memcpy(buffer->data() + offset, index_buffer.buffer->data(), index_buffer.buffer->size());

  return first_index;
}

void CPUIndexBuffer::Load(utilities::BinaryInputStream &stream) {
  stream.Read(format);

  if (!buffer) {
    buffer = std::make_shared<std::vector<std::byte>>();
  }

  stream.Read(*buffer);
}

void CPUIndexBuffer::Save(utilities::BinaryOutputStream &stream) const {
  stream.Write(format);
  stream.Write(*buffer);
}

} // namespace rigel::graphics
