#include "rigel/graphics/draw_uniform.hpp"

namespace rigel::graphics {

DrawUniform::DrawUniform(const webgpu::Device &device)
    : buffer_(device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Uniform, 112) {
  webgpu::Queue queue = device.GetQueue();
  local_to_world(queue, math::mat4x4f());
}

void DrawUniform::local_to_world(webgpu::Queue &queue, const math::mat4x4f &local_to_world_matrix) {
  queue.WriteBuffer(buffer_, local_to_world_matrix.data(), sizeof(local_to_world_matrix), 0);

  math::mat3x3f normal_matrix(local_to_world_matrix);
  normal_matrix.Transpose().Inverse();

  queue.WriteBuffer(buffer_, normal_matrix.data(), 12, 64);
  queue.WriteBuffer(buffer_, normal_matrix.data() + 3, 12, 80);
  queue.WriteBuffer(buffer_, normal_matrix.data() + 6, 12, 96);
}

} // namespace rigel::graphics
