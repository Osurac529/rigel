#pragma once

#include <cstdint>

#include "rigel/geometry/attribute_id.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/material_resources.hpp"

#include "rigel/math/math.hpp"

namespace rigel::graphics {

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
  MaterialReources *material_resources_;
};

} // namespace rigel::graphics
