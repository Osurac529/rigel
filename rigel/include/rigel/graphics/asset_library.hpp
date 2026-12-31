#pragma once

#include <filesystem>
#include <variant>
#include <vector>

#include "rigel/exception.hpp"
#include "rigel/graphics/asset.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"
#include "rigel/image/image2d.hpp"
#include "rigel/marshall/binary_input_archive.hpp"
#include "rigel/marshall/binary_output_archive.hpp"
#include "rigel/marshall/marshall.hpp"
#include "rigel/scene_graph/group.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct VertexIndexBuffers {
  VertexBuffer vertex_buffer;
  IndexBuffer index_buffer;
};

struct Skin {
  std::shared_ptr<scene_graph::Group> root;
  std::vector<math::mat4x4f> inverse_bind_matrices;
  std::uint32_t asset_index;
};

struct AssetLibrary {
  std::uint16_t id = 0;
  std::vector<webgpu::Sampler> samplers;
  std::vector<webgpu::TextureView> textures;
  std::vector<webgpu::BindGroup> materials;
  std::vector<VertexIndexBuffers> vertex_index_buffers;
  std::vector<Asset> assets;
  std::vector<std::shared_ptr<scene_graph::Group>> scenes;
  std::vector<std::shared_ptr<Skin>> skins;

  void Load(const std::filesystem::path &path, const webgpu::Device &device);
};

struct CPUVertexIndexBuffers {
  CPUVertexBuffer vertex_buffer;
  CPUIndexBuffer index_buffer;

  template <typename Archive> void operator()(Archive &archive) {
    archive(vertex_buffer);
    archive(index_buffer);
  }
};

struct CPUTexture {
  image::AnyImage image;
  bool use_srgb = false;

  void operator()(marshall::BinaryOutputArchive &archive);

  void operator()(marshall::BinaryInputArchive &archive);
};

struct CPUAssetLibrary {
  std::vector<WGPUSamplerDescriptor> samplers;
  std::vector<CPUTexture> textures;
  std::vector<CPUMaterial> materials;
  std::vector<CPUVertexIndexBuffers> vertex_index_buffers;
  std::vector<Asset> assets;
  std::vector<std::shared_ptr<scene_graph::Group>> scenes;
  std::vector<Skin> skins;

  void Append(CPUAssetLibrary &asset_library);

  [[nodiscard]] AssetLibrary Build(const webgpu::Device &device) const;

  void Load(const std::filesystem::path &path);

  void Save(const std::filesystem::path &path) const;

  template <typename Archive> void operator()(Archive &archive) {
    auto version = VERSION;
    archive(version);

    if (VERSION != version) {
      throw Exception("Asset library version mismatch.");
    }

    archive(samplers);
    archive(textures);
    archive(materials);
    archive(vertex_index_buffers);
    archive(assets);
  }

  static const std::uint32_t VERSION = 1;
};

} // namespace rigel::graphics
