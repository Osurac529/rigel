#pragma once

#include <filesystem>
#include <variant>

#include "rigel/geometry/attribute_id.hpp"
#include "webgpu/webgpu.hpp"

namespace rigel::graphics {

constexpr auto EMPTY_MATERIAL_RESOURCE_INDEX = std::numeric_limits<std::uint32_t>::max();

class CPUMaterial {
public:
  struct Entry {
    Entry() = default;

    explicit Entry(
        const std::uint32_t texture_index,
        const std::uint32_t sampler_index,
        const geometry::AttributeID texture_coordinate_attribute_id)
        : texture_index(texture_index), sampler_index(sampler_index),
          texture_coordinate_attribute_id(texture_coordinate_attribute_id) {}

    std::uint32_t texture_index = EMPTY_MATERIAL_RESOURCE_INDEX;
    std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX;
    geometry::AttributeID texture_coordinate_attribute_id = geometry::EMPTY_ATTRIBUTE;

    template <typename Archive> void operator()(Archive &archive) {
      archive(texture_index);
      archive(sampler_index);
      archive(texture_coordinate_attribute_id);
    }
  };

  [[nodiscard]] static webgpu::BindGroupLayout CreateBindGroupLayout(const webgpu::Device &device);

  void SetAlbedo(
      std::uint32_t texture_index,
      std::uint32_t sampler_index,
      geometry::AttributeID texture_coordinate_attribute_id);

  [[nodiscard]] bool IsAlbedoEmpty() const;

  void SetNormal(
      std::uint32_t texture_index,
      std::uint32_t sampler_index,
      geometry::AttributeID texture_coordinate_attribute_id);

  [[nodiscard]] bool IsNormalEmpty() const;

  void SetRoughness(
      std::uint32_t texture_index,
      std::uint32_t sampler_index,
      geometry::AttributeID texture_coordinate_attribute_id);

  [[nodiscard]] bool IsRoughnessEmpty() const;

  void SetMetallic(
      std::uint32_t texture_index,
      std::uint32_t sampler_index,
      geometry::AttributeID texture_coordinate_attribute_id);

  [[nodiscard]] bool IsMetallicEmpty() const;

  void SetEmissive(
      std::uint32_t texture_index,
      std::uint32_t sampler_index,
      geometry::AttributeID texture_coordinate_attribute_id);

  [[nodiscard]] bool IsEmissiveEmpty() const;

  void SetOcclusion(
      std::uint32_t texture_index,
      std::uint32_t sampler_index,
      geometry::AttributeID texture_coordinate_attribute_id);

  [[nodiscard]] bool IsOcclusionEmpty() const;

  [[nodiscard]] webgpu::BindGroup Build(
      const webgpu::Device &device,
      const std::vector<webgpu::TextureView> &textures,
      const std::vector<webgpu::Sampler> &samplers) const;

  void Offset(std::uint32_t texture_offset, std::uint32_t sampler_offset);

  template <typename Archive> void operator()(Archive &archive) {
    archive(albedo_);
    archive(normal_);
    archive(roughness_);
    archive(metallic_);
    archive(emissive_);
    archive(occlusion_);
  }

private:
  static webgpu::BindGroupLayout bind_group_layout_;

  Entry albedo_;
  Entry normal_;
  Entry roughness_;
  Entry metallic_;
  Entry emissive_;
  Entry occlusion_;
};

} // namespace rigel::graphics
