#include "rigel/graphics/asset_library_builder.hpp"

#include "rigel/exception.hpp"
#include "rigel/utilities/numeric_cast.hpp"

#include "../import_export/glb_importer.hpp"
#include "../import_export/obj_importer.hpp"

namespace rigel::graphics {

CPUAssetLibraryBuilder::VertexIndexBuffersKey::VertexIndexBuffersKey(
    VertexBufferLayout layout,
    WGPUIndexFormat format)
    : layout(std::move(layout)), format(format) {}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DR8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return utilities::NumericCast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DRG8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return utilities::NumericCast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DRGB8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return utilities::NumericCast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(image::Image2DRGBA8 &&image) {
  material_resources_.textures_.emplace_back(std::move(image));

  return utilities::NumericCast<std::uint32_t>(material_resources_.textures_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(const WGPUSamplerDescriptor &sampler) {
  material_resources_.samplers_.push_back(sampler);

  return utilities::NumericCast<std::uint32_t>(material_resources_.samplers_.size() - 1);
}

std::uint32_t CPUAssetLibraryBuilder::Add(const geometry::Geometry &geometry) {
  return Add(geometry, default_material());
}

std::uint32_t CPUAssetLibraryBuilder::Add(
    const geometry::Geometry &geometry,
    const MaterialIndex material_index) {
  Asset asset;

  asset.material = material_index;
  asset.index_count = geometry.GetIndexCount();
  asset.sphere = bounding_volume::Sphere(geometry);

  CPUVertexBuffer vertex_buffer = VertexBufferBuilder().Add(geometry).Build();
  CPUIndexBuffer index_buffer = IndexBufferBuilder().Add(geometry).Build();
  const VertexIndexBuffersKey key(vertex_buffer.layout, index_buffer.format);

  const auto iter = vertex_index_buffers_map_.find(key);

  if (vertex_index_buffers_map_.end() == iter) {
    asset.base_vertex = 0;
    asset.first_index = 0;

    vertex_index_buffers_.emplace_back(std::move(vertex_buffer), std::move(index_buffer));
    asset.vertex_index_buffer =
        utilities::NumericCast<VertexIndexBufferIndex>(vertex_index_buffers_.size() - 1);
    vertex_index_buffers_map_[key] = asset.vertex_index_buffer;
  } else {
    CPUVertexIndexBuffers &vertex_index_buffers = vertex_index_buffers_[iter->second];
    asset.base_vertex = vertex_index_buffers.vertex_buffer.Append(vertex_buffer);
    asset.first_index = vertex_index_buffers.index_buffer.Append(index_buffer);
    asset.vertex_index_buffer = iter->second;
  }

  assets_.push_back(asset);

  return utilities::NumericCast<std::uint32_t>(assets_.size() - 1);
}

MaterialIndex CPUAssetLibraryBuilder::Add(const CPUMaterial &material) {
  materials_.push_back(material);

  return utilities::NumericCast<MaterialIndex>(materials_.size() - 1);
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
  asset_library.scenes = std::move(scenes_);
  asset_library.skins = std::move(skins_);

  return asset_library;
}

MaterialIndex CPUAssetLibraryBuilder::default_material() {
  if (EMPTY_MATERIAL_INDEX == default_material_) {
    default_material_ = utilities::NumericCast<MaterialIndex>(materials_.size());
    materials_.push_back(CreateMaterialBuilder().Build());
  }

  return default_material_;
}

void CPUAssetLibraryBuilder::Import(
    const std::filesystem::path &path,
    const CPUAssetLibraryBuilderOptions &options) {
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

void CPUAssetLibraryBuilder::Add(const std::shared_ptr<scene_graph::Group> &scene) {
  scenes_.push_back(scene);
}

std::uint32_t CPUAssetLibraryBuilder::Add(Skin &&skin) {
  skins_.push_back(std::move(skin));

  return utilities::NumericCast<std::uint32_t>(skins_.size() - 1);
}

} // namespace rigel::graphics
