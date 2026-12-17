#pragma once

#include "rigel/scene_graph/leaf.hpp"

namespace rigel {

namespace geometry {
class Geometry;
}

namespace graphics {
class CPUMaterial;
}

namespace scene_graph {

class Renderable : public Leaf {
public:
  [[nodiscard]] static std::shared_ptr<Renderable> Create(std::uint32_t asset_index);

  [[nodiscard]] std::uint32_t asset_index() const { return asset_index_; }

protected:
  explicit Renderable(std::uint32_t asset_index);

private:
  std::uint32_t asset_index_;
};

} // namespace scene_graph

} // namespace rigel
