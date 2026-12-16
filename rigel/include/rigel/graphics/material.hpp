#pragma once

#include <filesystem>
#include <variant>

#include "rigel/geometry/attribute_id.hpp"
#include "rigel/utilities/binary_input_stream.hpp"
#include "rigel/utilities/binary_output_stream.hpp"
#include "webgpu/webgpu.hpp"

namespace rigel::graphics {

constexpr auto EMPTY_MATERIAL_RESOURCE_INDEX = std::numeric_limits<std::uint32_t>::max();

class CPUMaterial {
public:
  struct Entry {
    std::uint32_t texture_index = EMPTY_MATERIAL_RESOURCE_INDEX;
    std::uint32_t sampler_index = EMPTY_MATERIAL_RESOURCE_INDEX;
    geometry::AttributeID texture_coordinate_attribute_id = geometry::EMPTY_ATTRIBUTE;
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

  void Load(utilities::BinaryInputStream &stream);

  void Save(utilities::BinaryOutputStream &stream) const;

private:
  static webgpu::BindGroupLayout bind_group_layout_;

  void Load(utilities::BinaryInputStream &stream, Entry &entry);

  void Save(utilities::BinaryOutputStream &stream, const Entry &entry) const;

  Entry albedo_;
  Entry normal_;
  Entry roughness_;
  Entry metallic_;
  Entry emissive_;
  Entry occlusion_;
};

} // namespace rigel::graphics
