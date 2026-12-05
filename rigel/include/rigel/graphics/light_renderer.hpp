#pragma once

#include <vector>

#include "rigel/graphics/render_targets.hpp"

namespace rigel::graphics {

class LightRenderer {
public:
  explicit LightRenderer(
      const webgpu::Device &device,
      std::uint32_t width,
      std::uint32_t height,
      WGPUTextureFormat format);

  void Resize(const webgpu::Device &device, std::uint32_t width, std::uint32_t height);

  void Light(
      const webgpu::TextureView &world_position_view,
      const webgpu::TextureView &albedo_view,
      const webgpu::TextureView &normal_view,
      const webgpu::TextureView &roughness_metallic_view,
      const webgpu::Device &device,
      const webgpu::CommandEncoder &command_encoder);

  [[nodiscard]] const webgpu::TextureView &GetView() const;

private:
  void UpdateRenderPassEncoderBuilder();

  webgpu::Sampler sampler_;
  RenderTargets render_targets_;
  webgpu::BindGroupLayout bind_group_layout_;
  webgpu::RenderPipeline render_pipeline_;
  webgpu::BindGroup bind_group_;
  webgpu::RenderPassEncoderBuilder render_pass_encoder_builder_;
};

} // namespace rigel::graphics
