#include "rigel/scene_graph/node.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Node> Node::parent() const {
  return parent_.lock();
}

void Node::parent(const std::shared_ptr<Node> &node) {
  parent_ = node;
}

void Node::joint_index(const std::uint32_t joint_index) {
  joint_index_ = joint_index;
}

std::uint32_t Node::joint_index() const {
  return joint_index_;
}

} // namespace rigel::scene_graph
