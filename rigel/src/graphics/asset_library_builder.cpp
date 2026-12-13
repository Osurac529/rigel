#include "rigel/graphics/asset_library_builder.hpp"

#include "rigel/exception.hpp"

#include "glb_importer.hpp"
#include "obj_importer.hpp"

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

CPUMaterialBuilder::CPUMaterialBuilder(MaterialReources &material_resources)
    : material_resources_(material_resources) {}

CPUMaterialBuilder &CPUMaterialBuilder::SetAlbedo(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_resources_.textures_[image_index].use_srgb = true;

  material_.SetAlbedo(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_.default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &
CPUMaterialBuilder::SetAlbedo(const math::vec4f &albedo, const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_.vec4_textures_map_.find(albedo);
  std::size_t image_index;

  if (material_resources_.vec4_textures_map_.end() == iter) {
    image_index = material_resources_.textures_.size();
    material_resources_.textures_.emplace_back(
        image::Image2DRGBA8{1, 1, (albedo * 255).Cast<image::Image2DRGBA8::Type>()}, true);
    material_resources_.vec4_textures_map_[albedo] = image_index;
  } else {
    image_index = iter->second;
  }

  SetAlbedo(
      static_cast<std::uint32_t>(image_index), material_resources_.default_sampler(), attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetNormal(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetNormal(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_.default_sampler()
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
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_.default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &
CPUMaterialBuilder::SetRoughness(const float roughness, const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_.scalar_textures_map_.find(roughness);
  std::size_t image_index;

  if (material_resources_.scalar_textures_map_.end() == iter) {
    image_index = material_resources_.textures_.size();
    material_resources_.textures_.emplace_back(
        image::Image2DR8{1, 1, static_cast<image::Image2DR8::Type>(roughness * 255)});
    material_resources_.scalar_textures_map_[roughness] = image_index;
  } else {
    image_index = iter->second;
  }

  SetRoughness(
      static_cast<std::uint32_t>(image_index), material_resources_.default_sampler(), attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetMetallic(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetMetallic(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_.default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &
CPUMaterialBuilder::SetMetallic(const float metallic, const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_.scalar_textures_map_.find(metallic);
  std::size_t image_index;

  if (material_resources_.scalar_textures_map_.end() == iter) {
    image_index = material_resources_.textures_.size();
    material_resources_.textures_.emplace_back(
        image::Image2DR8{1, 1, static_cast<image::Image2DR8::Type>(metallic * 255)});
    material_resources_.scalar_textures_map_[metallic] = image_index;
  } else {
    image_index = iter->second;
  }

  SetMetallic(
      static_cast<std::uint32_t>(image_index), material_resources_.default_sampler(), attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetEmissive(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_resources_.textures_[image_index].use_srgb = true;

  material_.SetEmissive(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_.default_sampler()
                                                     : sampler_index,
      attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetEmissive(
    const math::vec3f &emissive,
    const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_.vec3_textures_map_.find(emissive);
  std::size_t image_index;

  if (material_resources_.vec3_textures_map_.end() == iter) {
    image_index = material_resources_.textures_.size();
    material_resources_.textures_.emplace_back(
        image::Image2DRGB8{1, 1, (emissive * 255).Cast<image::Image2DRGB8::Type>()}, true);
    material_resources_.vec3_textures_map_[emissive] = image_index;
  } else {
    image_index = iter->second;
  }

  SetEmissive(
      static_cast<std::uint32_t>(image_index), material_resources_.default_sampler(), attribute_id);

  return *this;
}

CPUMaterialBuilder &CPUMaterialBuilder::SetOcclusion(
    const std::uint32_t image_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID attribute_id) {
  material_.SetOcclusion(
      image_index,
      EMPTY_MATERIAL_RESOURCE_INDEX == sampler_index ? material_resources_.default_sampler()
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
  const auto iter = material_resources_.vec3_textures_map_.find(normal);
  std::size_t image_index;

  if (material_resources_.vec3_textures_map_.end() == iter) {
    image_index = material_resources_.textures_.size();
    material_resources_.textures_.emplace_back(
        image::Image2DRGB8{1, 1, (normal * 255).Cast<image::Image2DRGB8::Type>()});
    material_resources_.vec3_textures_map_[normal] = image_index;
  } else {
    image_index = iter->second;
  }

  SetNormal(
      static_cast<std::uint32_t>(image_index), material_resources_.default_sampler(), attribute_id);
}

void CPUMaterialBuilder::SetOcclusion(
    const float occlusion,
    const geometry::AttributeID attribute_id) {
  const auto iter = material_resources_.scalar_textures_map_.find(occlusion);
  std::size_t image_index;

  if (material_resources_.scalar_textures_map_.end() == iter) {
    image_index = material_resources_.textures_.size();
    material_resources_.textures_.emplace_back(
        image::Image2DR8{1, 1, static_cast<image::Image2DR8::Type>(occlusion * 255)});
    material_resources_.scalar_textures_map_[occlusion] = image_index;
  } else {
    image_index = iter->second;
  }

  SetOcclusion(
      static_cast<std::uint32_t>(image_index), material_resources_.default_sampler(), attribute_id);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DR8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return static_cast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DRG8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return static_cast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DRGB8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return static_cast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DRGBA8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return static_cast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(WGPUSamplerDescriptor &&sampler) {
  material_resources_.samplers_.push_back(std::move(sampler));

  return static_cast<std::uint32_t>(material_resources_.samplers_.size() - 1);
}

CPUAssetLibraryBuilder &CPUAssetLibraryBuilder::Add(const geometry::Geometry &geometry) {
  return Add(geometry, default_material());
}

CPUAssetLibraryBuilder &CPUAssetLibraryBuilder::Add(
    const geometry::Geometry &geometry,
    const MaterialIndex material_index) {
  Asset asset;

  asset.material = material_index;
  asset.index_count = geometry.GetIndexCount();
  asset.sphere = bounding_volume::Sphere(geometry);

  CPUVertexBuffer vertex_buffer = VertexBufferBuilder().Add(geometry).Build();
  CPUIndexBuffer index_buffer = IndexBufferBuilder().Add(geometry).Build();
  const VertexIndexBuffersKey key = {vertex_buffer.layout, index_buffer.format};

  const auto iter = vertex_index_buffers_map_.find(key);

  if (vertex_index_buffers_map_.end() == iter) {
    asset.base_vertex = 0;
    asset.first_index = 0;

    vertex_index_buffers_.emplace_back(std::move(vertex_buffer), std::move(index_buffer));
    asset.vertex_index_buffer =
        static_cast<VertexIndexBufferIndex>(vertex_index_buffers_.size() - 1);
    vertex_index_buffers_map_[key] = asset.vertex_index_buffer;
  } else {
    CPUVertexIndexBuffers &vertex_index_buffers = vertex_index_buffers_[iter->second];
    asset.base_vertex = vertex_index_buffers.vertex_buffer.Append(vertex_buffer);
    asset.first_index = vertex_index_buffers.index_buffer.Append(index_buffer);
    asset.vertex_index_buffer = iter->second;
  }

  assets_.push_back(std::move(asset));

  return *this;
}

MaterialIndex CPUAssetLibraryBuilder::Add(CPUMaterial &&material) {
  materials_.push_back(std::move(material));

  return static_cast<MaterialIndex>(materials_.size() - 1);
}

CPUMaterialBuilder CPUAssetLibraryBuilder::CreateMaterialBuilder() {
  return CPUMaterialBuilder{material_resources_};
}

CPUAssetLibrary CPUAssetLibraryBuilder::Build() {
  CPUAssetLibrary asset_library;

  asset_library.assets = std::move(assets_);
  asset_library.materials = std::move(materials_);
  asset_library.samplers = std::move(material_resources_.samplers_);
  asset_library.textures = std::move(material_resources_.textures_);
  asset_library.vertex_index_buffers = std::move(vertex_index_buffers_);

  return asset_library;
}

MaterialIndex CPUAssetLibraryBuilder::default_material() {
  if (EMPTY_MATERIAL_INDEX == default_material_) {
    default_material_ = static_cast<MaterialIndex>(materials_.size());
    materials_.push_back(CreateMaterialBuilder().Build());
  }

  return default_material_;
}

void CPUAssetLibraryBuilder::Import(const std::filesystem::path &path, const Options &options) {
  const std::filesystem::path extension = path.extension();

  if (".obj" == extension) {
    obj::Import(*this, path, options);
    return;
  }

  if (".glb" == extension) {
    glb::Import(*this, path, options);
    return;
  }

  throw Exception(
      "Unknown asset import extension: " + extension.generic_string() +
      " from path: " + path.generic_string());
}

} // namespace rigel::graphics
