#pragma once

#include <cstdint>
#include <filesystem>
#include <unordered_map>
#include <vector>

#include "rigel/geometry/geometry.hpp"
#include "rigel/graphics/asset.hpp"
#include "rigel/graphics/asset_library.hpp"
#include "rigel/graphics/index_buffer.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/material_builder.hpp"
#include "rigel/graphics/material_resources.hpp"
#include "rigel/graphics/vertex_buffer.hpp"
#include "rigel/graphics/vertex_buffer_layout.hpp"
#include "rigel/image/image2d.hpp"
#include "rigel/math/math.hpp"
#include "rigel/scene_graph/group.hpp"

#include <webgpu/webgpu.hpp>

namespace rigel::graphics {

struct CPUAssetLibraryBuilderOptions {
  bool center = false;
  MaterialIndex forced_material_index = EMPTY_MATERIAL_INDEX;
};

class CPUAssetLibraryBuilder {
public:
  void Import(const std::filesystem::path &path, const CPUAssetLibraryBuilderOptions &options = {});

  void Add(const std::shared_ptr<scene_graph::Group> &scene);

  std::uint32_t Add(const geometry::Geometry &geometry);

  std::uint32_t Add(const geometry::Geometry &geometry, MaterialIndex material_index);

  std::uint32_t Add(image::Image2DR8 &&image);

  std::uint32_t Add(image::Image2DRG8 &&image);

  std::uint32_t Add(image::Image2DRGB8 &&image);

  std::uint32_t Add(image::Image2DRGBA8 &&image);

  template <typename T> [[nodiscard]] const T &Get(const std::uint32_t image_index) const {
    return std::get<T>(material_resources_.textures_[image_index].image);
  }

  template <typename T> void Set(const std::uint32_t image_index, T &&image, const bool use_srgb) {
    material_resources_.textures_[image_index].image = std::forward<T>(image);
    material_resources_.textures_[image_index].use_srgb = use_srgb;
  }

  [[nodiscard]] std::uint32_t Add(const WGPUSamplerDescriptor &sampler);

  [[nodiscard]] MaterialIndex Add(const CPUMaterial &material);

  std::uint32_t Add(Skin &&skin);

  [[nodiscard]] CPUMaterialBuilder CreateMaterialBuilder();

  [[nodiscard]] CPUAssetLibrary Build();

private:
  [[nodiscard]] MaterialIndex default_material();

  struct VertexIndexBuffersKey {
    explicit VertexIndexBuffersKey(VertexBufferLayout layout, WGPUIndexFormat format);

    [[nodiscard]] bool operator==(const VertexIndexBuffersKey &other) const noexcept {
      return layout == other.layout && format == other.format;
    }

    VertexBufferLayout layout;
    WGPUIndexFormat format = WGPUIndexFormat_Undefined;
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
  std::vector<std::shared_ptr<scene_graph::Group>> scenes_;
  std::vector<Skin> skins_;
  MaterialReources material_resources_;
};

} // namespace rigel::graphics
