#pragma once

#include "rigel/image/image2d_fwd.hpp"
#include "webgpu/webgpu.hpp"

namespace rigel::graphics {

class Texture2D;

class Texture2DBuilder {
public:
  Texture2DBuilder &SetUsage(WGPUTextureUsage value);

  Texture2DBuilder &SetMipLevelCount(std::uint32_t value);

  Texture2DBuilder &SetSampleCount(std::uint32_t value);

  Texture2DBuilder &SetUseSRGB(bool value);

  [[nodiscard]] Texture2D Build(const webgpu::Device &device, const image::Image2DR8 &image);

  [[nodiscard]] Texture2D Build(const webgpu::Device &device, const image::Image2DRG8 &image);

  [[nodiscard]] Texture2D Build(const webgpu::Device &device, const image::Image2DRGB8 &image);

  [[nodiscard]] Texture2D Build(const webgpu::Device &device, const image::Image2DRGBA8 &image);

  [[nodiscard]] Texture2D Build(const webgpu::Device &device, const image::Image2DR32F &image);

private:
  WGPUTextureUsage usage_ = WGPUTextureUsage_None;
  bool use_srgb_ = false;
  webgpu::TextureBuilder builder_;
};

} // namespace rigel::graphics
