#include "rigel/graphics/index_buffer_builder.hpp"

#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"

namespace rigel::graphics {

namespace {

std::uint64_t FormatByteSize(const WGPUIndexFormat format) {
  switch (format) {
  case WGPUIndexFormat_Uint16: {
    return 2;
  }

  case WGPUIndexFormat_Uint32: {
    return 4;
  }
  }

  throw Exception("Unknown vertex format.");
}

class Serializer {
public:
  explicit Serializer(std::byte *data_ptr) : data_ptr_(data_ptr) {}

  void operator()(std::monostate) {}

  void operator()(const std::vector<std::uint16_t> &indices) {
    std::memcpy(data_ptr_, indices.data(), indices.size() * sizeof(std::uint16_t));
  }

  void operator()(const std::vector<std::uint32_t> &indices) {
    std::memcpy(data_ptr_, indices.data(), indices.size() * sizeof(std::uint32_t));
  }

private:
  std::byte *data_ptr_;
};

class FormatMapper {
public:
  explicit FormatMapper(WGPUIndexFormat &format) : format_(format) {}

  void operator()(std::monostate) {}

  void operator()(const std::vector<std::uint16_t> &) { format_ = WGPUIndexFormat_Uint16; }

  void operator()(const std::vector<std::uint32_t> &) { format_ = WGPUIndexFormat_Uint32; }

private:
  WGPUIndexFormat &format_;
};

} // namespace

IndexBufferBuilder &IndexBufferBuilder::Add(const geometry::Geometry &mesh) {
  WGPUIndexFormat format = WGPUIndexFormat_Undefined;
  std::visit(FormatMapper(format), mesh.indices());

  if (WGPUIndexFormat_Undefined == format_) {
    format_ = format;
  } else if (format_ != format) {
    throw Exception("Index layouts do not match.");
  }

  const auto begin = buffer_->size();
  buffer_->resize(buffer_->size() + mesh.GetIndexCount() * FormatByteSize(format_));

  std::visit(Serializer(&(*buffer_)[begin]), mesh.indices());

  return *this;
}

IndexBufferBuilder &IndexBufferBuilder::SetBuffer(std::vector<std::byte> &&buffer) {
  *buffer_ = std::move(buffer);

  return *this;
}

IndexBufferBuilder &IndexBufferBuilder::SetFormat(WGPUIndexFormat format) {
  format_ = format;

  return *this;
}

IndexBuffer IndexBufferBuilder::Build(const webgpu::Device &device) {
  if (buffer_->empty()) {
    throw Exception("Index buffer is empty.");
  }

  IndexBuffer index_buffer;
  index_buffer.buffer =
      webgpu::Buffer(device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Index, buffer_->size());
  index_buffer.format = format_;

  device.GetQueue().WriteBuffer(index_buffer.buffer, buffer_->data());

  return index_buffer;
}

CPUIndexBuffer IndexBufferBuilder::Build() {
  if (buffer_->empty()) {
    throw Exception("Index buffer is empty.");
  }

  return {format_, buffer_};
}

} // namespace rigel::graphics
