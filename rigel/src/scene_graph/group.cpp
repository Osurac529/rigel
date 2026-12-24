#include "rigel/scene_graph/group.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Group> Group::Create() {
  struct GroupPassThrough : public Group {
    GroupPassThrough() = default;
  };

  return std::make_shared<GroupPassThrough>();
}

void Group::PreOrderTraverse(State state) {
  Node::PreOrderTraverse(state);

  for (const std::shared_ptr<Node> &child : children_) {
    child->PreOrderTraverse(state);
  }
}

void Group::PostOrderTraverse(State state) {
  for (const std::shared_ptr<Node> &child : children_) {
    child->PostOrderTraverse(state);
  }

  Node::PostOrderTraverse(state);
}

void Group::AddChild(std::shared_ptr<Node> child) {
  std::dynamic_pointer_cast<Leaf>(child)->parent(shared_from_this());

  children_.push_back(std::move(child));
}

void Group::RemoveChild(const std::shared_ptr<Node>& child) {
  children_.erase(children_.begin(), std::remove(children_.begin(), children_.end(), child));
}

[[nodiscard]] const std::vector<std::shared_ptr<Node>> &Group::children() const {
  return children_;
}

} // namespace rigel::scene_graph
