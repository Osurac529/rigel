#include "rigel/scene_graph/renderable.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Renderable> Renderable::Create(
    std::shared_ptr<geometry::Geometry> geometry,
    std::shared_ptr<graphics::CPUMaterial> material) {
  struct RenderablePassThrough : public Renderable {
    explicit RenderablePassThrough(
        std::shared_ptr<geometry::Geometry> geometry,
        std::shared_ptr<graphics::CPUMaterial> material)
        : Renderable(std::move(geometry), std::move(material)) {}
  };

  return std::make_shared<RenderablePassThrough>(std::move(geometry), std::move(material));
}

Renderable::Renderable(
    std::shared_ptr<geometry::Geometry> geometry,
    std::shared_ptr<graphics::CPUMaterial> material)
    : geometry_(std::move(geometry)), material_(std::move(material)) {}

void Renderable::Traverse(State &) {
  // todo
}

} // namespace rigel::scene_graph
