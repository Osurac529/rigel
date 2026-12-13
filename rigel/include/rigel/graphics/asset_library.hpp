#pragma once

#include <variant>
#include <vector>

#include "rigel/graphics/asset.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"
#include "rigel/image/image2d.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct VertexIndexBuffers {
  VertexBuffer vertex_buffer;
  IndexBuffer index_buffer;
};

struct AssetLibrary {
  std::uint16_t id;
  std::vector<webgpu::Sampler> samplers;
  std::vector<webgpu::TextureView> textures;
  std::vector<webgpu::BindGroup> materials;
  std::vector<VertexIndexBuffers> vertex_index_buffers;
  std::vector<Asset> assets;
};

struct CPUVertexIndexBuffers {
  CPUVertexBuffer vertex_buffer;
  CPUIndexBuffer index_buffer;
};

struct CPUTexture
{
  image::AnyImage image;
  bool use_srgb = false;
};

struct CPUAssetLibrary {
  std::vector<WGPUSamplerDescriptor> samplers;
  std::vector<CPUTexture> textures;
  std::vector<CPUMaterial> materials;
  std::vector<CPUVertexIndexBuffers> vertex_index_buffers;
  std::vector<Asset> assets;

  void Append(CPUAssetLibrary &&asset_library);

  [[nodiscard]] AssetLibrary Build(const webgpu::Device &device) const;
};

} // namespace rigel::graphics
