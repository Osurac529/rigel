#include "rigel/graphics/material_resources.hpp"

namespace rigel::graphics {

std::uint32_t MaterialReources::default_sampler() {
  if (EMPTY_MATERIAL_RESOURCE_INDEX == default_sampler_) {
    default_sampler_ = static_cast<std::uint32_t>(samplers_.size());

    WGPUSamplerDescriptor sampler = WGPU_SAMPLER_DESCRIPTOR_INIT;
    sampler.addressModeU = WGPUAddressMode_Repeat;
    sampler.addressModeV = WGPUAddressMode_Repeat;
    sampler.addressModeW = WGPUAddressMode_Repeat;
    sampler.magFilter = WGPUFilterMode_Linear;
    sampler.minFilter = WGPUFilterMode_Linear;
    sampler.mipmapFilter = WGPUMipmapFilterMode_Linear;

    samplers_.push_back(sampler);
  }

  return default_sampler_;
}

} // namespace rigel::graphics
