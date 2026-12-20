#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>

#include "rigel/geometry/topology.hpp"
#include "rigel/geometry/vertex.hpp"

namespace rigel::geometry {

class Geometry;

enum class IndexMode : std::uint8_t {
  AUTO, // use 16-bit indices if they fit
  FULL  // always use 32-bit even if they can fit into 16-bit
};

struct GeometryBuilderOptions {
  IndexMode index_mode = IndexMode::AUTO;
  Topology topology = Topology::TRIANGLE_LIST;
};

class GeometryBuilder {
public:
  GeometryBuilder &Add(const Vertex &vertex);

  [[nodiscard]] Geometry Build(const GeometryBuilderOptions &options = {});

private:
  std::uint32_t next_index_ = 0;
  std::unordered_map<Vertex, std::uint32_t> vertex_to_index_;
  std::vector<std::uint32_t> indices_;
};

} // namespace rigel::geometry
