#include "rigel/scene_graph/renderable.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Renderable> Renderable::Create(const std::uint32_t asset_index) {
  struct RenderablePassThrough : public Renderable {
    explicit RenderablePassThrough(const std::uint32_t asset_index) : Renderable(asset_index) {}
  };

  return std::make_shared<RenderablePassThrough>(asset_index);
}

Renderable::Renderable(const std::uint32_t asset_index) : asset_index_(asset_index) {}

} // namespace rigel::scene_graph
