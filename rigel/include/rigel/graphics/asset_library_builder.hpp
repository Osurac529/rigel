#pragma once

#include <cstdint>
#include <filesystem>
#include <limits>
#include <unordered_map>
#include <vector>

#include "rigel/geometry/geometry.hpp"
#include "rigel/graphics/asset.hpp"
#include "rigel/graphics/asset_library.hpp"
#include "rigel/graphics/index_buffer.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/vertex_buffer.hpp"
#include "rigel/graphics/vertex_buffer_layout.hpp"
#include "rigel/image/image2d.hpp"
#include "rigel/math/math.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct MaterialReources {
  std::vector<WGPUSamplerDescriptor> samplers_;
  std::vector<CPUTexture> textures_;
  std::unordered_map<math::vec3f, std::size_t> vec3_textures_map_;
  std::unordered_map<math::vec4f, std::size_t> vec4_textures_map_;
  std::unordered_map<float, std::size_t> scalar_textures_map_;
  std::uint32_t default_sampler_ = EMPTY_MATERIAL_RESOURCE_INDEX;

  [[nodiscard]] std::uint32_t default_sampler();
};

class CPUMaterialBuilder {
public:
  explicit CPUMaterialBuilder(MaterialReources &material_resources);

  CPUMaterialBuilder &SetAlbedo(
      std::uint32_t image_index,
      std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetAlbedo(
      const math::vec4f &albedo,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetNormal(
      std::uint32_t image_index,
      std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetRoughness(
      std::uint32_t image_index,
      std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &
  SetRoughness(float roughness, geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetMetallic(
      std::uint32_t image_index,
      std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &
  SetMetallic(float metallic, geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetEmissive(
      std::uint32_t image_index,
      std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetEmissive(
      const math::vec3f &emissive,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  CPUMaterialBuilder &SetOcclusion(
      std::uint32_t image_index,
      std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::AttributeID attribute_id = geometry::TEXTURE_ATTRIBUTE);

  [[nodiscard]] CPUMaterial Build();

private:
  void SetNormal(const math::vec3f &normal, geometry::AttributeID attribute_id);

  void SetOcclusion(float occlusion, geometry::AttributeID attribute_id);

  CPUMaterial material_;
  MaterialReources &material_resources_;
};

class CPUAssetLibraryBuilder {
public:
  struct Options {
    bool center = false;
    MaterialIndex forced_material_index = EMPTY_MATERIAL_INDEX;
  };

  void Import(const std::filesystem::path &path, const Options &options = {});

  CPUAssetLibraryBuilder &Add(const geometry::Geometry &geometry);

  CPUAssetLibraryBuilder &Add(const geometry::Geometry &geometry, MaterialIndex material_index);

  [[nodiscard]] std::uint32_t Add(image::Image2DR8 &&image);

  [[nodiscard]] std::uint32_t Add(image::Image2DRG8 &&image);

  [[nodiscard]] std::uint32_t Add(image::Image2DRGB8 &&image);

  [[nodiscard]] std::uint32_t Add(image::Image2DRGBA8 &&image);

  template <typename T> [[nodiscard]] const T &Get(const std::uint32_t image_index) const {
    return std::get<T>(material_resources_.textures_[image_index].image);
  }

  template <typename T> void Set(const std::uint32_t image_index, T &&image, const bool use_srgb) {
    material_resources_.textures_[image_index].image = std::move(image);
    material_resources_.textures_[image_index].use_srgb = use_srgb;
  }

  [[nodiscard]] std::uint32_t Add(WGPUSamplerDescriptor &&sampler);

  [[nodiscard]] MaterialIndex Add(CPUMaterial &&material);

  [[nodiscard]] CPUMaterialBuilder CreateMaterialBuilder();

  [[nodiscard]] CPUAssetLibrary Build();

private:
  [[nodiscard]] MaterialIndex default_material();

  struct VertexIndexBuffersKey {

    [[nodiscard]] bool operator==(const VertexIndexBuffersKey &other) const noexcept {
      return layout == other.layout && format == other.format;
    }

    VertexBufferLayout layout;
    WGPUIndexFormat format;
  };

  struct VertexIndexBuffersKeyHasher {
    [[nodiscard]] std::size_t operator()(const VertexIndexBuffersKey &key) const noexcept {
      return key.layout.hash() + static_cast<std::size_t>(key.format);
    }
  };

  std::unordered_map<VertexIndexBuffersKey, VertexIndexBufferIndex, VertexIndexBuffersKeyHasher>
      vertex_index_buffers_map_;
  std::vector<CPUVertexIndexBuffers> vertex_index_buffers_;
  MaterialIndex default_material_ = EMPTY_MATERIAL_INDEX;
  std::vector<CPUMaterial> materials_;
  std::vector<Asset> assets_;
  MaterialReources material_resources_;
};

} // namespace rigel::graphics
