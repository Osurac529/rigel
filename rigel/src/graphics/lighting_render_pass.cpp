#include "rigel/graphics/lighting_render_pass.hpp"

#include "rigel/graphics/texture2d_builder.hpp"

namespace rigel::graphics {

namespace {

[[nodiscard]] const PointLight &GetDummyPointLight() {
  static const PointLight DUMMY_POINT_LIGHT(math::vec3f{}, math::vec3f{});

  return DUMMY_POINT_LIGHT;
}

[[nodiscard]] const DirectionalLight &GetDummyDirectionalLight() {
  static const DirectionalLight DUMMY_DIRECTIONAL_LIGHT(math::vec3f{1, 0, 0}, math::vec3f{});

  return DUMMY_DIRECTIONAL_LIGHT;
}

} // namespace

LightingRenderPass::LightingRenderPass(
    const webgpu::Device &device,
    const std::uint32_t width,
    const std::uint32_t height,
    const WGPUTextureFormat format)
    : camera_(device), sampler_(
                           webgpu::SamplerBuilder()
                               .SetMagFilter(WGPUFilterMode_Nearest)
                               .SetMinFilter(WGPUFilterMode_Nearest)
                               .SetMipmapFilter(WGPUMipmapFilterMode_Nearest)
                               .Build(device)),
      bind_group_layout_(
          webgpu::BindGroupLayoutBuilder()
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(0)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetSamplerBindingLayout(WGPUSamplerBindingType_NonFiltering)
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(1)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetTextureBindingLayout(WGPUTextureSampleType_UnfilterableFloat)
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(2)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetTextureBindingLayout(WGPUTextureSampleType_UnfilterableFloat)
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(3)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetTextureBindingLayout(WGPUTextureSampleType_UnfilterableFloat)
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(4)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetTextureBindingLayout(WGPUTextureSampleType_UnfilterableFloat)
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(5)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetBufferBindingLayout(
                          WGPUBufferBindingType_ReadOnlyStorage,
                          sizeof(DirectionalLight))
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(6)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetBufferBindingLayout(
                          WGPUBufferBindingType_ReadOnlyStorage,
                          sizeof(PointLight))
                      .Build())
              .AddLayoutEntry(
                  webgpu::BindGroupLayoutEntryBuilder()
                      .SetBinding(7)
                      .SetVisibility(WGPUShaderStage_Fragment)
                      .SetBufferBindingLayout(
                          WGPUBufferBindingType_Uniform,
                          camera_.buffer().GetSize())
                      .Build())
              .Build(device)),
      // In webgpu's infinite wisdom (I like webgpu really though) empty buffers are not allowed to
      // be bound, so instead we will always have at least one entry and it will be skipped, the
      // loop can start at 1 instead of 0 in the shader.
      point_lights_({GetDummyPointLight()}), directional_lights_({GetDummyDirectionalLight()}) {
  render_targets_.AddColorTarget(ColorRenderTarget(device, format, width, height));

  const webgpu::ShaderModule shader(device, std::filesystem::path("shaders/lighting.wgsl"));

  render_pipeline_ =
      webgpu::RenderPipelineBuilder()
          .SetCullMode(WGPUCullMode_None)
          .SetLayout(
              webgpu::PipelineLayoutBuilder().AddBindGroupLayout(bind_group_layout_).Build(device))
          .SetFragmentState(
              webgpu::FragmentStateBuilder()
                  .AddColorTarget(
                      webgpu::ColorTargetStateBuilder().SetTextureFormat(format).Build())
                  .SetShader(shader, "fs_main")
                  .Build())
          .SetVertexState(webgpu::VertexStateBuilder().SetShader(shader, "vs_main").Build())
          .Build(device);

  UpdateRenderPassEncoderBuilder();
}

void LightingRenderPass::Resize(
    const webgpu::Device &device,
    const std::uint32_t width,
    const std::uint32_t height) {
  render_targets_.Resize(device, width, height);

  UpdateRenderPassEncoderBuilder();
}

void LightingRenderPass::UpdateRenderPassEncoderBuilder() {
  auto &render_targets = render_targets_.color_targets();
  const auto size = static_cast<std::uint32_t>(render_targets.size());

  for (std::uint32_t i = 0; i < size; ++i) {
    render_pass_encoder_builder_.SetRenderPassColorAttachment(i, render_targets[i].attachment());
  }
}

void LightingRenderPass::UpdatePointLightBuffer(const webgpu::Device &device) {
  const bool whole_update = !point_light_buffer_ || point_lights_.size() * sizeof(PointLight) >=
                                                        point_light_buffer_.GetSize();

  if (whole_update) {
    point_light_buffer_ = webgpu::Buffer(
        device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Storage,
        point_lights_.size() * sizeof(PointLight));

    device.GetQueue().WriteBuffer(
        point_light_buffer_, point_lights_.data(), point_lights_.size() * sizeof(PointLight));
  } else {
    for (const std::size_t index : dirty_point_lights_) {
      device.GetQueue().WriteBuffer(
          point_light_buffer_, &point_lights_[index], sizeof(PointLight),
          sizeof(PointLight) * index);
    }
  }

  dirty_point_lights_.clear();
}

