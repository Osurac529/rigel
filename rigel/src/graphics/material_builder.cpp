#include "rigel/graphics/material_builder.hpp"

namespace rigel::graphics {

CPUMaterialBuilder::CPUMaterialBuilder(MaterialReources &material_resources)
    : material_resources_(&material_resources) {}

CPUMaterialBuilder &CPUMaterialBuilder::SetAlbedo(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_resources_->textures_[image_index].use_srgb = true;

  material_.SetAlbedo(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_->default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &
CPUMaterialBuilder::SetAlbedo(const math::vec4f &albedo, const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_->vec4_textures_map_.find(albedo);
  std::size_t image_index = 0;

  if (material_resources_->vec4_textures_map_.end() == iter) {
    image_index = material_resources_->textures_.size();
    material_resources_->textures_.emplace_back(
        image::Image2DRGBA8{1, 1, (albedo * 255).Cast<image::Image2DRGBA8::Type>()}, true);
    material_resources_->vec4_textures_map_[albedo] = image_index;
  } else {
    image_index = iter->second;
  }

  SetAlbedo(
      static_cast<std::uint32_t>(image_index), material_resources_->default_sampler(),
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetNormal(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetNormal(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_->default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetRoughness(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetRoughness(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_->default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &
CPUMaterialBuilder::SetRoughness(const float roughness, const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_->scalar_textures_map_.find(roughness);
  std::size_t image_index = 0;

  if (material_resources_->scalar_textures_map_.end() == iter) {
    image_index = material_resources_->textures_.size();
    material_resources_->textures_.emplace_back(
        image::Image2DR8{1, 1, static_cast<image::Image2DR8::Type>(roughness * 255)});
    material_resources_->scalar_textures_map_[roughness] = image_index;
  } else {
    image_index = iter->second;
  }

  SetRoughness(
      static_cast<std::uint32_t>(image_index), material_resources_->default_sampler(),
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetMetallic(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetMetallic(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_->default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &
CPUMaterialBuilder::SetMetallic(const float metallic, const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_->scalar_textures_map_.find(metallic);
  std::size_t image_index = 0;

  if (material_resources_->scalar_textures_map_.end() == iter) {
    image_index = material_resources_->textures_.size();
    material_resources_->textures_.emplace_back(
        image::Image2DR8{1, 1, static_cast<image::Image2DR8::Type>(metallic * 255)});
    material_resources_->scalar_textures_map_[metallic] = image_index;
  } else {
    image_index = iter->second;
  }

  SetMetallic(
      static_cast<std::uint32_t>(image_index), material_resources_->default_sampler(),
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetEmissive(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_resources_->textures_[image_index].use_srgb = true;

  material_.SetEmissive(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_->default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetEmissive(
    const math::vec3f &emissive,
    const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_->vec3_textures_map_.find(emissive);
  std::size_t image_index = 0;

  if (material_resources_->vec3_textures_map_.end() == iter) {
    image_index = material_resources_->textures_.size();
    material_resources_->textures_.emplace_back(
        image::Image2DRGB8{1, 1, (emissive * 255).Cast<image::Image2DRGB8::Type>()}, true);
    material_resources_->vec3_textures_map_[emissive] = image_index;
  } else {
    image_index = iter->second;
  }

  SetEmissive(
      static_cast<std::uint32_t>(image_index), material_resources_->default_sampler(),
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetOcclusion(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetOcclusion(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_->default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterial CPUMaterialBuilder::Build() {
  if (material_.IsAlbedoEmpty()) {
    SetAlbedo(math::vec4f(1, 1, 1, 1), geometry::TEXTURE_ATTRIBUTE);
  }

  if (material_.IsNormalEmpty()) {
    SetNormal(math::vec3f(0, 0, 0), geometry::TEXTURE_ATTRIBUTE);
  }

  if (material_.IsRoughnessEmpty()) {
    SetRoughness(0.0f, geometry::TEXTURE_ATTRIBUTE);
  }

  if (material_.IsMetallicEmpty()) {
    SetMetallic(0.0f, geometry::TEXTURE_ATTRIBUTE);
  }

  if (material_.IsEmissiveEmpty()) {
    SetEmissive(math::vec3f(0, 0, 0), geometry::TEXTURE_ATTRIBUTE);
  }

  if (material_.IsOcclusionEmpty()) {
    SetOcclusion(1.0f, geometry::TEXTURE_ATTRIBUTE);
  }

  return material_;
}

void CPUMaterialBuilder::SetNormal(
    const math::vec3f &normal,
    const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_->vec3_textures_map_.find(normal);
  std::size_t image_index = 0;

  if (material_resources_->vec3_textures_map_.end() == iter) {
    image_index = material_resources_->textures_.size();
    material_resources_->textures_.emplace_back(
        image::Image2DRGB8{1, 1, (normal * 255).Cast<image::Image2DRGB8::Type>()});
    material_resources_->vec3_textures_map_[normal] = image_index;
  } else {
    image_index = iter->second;
  }

  SetNormal(
      static_cast<std::uint32_t>(image_index), material_resources_->default_sampler(),
      attribute_id);
}

void CPUMaterialBuilder::SetOcclusion(
    const float occlusion,
    const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_->scalar_textures_map_.find(occlusion);
  std::size_t image_index = 0;

  if (material_resources_->scalar_textures_map_.end() == iter) {
    image_index = material_resources_->textures_.size();
    material_resources_->textures_.emplace_back(
        image::Image2DR8{1, 1, static_cast<image::Image2DR8::Type>(occlusion * 255)});
    material_resources_->scalar_textures_map_[occlusion] = image_index;
  } else {
    image_index = iter->second;
  }

  SetOcclusion(
      static_cast<std::uint32_t>(image_index), material_resources_->default_sampler(),
      attribute_id);
}

} // namespace rigel::graphics
