#pragma once

#include <webgpu/webgpu.hpp>

namespace rigel::marshall {

template <typename Archive> void Marshall(Archive &archive, WGPUSamplerDescriptor &sampler) {
  archive(sampler.addressModeU);
  archive(sampler.addressModeV);
  archive(sampler.addressModeW);
  archive(sampler.compare);
  archive(sampler.magFilter);
  archive(sampler.minFilter);
  archive(sampler.mipmapFilter);
  archive(sampler.lodMinClamp);
  archive(sampler.lodMaxClamp);
  archive(sampler.maxAnisotropy);
}

template <typename Archive> void Marshall(Archive &archive, WGPUVertexAttribute &vertex_attribute) {
  archive(vertex_attribute.format);
  archive(vertex_attribute.offset);
  archive(vertex_attribute.shaderLocation);
}

} // namespace rigel::marshall
