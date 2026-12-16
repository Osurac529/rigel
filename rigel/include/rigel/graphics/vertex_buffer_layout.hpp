#pragma once

#include <cstdint>
#include <vector>

#include "rigel/utilities/binary_input_stream.hpp"
#include "rigel/utilities/binary_output_stream.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

class VertexBufferLayout {
public:
  VertexBufferLayout() = default;

  explicit VertexBufferLayout(const webgpu::VertexBufferLayout &layout);

  [[nodiscard]] bool operator==(const VertexBufferLayout &other) const noexcept;

  [[nodiscard]] std::size_t hash() const;

  [[nodiscard]] WGPUVertexStepMode step_mode() const;

  [[nodiscard]] std::uint64_t array_stride() const;

  [[nodiscard]] const std::vector<WGPUVertexAttribute> &attributes() const;

  [[nodiscard]] webgpu::VertexBufferLayout Build() const;

  void Load(utilities::BinaryInputStream &stream);

  void Save(utilities::BinaryOutputStream &stream) const;

private:
  WGPUVertexStepMode step_mode_ = WGPUVertexStepMode_Undefined;
  std::uint64_t array_stride_ = 0;
  std::vector<WGPUVertexAttribute> attributes_;
  mutable std::size_t hash_ = 0;
  mutable bool has_hash_ = false;
};

} // namespace rigel::graphics

namespace std {

template <> struct hash<rigel::graphics::VertexBufferLayout> {
  [[nodiscard]] inline std::size_t
  operator()(const rigel::graphics::VertexBufferLayout &layout) const noexcept {
    return layout.hash();
  }
};

} // namespace std
