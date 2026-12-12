#pragma once

#include <vector>

#include "rigel/generated/lightingcamera.hpp"
#include "rigel/graphics/directional_light.hpp"
#include "rigel/graphics/point_light.hpp"
#include "rigel/graphics/render_targets.hpp"

namespace rigel::graphics {

class LightingRenderPass {
public:
  explicit LightingRenderPass(
      const webgpu::Device &device,
      std::uint32_t width,
      std::uint32_t height,
      WGPUTextureFormat format);

  void Resize(const webgpu::Device &device, std::uint32_t width, std::uint32_t height);

  void LightingPass(
      const webgpu::TextureView &world_position_view,
      const webgpu::TextureView &albedo_view,
      const webgpu::TextureView &normal_view,
      const webgpu::TextureView &roughness_metallic_view,
      const webgpu::Device &device,
      const webgpu::CommandEncoder &command_encoder);

  [[nodiscard]] const webgpu::TextureView &GetView() const;

  std::size_t AddLight(const PointLight &light);

  std::size_t AddLight(const DirectionalLight &light);

  void SetLight(std::size_t index, const PointLight &light);

  void SetLight(std::size_t index, const DirectionalLight &light);

  [[nodiscard]] PointLight &GePointtLight(std::size_t index);

  [[nodiscard]] DirectionalLight &GetDirectionalLight(std::size_t index);

  [[nodiscard]] const std::vector<PointLight> &point_lights() const;

  [[nodiscard]] const std::vector<DirectionalLight> &directional_lights() const;

  void SetCameraPosition(webgpu::Queue &queue, const math::vec3f &position);

private:
  void UpdateRenderPassEncoderBuilder();

  void UpdateDirectionalLightBuffer(const webgpu::Device &device);

  void UpdatePointLightBuffer(const webgpu::Device &device);

  generated::camera camera_;
  webgpu::Sampler sampler_;
  RenderTargets render_targets_;
  webgpu::BindGroupLayout bind_group_layout_;
  webgpu::RenderPipeline render_pipeline_;
  webgpu::BindGroup bind_group_;
  webgpu::RenderPassEncoderBuilder render_pass_encoder_builder_;
  std::vector<std::size_t> dirty_point_lights_;
  std::vector<std::size_t> dirty_directional_lights_;
  std::vector<PointLight> point_lights_;
  std::vector<DirectionalLight> directional_lights_;
  webgpu::Buffer point_light_buffer_;
  webgpu::Buffer directional_light_buffer_;
};

} // namespace rigel::graphics
