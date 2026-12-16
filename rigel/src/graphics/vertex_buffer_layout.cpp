#include "rigel/graphics/vertex_buffer_layout.hpp"

[[nodiscard]] inline bool
operator==(const WGPUVertexAttribute &lhs, const WGPUVertexAttribute &rhs) noexcept {
  return lhs.format == rhs.format && lhs.offset == rhs.offset &&
         lhs.shaderLocation == rhs.shaderLocation;
}

namespace rigel::graphics {

VertexBufferLayout::VertexBufferLayout(const webgpu::VertexBufferLayout &layout) {
  const WGPUVertexBufferLayout &webgpu_layout = layout.Get();

  array_stride_ = webgpu_layout.arrayStride;
  step_mode_ = webgpu_layout.stepMode;

  for (std::size_t i = 0; i < webgpu_layout.attributeCount; ++i) {
    attributes_.push_back(webgpu_layout.attributes[i]);
  }
}

bool VertexBufferLayout::operator==(const VertexBufferLayout &other) const noexcept {
  return step_mode_ == other.step_mode_ && array_stride_ == other.array_stride_ &&
         attributes_ == other.attributes_;
}

std::size_t VertexBufferLayout::hash() const {
  if (!has_hash_) {
    std::hash<std::int32_t> hasher_i32;
    std::hash<std::uint32_t> hasher_u32;
    std::hash<std::uint64_t> hasher_u64;

    has_hash_ = true;
    hash_ = 17;

    hash_ = hash_ * 31 + hasher_u64(array_stride_);
    hash_ = hash_ * 31 + hasher_i32(step_mode_);

    for (const WGPUVertexAttribute &attribute : attributes_) {
      hash_ = hash_ * 31 * hasher_i32(attribute.format);
      hash_ = hash_ * 31 * hasher_u64(attribute.offset);
      hash_ = hash_ * 31 * hasher_u32(attribute.shaderLocation);
    }
  }

  return hash_;
}

WGPUVertexStepMode VertexBufferLayout::step_mode() const {
  return step_mode_;
}

std::uint64_t VertexBufferLayout::array_stride() const {
  return array_stride_;
}

const std::vector<WGPUVertexAttribute> &VertexBufferLayout::attributes() const {
  return attributes_;
}

webgpu::VertexBufferLayout VertexBufferLayout::Build() const {
  WGPUVertexBufferLayout layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
  layout.arrayStride = array_stride_;
  layout.stepMode = step_mode_;

  return webgpu::VertexBufferLayout{layout, attributes_};
}

void VertexBufferLayout::Load(utilities::BinaryInputStream &stream) {
  stream.Read(step_mode_);
  stream.Read(array_stride_);

  std::size_t attribute_count = 0;
  stream.Read(attribute_count);

  attributes_.clear();
  attributes_.reserve(attribute_count);

  for (std::size_t i = 0; i < attribute_count; ++i) {
    WGPUVertexAttribute attribute = WGPU_VERTEX_ATTRIBUTE_INIT;
    stream.Read(attribute.format);
    stream.Read(attribute.offset);
    stream.Read(attribute.shaderLocation);

    attributes_.push_back(std::move(attribute));
  }
}

void VertexBufferLayout::Save(utilities::BinaryOutputStream &stream) const {
  stream.Write(step_mode_);
  stream.Write(array_stride_);
  stream.Write(attributes_.size());

  for (const WGPUVertexAttribute &attribute : attributes_) {
    stream.Write(attribute.format);
    stream.Write(attribute.offset);
    stream.Write(attribute.shaderLocation);
  }
}

} // namespace rigel::graphics
