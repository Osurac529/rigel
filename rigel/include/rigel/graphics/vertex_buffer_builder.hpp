#pragma once

#include <cstdint>
#include <memory>
#include <unordered_map>

#include "rigel/geometry/attribute_id.hpp"
#include "webgpu/webgpu.hpp"

namespace rigel {

namespace geometry {

class Geometry;

} // namespace geometry

namespace graphics {

struct VertexBuffer {
  webgpu::VertexBufferLayout layout;
  webgpu::Buffer buffer;
};

struct CPUVertexBuffer {
  webgpu::VertexBufferLayout layout;
  std::shared_ptr<std::vector<std::byte>> buffer;
};

class VertexBufferBuilder {
public:
  struct Options {
    bool half_float = false;
    bool instanced = false;
  };

  // An empty attribute_id_to_location means the attribute id and locations are the same.
  explicit VertexBufferBuilder(const Options &options = {});

  explicit VertexBufferBuilder(
      const std::unordered_map<geometry::AttributeID, std::uint32_t> &attribute_id_to_location,
      const Options &options = {});

  VertexBufferBuilder(const VertexBufferBuilder &) = delete;
  VertexBufferBuilder &operator=(const VertexBufferBuilder &) = delete;

  VertexBufferBuilder(VertexBufferBuilder &&) = default;
  VertexBufferBuilder &operator=(VertexBufferBuilder &&) = default;

  ~VertexBufferBuilder() = default;

  VertexBufferBuilder &Add(const geometry::Geometry &mesh);

  VertexBufferBuilder &SetBuffer(std::vector<std::byte> &&buffer);

  VertexBufferBuilder &SetLayout(webgpu::VertexBufferLayout &&layout);

  [[nodiscard]] VertexBuffer Build(const webgpu::Device &device);

  [[nodiscard]] CPUVertexBuffer Build();

private:
  std::unordered_map<geometry::AttributeID, std::uint32_t> attribute_id_to_location_;
  std::unordered_map<geometry::AttributeID, WGPUVertexFormat> attribute_id_to_format_;
  webgpu::VertexBufferLayout layout_;
  std::shared_ptr<std::vector<std::byte>> buffer_ = std::make_shared<std::vector<std::byte>>();
  Options options_;
  std::uint64_t stride_ = 0;
};

} // namespace graphics

} // namespace rigel
