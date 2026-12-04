#include "rigel/graphics/material.hpp"

#include "rigel/graphics/texture2d.hpp"
#include "rigel/graphics/texture2d_builder.hpp"

namespace rigel::graphics {

Material::Material(
    const webgpu::Device &device,
    const webgpu::BindGroupLayout &bind_group_layout,
    const webgpu::TextureView &albedo,
    const webgpu::TextureView &normal,
    const webgpu::TextureView &roughness_metallic)
    : bind_group_(
          webgpu::BindGroupBuilder()
              .AddBinding(webgpu::BindingBuilder().SetBinding(0).SetTextureView(albedo).Build())
              .AddBinding(webgpu::BindingBuilder().SetBinding(1).SetTextureView(normal).Build())
              .AddBinding(
                  webgpu::BindingBuilder().SetBinding(2).SetTextureView(roughness_metallic).Build())
              .AddBinding(
                  webgpu::BindingBuilder()
                      .SetBinding(3)
                      .SetSampler(webgpu::SamplerBuilder().Build(device))
                      .Build())
              .SetLayout(bind_group_layout)
              .Build(device)) {}

const webgpu::BindGroup &Material::bind_group() const {
  return bind_group_;
}

CPUMaterial::CPUMaterial(
    image::Image2DRGBA8 &&albedo,
    image::Image2DRGB8 &&normal,
    image::Image2DR8 &&occlusion,
    image::Image2DRG8 &&roughness_metallic,
    image::Image2DRGB8 &&emissive)
    : albedo_(std::move(albedo)), normal_(std::move(normal)), occlusion_(std::move(occlusion)),
      roughness_metallic_(std::move(roughness_metallic)), emissive_(std::move(emissive)) {}

const image::Image2DRGBA8 &CPUMaterial::albedo() const {
  return albedo_;
}

const image::Image2DRGB8 &CPUMaterial::normal() const {
  return normal_;
}

const image::Image2DR8 &CPUMaterial::occlusion() const {
  return occlusion_;
}

const image::Image2DRG8 &CPUMaterial::roughness_metallic() const {
  return roughness_metallic_;
}

const image::Image2DRGB8 &CPUMaterial::emissive() const {
  return emissive_;
}

MaterialBuilder &MaterialBuilder::SetAlbedo(image::Image2DRGBA8 &&albedo) {
  albedo_ = std::move(albedo);

  return *this;
}

MaterialBuilder &MaterialBuilder::SetAlbedo(const math::vec4f &albedo) {
  SetAlbedo(
      image::Image2DRGBA8(
          1, 1,
          image::Image2DRGBA8::Pixel((albedo * 255).Cast<typename image::Image2DRGBA8::Type>())));

  return *this;
}

MaterialBuilder &MaterialBuilder::SetNormal(image::Image2DRGB8 &&normal) {
  normal_ = std::move(normal);

  return *this;
}

MaterialBuilder &MaterialBuilder::SetRoughnessMetallic(image::Image2DRG8 &&roughness_metallic) {
  roughness_metallic_ = std::move(roughness_metallic);

  return *this;
}

MaterialBuilder &
MaterialBuilder::SetRoughnessMetallic(const float roughness, const float metallic) {
  SetRoughnessMetallic(
      image::Image2DRG8(
          1, 1,
          image::Image2DRG8::Pixel(
              (math::vec2f(roughness, metallic) * 255).Cast<image::Image2DRG8::Type>())));

  return *this;
}

MaterialBuilder &MaterialBuilder::SetEmissive(image::Image2DRGB8 &&emissive) {
  emissive_ = std::move(emissive);

  return *this;
}

MaterialBuilder &MaterialBuilder::SetEmissive(const math::vec3f &emissive) {
  SetEmissive(
      image::Image2DRGB8(
          1, 1,
          image::Image2DRGB8::Pixel((emissive * 255).Cast<typename image::Image2DRGB8::Type>())));

  return *this;
}

MaterialBuilder &MaterialBuilder::SetOcclusion(image::Image2DR8 &&occlusion) {
  occlusion_ = std::move(occlusion);

  return *this;
}

MaterialBuilder &MaterialBuilder::SetOcclusion(const float occlusion) {
  SetOcclusion(
      image::Image2DR8(1, 1, static_cast<typename image::Image2DRGB8::Type>(occlusion * 255)));

  return *this;
}

MaterialBuilder &
MaterialBuilder::SetBindGroupLayout(const webgpu::BindGroupLayout &bind_group_layout) {
  bind_group_layout_ = bind_group_layout;

  return *this;
}

Material MaterialBuilder::Build(const webgpu::Device &device) const {
  auto albedo_view =
      Texture2DBuilder().SetUsage(WGPUTextureUsage_TextureBinding).Build(device, albedo_).View();
  auto normal_view =
      Texture2DBuilder().SetUsage(WGPUTextureUsage_TextureBinding).Build(device, normal_).View();
  auto roughness_metallic_view = Texture2DBuilder()
                                     .SetUsage(WGPUTextureUsage_TextureBinding)
                                     .Build(device, roughness_metallic_)
                                     .View();

  return Material(device, bind_group_layout_, albedo_view, normal_view, roughness_metallic_view);
}

CPUMaterial MaterialBuilder::Build() {
  return CPUMaterial{
      std::move(albedo_), std::move(normal_), std::move(occlusion_), std::move(roughness_metallic_),
      std::move(emissive_)};
}

} // namespace rigel::graphics
