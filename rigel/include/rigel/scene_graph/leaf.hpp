#pragma once

#include <memory>

#include "rigel/scene_graph/node.hpp"

namespace rigel::scene_graph {

class Leaf : public Node {
public:
  [[nodiscard]] std::shared_ptr<Node> parent() const;

  void parent(const std::shared_ptr<Node> &node);

protected:
  Leaf() = default;

private:
  std::weak_ptr<Node> parent_;
};

} // namespace rigel::scene_graph
