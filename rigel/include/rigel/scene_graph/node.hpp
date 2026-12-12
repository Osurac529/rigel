#pragma once

#include <memory>

namespace rigel::scene_graph {

struct State;

class Node : public std::enable_shared_from_this<Node> {
public:
  Node(const Node &) = default;
  Node(Node &&) = default;
  Node &operator=(const Node &) = default;
  Node &operator=(Node &&) = default;
  virtual ~Node() = default;

  virtual void Traverse(State &state) = 0;

protected:
  Node() = default;
};

} // namespace rigel::scene_graph
