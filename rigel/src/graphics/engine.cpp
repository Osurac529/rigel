#include "rigel/graphics/engine.hpp"

#include <array>
#include <string_view>

#include "rigel/scene_graph/renderable.hpp"

namespace rigel::graphics {

namespace {

using ShaderNameArray = std::array<std::string_view, geometry::ATTRIBUTE_END + 1>;

[[nodiscard]] constexpr ShaderNameArray CreateShaderNameMap() {
  ShaderNameArray map;

  map[geometry::POSITION_ATTRIBUTE] = "p";
  map[geometry::NORMAL_ATTRIBUTE] = "n";
  map[geometry::TANGENT_ATTRIBUTE] = "t";
  map[geometry::TEXTURE_ATTRIBUTE_BEGIN] = "uv0";
  map[geometry::TEXTURE_ATTRIBUTE_BEGIN + 1] = "uv1";
  map[geometry::JOINTS_ATTRIBUTE_BEGIN] = "j0";
  map[geometry::WEIGHTS_ATTRIBUTE_BEGIN] = "w0";

  return map;
}

constexpr ShaderNameArray SHADER_NAME_MAP = CreateShaderNameMap();

[[nodiscard]] std::string ToShaderName(const VertexBufferLayout &layout) {
  ShaderNameArray used_attribute_codes;

  for (const WGPUVertexAttribute &attribute : layout.attributes()) {
    used_attribute_codes.at(attribute.shaderLocation) =
        SHADER_NAME_MAP.at(attribute.shaderLocation);
  }

  std::ostringstream stream;
  bool first = true;

  for (const std::string_view &attribute_code : used_attribute_codes) {
    if (attribute_code.empty()) {
      continue;
    }

    if (!first) {
      stream << '_';
    }

    stream << attribute_code;

    first = false;
  }

  return stream.str();
}

[[nodiscard]] bool HasJoints(const VertexBufferLayout &layout) {
  return std::ranges::any_of(
      layout.attributes().begin(), layout.attributes().end(),
      [](const WGPUVertexAttribute &attribute) {
        return geometry::JOINTS_ATTRIBUTE_BEGIN == attribute.shaderLocation;
      });
}

} // namespace

Engine::Engine(
    const webgpu::Device &device,
    const std::uint32_t width,
    const std::uint32_t height,
    const WGPUTextureFormat destination_format)
    : device_(device), queue_(device_.GetQueue()),
      lighting_render_pass_(device, width, height, WGPUTextureFormat_RGBA16Float),
      blit_render_pass_(device, destination_format), frame_uniform_(device) {
  // world position (16 bytes)
  render_targets_.AddColorTarget(
      ColorRenderTarget(device, WGPUTextureFormat_RGBA32Float, width, height));
  // world normal (8 bytes)
  // WebGPU mandates a minimum 8-byte cost for 10-bit/11-bit packed formats on many backends to map
  // cleanly to Metal/Vulkan constraints
  render_targets_.AddColorTarget(
      ColorRenderTarget(device, WGPUTextureFormat_RGB10A2Unorm, width, height));
  // albedo (4 bytes)
  render_targets_.AddColorTarget(
      ColorRenderTarget(device, WGPUTextureFormat_RGBA8Unorm, width, height));
  // roughness, metallic (4 bytes)
  render_targets_.AddColorTarget(
      ColorRenderTarget(device, WGPUTextureFormat_RG16Float, width, height));
  // depth, not part of the maxColorAttachmentBytesPerSample
  render_targets_.SetDepthStencilTarget(
      DepthStencilRenderTarget(device, WGPUTextureFormat_Depth24Plus, width, height)
          .SetDepthClearValue(1.0f));

  frame_bind_group_layout_ =
      webgpu::BindGroupLayoutBuilder()
          .AddLayoutEntry(
              webgpu::BindGroupLayoutEntryBuilder()
                  .SetBinding(0)
                  .SetVisibility(WGPUShaderStage_Vertex)
                  .SetBufferBindingLayout(
                      WGPUBufferBindingType_Uniform, frame_uniform_.buffer().GetSize())
                  .Build())
          .Build(device);

  frame_bind_group_ =
      webgpu::BindGroupBuilder()
          .AddBinding(
              webgpu::BindingBuilder().SetBinding(0).SetBuffer(frame_uniform_.buffer()).Build())
          .SetLayout(frame_bind_group_layout_)
          .Build(device);

  draw_bind_group_layout_ =
      webgpu::BindGroupLayoutBuilder()
          .AddLayoutEntry(
              webgpu::BindGroupLayoutEntryBuilder()
                  .SetBinding(0)
                  .SetVisibility(WGPUShaderStage_Vertex)
                  .SetBufferBindingLayout(
                      WGPUBufferBindingType_Uniform, DrawUniform(device).buffer().GetSize())
                  .Build())
          .Build(device);

  draw_joint_bind_group_layout_ =
      webgpu::BindGroupLayoutBuilder()
          .AddLayoutEntry(
              webgpu::BindGroupLayoutEntryBuilder()
                  .SetBinding(0)
                  .SetVisibility(WGPUShaderStage_Vertex)
                  .SetBufferBindingLayout(
                      WGPUBufferBindingType_Uniform, DrawUniform(device).buffer().GetSize())
                  .Build())
          .AddLayoutEntry(
              webgpu::BindGroupLayoutEntryBuilder()
                  .SetBinding(1)
                  .SetVisibility(WGPUShaderStage_Vertex)
                  .SetBufferBindingLayout(
                      WGPUBufferBindingType_ReadOnlyStorage, sizeof(math::mat4x4f))
                  .Build())
          .Build(device);

  UpdateRenderPassEncoderBuilder();
}

AssetInstance Engine::AddAsset(const AssetLibrary &asset_library, const Asset &asset) {
  return AddAsset(asset_library, asset, {});
}

AssetInstance Engine::AddAsset(
    const AssetLibrary &asset_library,
    const Asset &asset,
    const std::shared_ptr<Skin> &skin) {
  const VertexIndexBuffers &vertex_index_buffers =
      asset_library.vertex_index_buffers[asset.vertex_index_buffer];
  const VertexBufferLayout &vertex_buffer_layout = vertex_index_buffers.vertex_buffer.layout;

  PipelineGroup &pipeline_group =
      pipeline_groups_.try_emplace(vertex_buffer_layout, *this, vertex_buffer_layout).first->second;

  const std::uint32_t vertex_index_buffer_id = (asset_library.id << 16) | asset.vertex_index_buffer;

  VertexIndexBufferGroup &vertex_index_buffer =
      pipeline_group.vertex_index_buffer_groups
          .try_emplace(vertex_index_buffer_id, vertex_index_buffers)
          .first->second;

  const std::uint32_t material_id = (asset_library.id << 16) | asset.material;

  DrawGroup &draw_group = vertex_index_buffer.draw_groups
                              .try_emplace(material_id, asset_library.materials[asset.material])
                              .first->second;

  DrawUniform draw_uniform(device_);

  draw_group.assets.emplace_back(*this, asset, draw_uniform, skin);

  return AssetInstance{std::move(draw_uniform)};
}

bounding_volume::Sphere Engine::AddScene(
    const AssetLibrary &asset_library,
    const std::shared_ptr<scene_graph::Group> &scene) {
  scene_graph::State state;
  bounding_volume::Sphere sphere;

  state.function = std::make_shared<scene_graph::State::Function>(
      [this, &sphere, &asset_library](
          const std::shared_ptr<scene_graph::Node> &node, const scene_graph::State &state) {
        if (std::shared_ptr<scene_graph::Renderable> renderable =
                std::dynamic_pointer_cast<scene_graph::Renderable>(node);
            renderable) {
          const Asset &asset = asset_library.assets[renderable->asset_index()];

          const float scale = std::max(
              {math::vec3f(state.matrix.column(0)).Length(),
               math::vec3f(state.matrix.column(1)).Length(),
               math::vec3f(state.matrix.column(2)).Length()});

          bounding_volume::Sphere transformed_sphere(
              (state.matrix * asset.sphere.center().Homogeneous()).Unhomogeneous(),
              asset.sphere.radius() * scale);

          sphere.Merge(transformed_sphere);

          AssetInstance asset_instance = AddAsset(asset_library, asset);
          asset_instance.draw_uniform.local_to_world(queue_, state.matrix);
        }
      });

  scene->PostOrderTraverse(state);

  return sphere;
}

bounding_volume::Sphere
Engine::AddSkin(const AssetLibrary &asset_library, const std::shared_ptr<Skin> &skin) {
  AddAsset(asset_library, asset_library.assets[skin->asset_index], skin);

  return asset_library.assets[skin->asset_index].sphere;
}

void Engine::Resize(const std::uint32_t width, const std::uint32_t height) {
  const std::uint32_t scaled_width = width / render_scale_;
  const std::uint32_t scaled_height = height / render_scale_;

  lighting_render_pass_.Resize(device_, scaled_width, scaled_height);
  render_targets_.Resize(device_, scaled_width, scaled_height);

  UpdateRenderPassEncoderBuilder();
}

void Engine::UpdateRenderPassEncoderBuilder() {
  render_pass_encoder_builder_.SetDepthStencilAttachment(
      render_targets_.GetDepthStencilTarget().attachment());

  auto &render_targets = render_targets_.color_targets();
  const auto size = static_cast<std::uint32_t>(render_targets.size());

  for (std::uint32_t i = 0; i < size; ++i) {
    render_pass_encoder_builder_.SetRenderPassColorAttachment(i, render_targets[i].attachment());
  }
}

void Engine::Render(
    const webgpu::CommandEncoder &command_encoder,
    const webgpu::TextureView &destination) {
  GeometryPass(command_encoder);

  LightingPass(command_encoder);

  BlitPass(command_encoder, destination);
}

bool IsJoint(
    const std::vector<std::shared_ptr<scene_graph::Node>> &joints,
    const std::shared_ptr<scene_graph::Node> &node) {
  for (const auto &joint : joints) {
    if (node == joint) {
      return true;
    }
  }

  return false;
}

void Engine::UpdateSkin(AssetHolder &asset) {
  scene_graph::State state;

  state.function = std::make_shared<scene_graph::State::Function>(
      [this,
       &asset](const std::shared_ptr<scene_graph::Node> &node, const scene_graph::State &state) {
        if (node->joint_index() >= asset.skin->inverse_bind_matrices.size()) {
          return;
        }

        const math::mat4x4f global_transform =
            state.matrix * asset.skin->inverse_bind_matrices[node->joint_index()];

        queue_.WriteBuffer(
            asset.joint_matrices_buffer, global_transform.data(), sizeof(math::mat4x4f),
            node->joint_index() * sizeof(math::mat4x4f));
      });

  asset.skin->root->PostOrderTraverse(state);
}

void Engine::GeometryPass(const webgpu::CommandEncoder &command_encoder) {
  auto render_pass_encoder = render_pass_encoder_builder_.Build(command_encoder);
  render_pass_encoder.SetBindGroup(0, frame_bind_group_);

  for (auto &[vertex_buffer_layout, pipeline_group] : pipeline_groups_) {
    render_pass_encoder.SetPipeline(pipeline_group.pipeline);

    for (auto &[vertex_index_buffer_id, vertex_index_buffers] :
         pipeline_group.vertex_index_buffer_groups) {
      render_pass_encoder.SetVertexBuffer(0, vertex_index_buffers.vertex_buffer.buffer);
      render_pass_encoder.SetIndexBuffer(
          vertex_index_buffers.index_buffer.buffer, vertex_index_buffers.index_buffer.format);

      for (auto &[material_id, draw_group] : vertex_index_buffers.draw_groups) {
        render_pass_encoder.SetBindGroup(1, draw_group.material_bind_group);

        for (auto &asset : draw_group.assets) {
          if (asset.skin) {
            UpdateSkin(asset);
          }

          render_pass_encoder.SetBindGroup(2, asset.draw_bind_group);

          render_pass_encoder.DrawIndexed(
              asset.index_count, 1, asset.first_index, asset.base_vertex, 0);
        }
      }
    }
  }

  render_pass_encoder.End();
}

void Engine::LightingPass(const webgpu::CommandEncoder &command_encoder) {
  lighting_render_pass_.LightingPass(
      render_targets_.color_targets()[0].view(), render_targets_.color_targets()[2].view(),
      render_targets_.color_targets()[1].view(), render_targets_.color_targets()[3].view(), device_,
      command_encoder);
}

void Engine::BlitPass(
    const webgpu::CommandEncoder &command_encoder,
    const webgpu::TextureView &destination) {
  blit_render_pass_.BlitPass(
      destination, lighting_render_pass_.GetView(), device_, command_encoder);
}

void Engine::SetWorldToCamera(const math::mat4x4f &world_to_camera) {
  frame_uniform_.world_to_camera(queue_, world_to_camera);

  // todo: this extracts the camera position, but passing it in directly might be easier
  const math::vec4f column3 = world_to_camera.column(3);

  lighting_render_pass_.SetCameraPosition(
      queue_, math::vec3f(
                  -world_to_camera.column(0).Dot(column3), -world_to_camera.column(1).Dot(column3),
                  -world_to_camera.column(2).Dot(column3)));
}

void Engine::SetCameraToProjection(const math::mat4x4f &camera_to_projection) {
  frame_uniform_.camera_to_projection(queue_, camera_to_projection);
}

void Engine::SetRenderScale(const std::uint32_t render_scale) {
  render_scale_ = render_scale;
}

Engine::AssetHolder::AssetHolder(
    Engine &engine,
    const Asset &asset,
    const DrawUniform &draw_uniform,
    const std::shared_ptr<Skin> &skin)
    : base_vertex(asset.base_vertex), first_index(asset.first_index),
      index_count(asset.index_count), skin(skin) {
  webgpu::BindGroupBuilder bind_group_builder;

  if (skin) {
    joint_matrices_buffer = webgpu::Buffer(
        engine.device_, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Storage,
        skin->inverse_bind_matrices.size() * sizeof(math::mat4x4f));

    bind_group_builder.SetLayout(engine.draw_joint_bind_group_layout_)
        .AddBinding(
            webgpu::BindingBuilder().SetBinding(1).SetBuffer(joint_matrices_buffer).Build());
  } else {
    bind_group_builder.SetLayout(engine.draw_bind_group_layout_);
  }

  draw_bind_group =
      bind_group_builder
          .AddBinding(
              webgpu::BindingBuilder().SetBinding(0).SetBuffer(draw_uniform.buffer()).Build())
          .Build(engine.device_);
}

Engine::DrawGroup::DrawGroup(webgpu::BindGroup material_bind_group)
    : material_bind_group(std::move(material_bind_group)) {}

Engine::VertexIndexBufferGroup::VertexIndexBufferGroup(
    const VertexIndexBuffers &vertex_index_buffers)
    : vertex_buffer(vertex_index_buffers.vertex_buffer),
      index_buffer(vertex_index_buffers.index_buffer) {}

Engine::PipelineGroup::PipelineGroup(
    Engine &engine,
    const VertexBufferLayout &vertex_buffer_layout) {
  webgpu::FragmentStateBuilder fragment_state_builder;

  for (auto &color_target : engine.render_targets_.color_targets()) {
    fragment_state_builder.AddColorTarget(color_target.state());
  }

  webgpu::VertexStateBuilder vertex_state_builder;
  vertex_state_builder.AddVertexBufferLayout(vertex_buffer_layout.Build());

  const webgpu::ShaderModule shader(
      engine.device_,
      std::filesystem::path("shaders/" + ToShaderName(vertex_buffer_layout) + ".wgsl"));

  pipeline = webgpu::RenderPipelineBuilder()
                 .SetTopology(WGPUPrimitiveTopology_TriangleList)
                 .SetFrontFace(WGPUFrontFace_CW)
                 .SetCullMode(WGPUCullMode_Back)
                 .SetLayout(
                     webgpu::PipelineLayoutBuilder()
                         .AddBindGroupLayout(engine.frame_bind_group_layout_)
                         .AddBindGroupLayout(CPUMaterial::GetBindGroupLayout(engine.device_))
                         .AddBindGroupLayout(
                             HasJoints(vertex_buffer_layout) ? engine.draw_joint_bind_group_layout_
                                                             : engine.draw_bind_group_layout_)
                         .Build(engine.device_))
                 .SetDepthStencilState(engine.render_targets_.GetDepthStencilTarget().state())
                 .SetFragmentState(fragment_state_builder.SetShader(shader, "fs_main").Build())
                 .SetVertexState(vertex_state_builder.SetShader(shader, "vs_main").Build())
                 .Build(engine.device_);
}

std::size_t Engine::AddLight(const PointLight &light) {
  return lighting_render_pass_.AddLight(light);
}

} // namespace rigel::graphics
