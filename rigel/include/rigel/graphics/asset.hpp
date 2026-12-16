#pragma once

#include <cstdint>

#include "rigel/bounding_volume/sphere.hpp"
#include "rigel/utilities/binary_input_stream.hpp"
#include "rigel/utilities/binary_output_stream.hpp"

namespace rigel::graphics {

using MaterialIndex = std::uint16_t;
using VertexIndexBufferIndex = std::uint16_t;
inline const auto EMPTY_MATERIAL_INDEX = std::numeric_limits<MaterialIndex>::max();

struct Asset {
  MaterialIndex material;
  VertexIndexBufferIndex vertex_index_buffer;
  std::int32_t base_vertex;
  std::uint32_t first_index;
  std::uint32_t index_count;
  bounding_volume::Sphere sphere;

  void Load(utilities::BinaryInputStream &stream);

  void Save(utilities::BinaryOutputStream &stream) const;
};

} // namespace rigel::graphics
