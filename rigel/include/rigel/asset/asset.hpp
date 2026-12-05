#pragma once

#include "rigel/bounding_volume/sphere.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"

namespace rigel::asset {

class Asset {
public:
  graphics::VertexBuffer vertex_buffer;
  graphics::IndexBuffer index_buffer;
  graphics::Material material;
  bounding_volume::Sphere sphere;
  WGPUPrimitiveTopology topology;
  std::uint32_t index_count;
};

} // namespace rigel::asset
