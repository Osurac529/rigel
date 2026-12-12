#pragma once

#include <vector>

#include "rigel/graphics/index_buffer.hpp"
#include "rigel/graphics/vertex_buffer.hpp"
#include "rigel/graphics/vertex_buffer_layout.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

[[nodiscard]] VertexBuffer BuildVertexBuffer(
    const webgpu::Device &device,
    const VertexBufferLayout &layout,
    const std::vector<std::byte> &buffer);

[[nodiscard]] IndexBuffer BuildIndexBuffer(
    const webgpu::Device &device,
    const WGPUIndexFormat format,
    const std::vector<std::byte> &buffer);

} // namespace rigel::graphics
