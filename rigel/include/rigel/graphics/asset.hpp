#pragma once

#include <cstdint>

#include "rigel/bounding_volume/sphere.hpp"

namespace rigel::graphics {

struct Asset {
  std::uint16_t material;
  std::uint16_t vertex_index_buffer;
  std::int32_t base_vertex;
  std::uint32_t first_index;
  std::uint32_t index_count;
  bounding_volume::Sphere sphere;
};

} // namespace rigel::graphics
