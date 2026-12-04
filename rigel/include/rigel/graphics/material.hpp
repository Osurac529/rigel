#pragma once

#include <filesystem>
#include <variant>

#include "rigel/image/image2d.hpp"
#include "rigel/math/math.hpp"
#include "webgpu/webgpu.hpp"

namespace rigel::graphics {

class Material {
public:
  explicit Material(
      const webgpu::Device &device,
      const webgpu::BindGroupLayout &bind_group_layout,
      const webgpu::TextureView &albedo,
      const webgpu::TextureView &normal,
      const webgpu::TextureView &roughness_metallic);

  [[nodiscard]] const webgpu::BindGroup &bind_group() const;

private:
  webgpu::BindGroup bind_group_;
};

class CPUMaterial {
public:
  explicit CPUMaterial(
      image::Image2DRGBA8 &&albedo,
      image::Image2DRGB8 &&normal,
      image::Image2DR8 &&occlusion,
      image::Image2DRG8 &&roughness_metallic,
      image::Image2DRGB8 &&emissive);

  const image::Image2DRGBA8 &albedo() const;

  const image::Image2DRGB8 &normal() const;

  const image::Image2DR8 &occlusion() const;

  const image::Image2DRG8 &roughness_metallic() const;

  const image::Image2DRGB8 &emissive() const;

private:
  image::Image2DRGBA8 albedo_;
  image::Image2DRGB8 normal_;
  image::Image2DR8 occlusion_;
  image::Image2DRG8 roughness_metallic_;
  image::Image2DRGB8 emissive_;
};

class MaterialBuilder {
public:
  MaterialBuilder &SetAlbedo(image::Image2DRGBA8 &&albedo);

  MaterialBuilder &SetAlbedo(const math::vec4f &albedo);

  MaterialBuilder &SetNormal(image::Image2DRGB8 &&normal);

  MaterialBuilder &SetRoughnessMetallic(image::Image2DRG8 &&roughness_metallic);

  MaterialBuilder &SetRoughnessMetallic(float roughness, float metallic);

  MaterialBuilder &SetEmissive(image::Image2DRGB8 &&emissive);

  MaterialBuilder &SetEmissive(const math::vec3f &emissive);

  MaterialBuilder &SetOcclusion(image::Image2DR8 &&occlusion);

  MaterialBuilder &SetOcclusion(float occlusion);

  MaterialBuilder &SetBindGroupLayout(const webgpu::BindGroupLayout &bind_group_layout);

  [[nodiscard]] Material Build(const webgpu::Device &device) const;

  [[nodiscard]] CPUMaterial Build();

private:
  // todo: handle fields that can have a value instead of a texture, for now use a 1x1 texture when
  // a value is used.
  image::Image2DRGBA8 albedo_;
  image::Image2DRGB8 normal_;
  image::Image2DR8 occlusion_;
  image::Image2DRG8 roughness_metallic_;
  image::Image2DRGB8 emissive_;
  webgpu::BindGroupLayout bind_group_layout_;
};

} // namespace rigel::graphics
