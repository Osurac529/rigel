#include "rigel/graphics/light_renderer.hpp"

#include "rigel/graphics/texture2d_builder.hpp"

namespace rigel::graphics {

LightRenderer::LightRenderer(
    const webgpu::Device &device,
    const std::uint32_t width,
    const std::uint32_t height,
    const WGPUTextureFormat format)
    : sampler_(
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
              .Build(device)) {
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

void LightRenderer::Resize(
    const webgpu::Device &device,
    const std::uint32_t width,
    const std::uint32_t height) {
  render_targets_.Resize(device, width, height);

  UpdateRenderPassEncoderBuilder();
}

void LightRenderer::UpdateRenderPassEncoderBuilder() {
  auto &render_targets = render_targets_.color_targets();
  const auto size = static_cast<std::uint32_t>(render_targets.size());

  for (std::uint32_t i = 0; i < size; ++i) {
    render_pass_encoder_builder_.SetRenderPassColorAttachment(i, render_targets[i].attachment());
  }
}

const webgpu::TextureView &LightRenderer::GetView() const {
  return render_targets_.color_targets().front().view();
}

void LightRenderer::Light(
    const webgpu::TextureView &world_position_view,
    const webgpu::TextureView &albedo_view,
    const webgpu::TextureView &normal_view,
    const webgpu::TextureView &roughness_metallic_view,
    const webgpu::Device &device,
    const webgpu::CommandEncoder &command_encoder) {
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
          .SetLayout(bind_group_layout_)
          .Build(device);

  auto render_pass_encoder = render_pass_encoder_builder_.Build(command_encoder);
  render_pass_encoder.SetPipeline(render_pipeline_);
  render_pass_encoder.SetBindGroup(0, bind_group);
  render_pass_encoder.Draw(3, 1, 0, 0);
  render_pass_encoder.End();
}

} // namespace rigel::graphics
