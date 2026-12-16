#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>

#include "rigel/graphics/asset_library.hpp"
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

} // namespace rigel::graphics
