#include "rigel/scene_graph/renderable.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Renderable> Renderable::Create() {
  struct RenderablePassThrough : public Renderable {
    RenderablePassThrough() = default;
  };

  return std::make_shared<RenderablePassThrough>();
}

void Renderable::Traverse(State &) {
  // todo
}

} // namespace rigel::scene_graph
