#pragma once

#include <cstdint>

#include "rigel/bounding_volume/sphere.hpp"

namespace rigel::graphics {

using MaterialIndex = std::uint16_t;
using VertexIndexBufferIndex = std::uint16_t;
inline const auto EMPTY_MATERIAL_INDEX = std::numeric_limits<MaterialIndex>::max();

struct Asset {
  MaterialIndex material = EMPTY_MATERIAL_INDEX;
  VertexIndexBufferIndex vertex_index_buffer = 0;
  std::int32_t base_vertex = 0;
  std::uint32_t first_index = 0;
  std::uint32_t index_count = 0;
  bounding_volume::Sphere sphere;

  template <typename Archive> void operator()(Archive &archive) {
    archive(material);
    archive(vertex_index_buffer);
    archive(base_vertex);
    archive(first_index);
    archive(index_count);
    archive(sphere);
  }
};

} // namespace rigel::graphics
