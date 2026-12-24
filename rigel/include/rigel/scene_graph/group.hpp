#pragma once

#include <memory>
#include <vector>

#include "rigel/scene_graph/leaf.hpp"

namespace rigel::scene_graph {

class Group : public Leaf {
public:
  [[nodiscard]] static std::shared_ptr<Group> Create();

  void PreOrderTraverse(State state) override;

  void PostOrderTraverse(State state) override;

  void AddChild(std::shared_ptr<Node> child);

  void RemoveChild(const std::shared_ptr<Node> &child);

  [[nodiscard]] const std::vector<std::shared_ptr<Node>> &children() const;

protected:
  Group() = default;

private:
  std::vector<std::shared_ptr<Node>> children_;
};

} // namespace rigel::scene_graph
