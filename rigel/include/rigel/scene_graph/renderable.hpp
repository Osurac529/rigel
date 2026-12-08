#pragma once

#include "rigel/scene_graph/leaf.hpp"

namespace rigel::scene_graph {

class Renderable : public Leaf {
public:
  [[nodiscard]] static std::shared_ptr<Renderable> Create();

  void Traverse(State &state) override;

protected:
  Renderable() = default;

private:
};

} // namespace rigel::scene_graph