void LightingRenderPass::UpdateDirectionalLightBuffer(const webgpu::Device &device) {
  const bool whole_update =
      !directional_light_buffer_ ||
      directional_lights_.size() * sizeof(DirectionalLight) >= directional_light_buffer_.GetSize();

  if (whole_update) {
    directional_light_buffer_ = webgpu::Buffer(
        device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Storage,
        directional_lights_.size() * sizeof(DirectionalLight));

    device.GetQueue().WriteBuffer(
        directional_light_buffer_, directional_lights_.data(),
        directional_lights_.size() * sizeof(DirectionalLight));
  } else {
    for (const std::size_t index : dirty_directional_lights_) {
      device.GetQueue().WriteBuffer(
          directional_light_buffer_, &directional_lights_[index], sizeof(DirectionalLight),
          sizeof(DirectionalLight) * index);
    }
  }

  dirty_directional_lights_.clear();
}

const webgpu::TextureView &LightingRenderPass::GetView() const {
  return render_targets_.color_targets().front().view();
}

std::size_t LightingRenderPass::AddLight(const PointLight &light) {
  light.Validate();

  const std::size_t index = point_lights_.size();
  dirty_point_lights_.push_back(index);
  point_lights_.push_back(light);

  return index;
}

std::size_t LightingRenderPass::AddLight(const DirectionalLight &light) {
  light.Validate();

  const std::size_t index = directional_lights_.size();
  dirty_directional_lights_.push_back(index);
  directional_lights_.push_back(light);

  return index;
}

void LightingRenderPass::SetLight(const std::size_t index, const PointLight &light) {
  if (index >= point_lights_.size()) {
    point_lights_.resize(index + 1, GetDummyPointLight());
  }

  dirty_point_lights_.push_back(index);
  point_lights_[index] = light;
}

void LightingRenderPass::SetLight(const std::size_t index, const DirectionalLight &light) {
  if (index >= directional_lights_.size()) {
    directional_lights_.resize(index + 1, GetDummyDirectionalLight());
  }

  // todo: if set more than once, there will be duplicates, logically still works.
  // instead use an array of bools maybe
  dirty_directional_lights_.push_back(index);
  directional_lights_[index] = light;
}

PointLight &LightingRenderPass::GePointtLight(const std::size_t index) {
  dirty_point_lights_.push_back(index);

  return point_lights_[index];
}

DirectionalLight &LightingRenderPass::GetDirectionalLight(const std::size_t index) {
  dirty_directional_lights_.push_back(index);

  return directional_lights_[index];
}

const std::vector<PointLight> &LightingRenderPass::point_lights() const {
  return point_lights_;
}

const std::vector<DirectionalLight> &LightingRenderPass::directional_lights() const {
  return directional_lights_;
}

void LightingRenderPass::SetCameraPosition(webgpu::Queue &queue, const math::vec3f &position) {
  camera_.position(queue, position);
}

void LightingRenderPass::LightingPass(
    const webgpu::TextureView &world_position_view,
    const webgpu::TextureView &albedo_view,
    const webgpu::TextureView &normal_view,
    const webgpu::TextureView &roughness_metallic_view,
    const webgpu::Device &device,
    const webgpu::CommandEncoder &command_encoder) {
  UpdatePointLightBuffer(device);
  UpdateDirectionalLightBuffer(device);

  const auto bind_group =
      webgpu::BindGroupBuilder()
          .AddBinding(webgpu::BindingBuilder().SetBinding(0).SetSampler(sampler_).Build())
          .AddBinding(
              webgpu::BindingBuilder().SetBinding(1).SetTextureView(world_position_view).Build())
          .AddBinding(webgpu::BindingBuilder().SetBinding(2).SetTextureView(albedo_view).Build())
          .AddBinding(webgpu::BindingBuilder().SetBinding(3).SetTextureView(normal_view).Build())
          .AddBinding(
              webgpu::BindingBuilder()
                  .SetBinding(4)
                  .SetTextureView(roughness_metallic_view)
                  .Build())
          .AddBinding(
              webgpu::BindingBuilder().SetBinding(5).SetBuffer(directional_light_buffer_).Build())
          .AddBinding(webgpu::BindingBuilder().SetBinding(6).SetBuffer(point_light_buffer_).Build())
          .AddBinding(webgpu::BindingBuilder().SetBinding(7).SetBuffer(camera_.buffer()).Build())
          .SetLayout(bind_group_layout_)
          .Build(device);

  auto render_pass_encoder = render_pass_encoder_builder_.Build(command_encoder);
  render_pass_encoder.SetPipeline(render_pipeline_);
  render_pass_encoder.SetBindGroup(0, bind_group);
  render_pass_encoder.Draw(3, 1, 0, 0);
  render_pass_encoder.End();
}

} // namespace rigel::graphics
