#pragma once

#include <webgpu/wgpu.h>

#include "webgpu/object.hpp"

namespace webgpu {

class Texture : public Object<WGPUTexture, wgpuTextureAddRef, wgpuTextureRelease> {
public:
  using Object::Object;

  [[nodiscard]] WGPUTextureFormat GetFormat() const;

  [[nodiscard]] std::uint32_t GetDepthOrArrayLayers() const;

  [[nodiscard]] WGPUTextureDimension GetDimension() const;

  [[nodiscard]] std::uint32_t GetWidth() const;

  [[nodiscard]] std::uint32_t GetHeight() const;

  [[nodiscard]] std::uint32_t GetMipLevelCount() const;

  [[nodiscard]] std::uint32_t GetSampleCount() const;

  [[nodiscard]] WGPUTextureViewDimension GetTextureBindingViewDimension() const;

  [[nodiscard]] WGPUTextureUsage GetUsage() const;
};

} // namespace webgpu
