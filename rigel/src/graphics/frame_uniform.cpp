#include "rigel/graphics/frame_uniform.hpp"

namespace rigel::graphics {

FrameUniform::FrameUniform(const webgpu::Device &device)
    : buffer_(device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Uniform, 128) {}

void FrameUniform::world_to_camera(webgpu::Queue &queue, const math::mat4x4f &value) {
  queue.WriteBuffer(buffer_, value.data(), sizeof(value), 0);
}

void FrameUniform::camera_to_projection(webgpu::Queue &queue, const math::mat4x4f &value) {
  queue.WriteBuffer(buffer_, value.data(), sizeof(value), 64);
}

} // namespace rigel::graphics
