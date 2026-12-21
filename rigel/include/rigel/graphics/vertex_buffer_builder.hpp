#pragma once

#include <cstdint>
#include <memory>
#include <unordered_map>

#include "rigel/geometry/attribute_id.hpp"
#include "rigel/graphics/vertex_buffer.hpp"
#include "rigel/graphics/vertex_buffer_layout.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel {

namespace geometry {

class Geometry;

} // namespace geometry

namespace graphics {

struct VertexBufferBuilderOptions {
  bool half_float = false;
  bool instanced = false;
};

class VertexBufferBuilder {
public:
  // An empty attribute_id_to_location means the attribute id and locations are the same.
  explicit VertexBufferBuilder(const VertexBufferBuilderOptions &options = {});

  explicit VertexBufferBuilder(
      const std::unordered_map<geometry::AttributeID, std::uint32_t> &attribute_id_to_location,
      const VertexBufferBuilderOptions &options = {});

  VertexBufferBuilder(const VertexBufferBuilder &) = delete;
  VertexBufferBuilder &operator=(const VertexBufferBuilder &) = delete;

  VertexBufferBuilder(VertexBufferBuilder &&) noexcept = default;
  VertexBufferBuilder &operator=(VertexBufferBuilder &&) = default;

  ~VertexBufferBuilder() = default;

  VertexBufferBuilder &Add(const geometry::Geometry &geometry);

  [[nodiscard]] VertexBuffer Build(const webgpu::Device &device);

  [[nodiscard]] CPUVertexBuffer Build();

private:
  std::unordered_map<geometry::AttributeID, std::uint32_t> attribute_id_to_location_;
  std::unordered_map<geometry::AttributeID, WGPUVertexFormat> attribute_id_to_format_;
  webgpu::VertexBufferLayout layout_;
  std::shared_ptr<std::vector<std::byte>> buffer_ = std::make_shared<std::vector<std::byte>>();
  VertexBufferBuilderOptions options_;
  std::uint64_t stride_ = 0;
};

} // namespace graphics

} // namespace rigel
