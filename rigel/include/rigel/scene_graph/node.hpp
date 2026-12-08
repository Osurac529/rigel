#pragma once

#include <memory>

namespace rigel::scene_graph {

struct State;

class Node : public std::enable_shared_from_this<Node> {
public:
  virtual ~Node() = default;

  virtual void Traverse(State &state) = 0;

protected:
  Node() = default;
};

} // namespace rigel::scene_graph
