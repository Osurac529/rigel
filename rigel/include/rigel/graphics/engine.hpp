#pragma once

#include <unordered_map>
#include <vector>

#include <webgpu/webgpu.hpp>

#include "rigel/graphics/asset.hpp"
#include "rigel/graphics/asset_library.hpp"
#include "rigel/graphics/blit_render_pass.hpp"
#include "rigel/graphics/draw_uniform.hpp"
#include "rigel/graphics/frame_uniform.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/lighting_render_pass.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/render_targets.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"
#include "rigel/graphics/vertex_buffer_layout.hpp"

namespace rigel::graphics {

struct AssetInstance {
  explicit AssetInstance(DrawUniform &&draw_uniform) : draw_uniform(std::move(draw_uniform)) {}

  DrawUniform draw_uniform;
  std::uint32_t id = 0;
};

class Engine {
public:
  explicit Engine(
      const webgpu::Device &device,
      std::uint32_t width,
      std::uint32_t height,
      WGPUTextureFormat destination_format);

  [[nodiscard]] AssetInstance AddAsset(const AssetLibrary &asset_library, const Asset &asset);

  bounding_volume::Sphere
  AddScene(const AssetLibrary &asset_library, const std::shared_ptr<scene_graph::Group> &scene);

  bounding_volume::Sphere
  AddSkin(const AssetLibrary &asset_library, const std::shared_ptr<Skin> &skin);

  // void RemoveAsset() {}

  void Resize(std::uint32_t width, std::uint32_t height);

  void
  Render(const webgpu::CommandEncoder &command_encoder, const webgpu::TextureView &destination);

  void SetWorldToCamera(const math::mat4x4f &world_to_camera);

  void SetCameraToProjection(const math::mat4x4f &camera_to_projection);

  void SetRenderScale(std::uint32_t render_scale);

  std::size_t AddLight(const PointLight &light);

  // std::size_t AddLight(const DirectionalLight &light);

  // void SetLight(std::size_t index, const PointLight &light);

  // void SetLight(std::size_t index, const DirectionalLight &light);

  //[[nodiscard]] PointLight &GePointtLight(std::size_t index);

  //[[nodiscard]] DirectionalLight &GetDirectionalLight(std::size_t index);

  //[[nodiscard]] const std::vector<PointLight> &point_lights() const;

  //[[nodiscard]] const std::vector<DirectionalLight> &directional_lights() const;

private:
  struct AssetHolder {
    explicit AssetHolder(
        Engine &engine,
        const Asset &asset,
        const DrawUniform &draw_uniform,
        const std::shared_ptr<Skin> &skin = {});

    std::int32_t base_vertex;
    std::uint32_t first_index;
    std::uint32_t index_count;
    webgpu::BindGroup draw_bind_group;
    webgpu::Buffer joint_matrices_buffer;
    std::shared_ptr<Skin> skin;
  };

  struct DrawGroup {
    explicit DrawGroup(webgpu::BindGroup material_bind_group);

    webgpu::BindGroup material_bind_group;
    std::vector<AssetHolder> assets;
  };

  struct VertexIndexBufferGroup {
    explicit VertexIndexBufferGroup(const VertexIndexBuffers &vertex_index_buffers);

    VertexBuffer vertex_buffer;
    IndexBuffer index_buffer;
    std::unordered_map<std::uint32_t, DrawGroup> draw_groups;
  };

  struct PipelineGroup {
    explicit PipelineGroup(Engine &engine, const VertexBufferLayout &vertex_buffer_layout);

    webgpu::RenderPipeline pipeline;
    std::unordered_map<std::uint32_t, VertexIndexBufferGroup> vertex_index_buffer_groups;
  };

  void UpdateRenderPassEncoderBuilder();

  AssetInstance AddAsset(
      const AssetLibrary &asset_library,
      const Asset &asset,
      const std::shared_ptr<Skin> &skin);

  void UpdateSkin(AssetHolder &asset);

  void GeometryPass(const webgpu::CommandEncoder &command_encoder);

  void LightingPass(const webgpu::CommandEncoder &command_encoder);

  void
  BlitPass(const webgpu::CommandEncoder &command_encoder, const webgpu::TextureView &destination);

  webgpu::Device device_;
  webgpu::Queue queue_;
  std::unordered_map<VertexBufferLayout, PipelineGroup> pipeline_groups_;
  LightingRenderPass lighting_render_pass_;
  BlitRenderPass blit_render_pass_;
  FrameUniform frame_uniform_;
  webgpu::BindGroup frame_bind_group_;
  webgpu::BindGroupLayout frame_bind_group_layout_;
  webgpu::BindGroupLayout draw_bind_group_layout_;
  webgpu::BindGroupLayout draw_joint_bind_group_layout_;
  webgpu::RenderPassEncoderBuilder render_pass_encoder_builder_;
  RenderTargets render_targets_;
  std::uint32_t render_scale_ = 1;
};

} // namespace rigel::graphics
