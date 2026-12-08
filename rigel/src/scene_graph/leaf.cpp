#include "rigel/scene_graph/leaf.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Node> Leaf::parent() const {
  return parent_.lock();
}

void Leaf::parent(const std::shared_ptr<Node> &node) {
  parent_ = node;
}

} // namespace rigel::scene_graph
