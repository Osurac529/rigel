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
  [[nodiscard]] static std::shared_ptr<Renderable> Create(
      std::shared_ptr<geometry::Geometry> geometry,
      std::shared_ptr<graphics::CPUMaterial> material);

  void Traverse(State &state) override;

protected:
  explicit Renderable(
      std::shared_ptr<geometry::Geometry> geometry,
      std::shared_ptr<graphics::CPUMaterial> material);

private:
  std::shared_ptr<geometry::Geometry> geometry_;
  std::shared_ptr<graphics::CPUMaterial> material_;
};

} // namespace scene_graph

} // namespace rigel
