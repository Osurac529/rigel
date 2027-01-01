#pragma once

#include <functional>
#include <memory>

#include "rigel/math/math.hpp"

namespace rigel::scene_graph {

class Node;

//
// This needs to copy quickly since as a traversal happens the state needs to be copied.
//
struct State {
  using Function = std::function<void(const std::shared_ptr<Node> &, const State &)>;

  math::mat4x4f matrix;
  // todo: probably make this a std::reference_wrapper
  std::shared_ptr<Function> function;
};

class Node : public std::enable_shared_from_this<Node> {
public:
  Node(const Node &) = default;
  Node(Node &&) = default;
  Node &operator=(const Node &) = default;
  Node &operator=(Node &&) = default;
  virtual ~Node() = default;

  virtual void PreOrderTraverse(State state) { // NOLINT(performance-unnecessary-value-param)
    Traverse(state);
  }

  virtual void PostOrderTraverse(State state) { // NOLINT(performance-unnecessary-value-param)
    Traverse(state);
  }

  [[nodiscard]] std::shared_ptr<Node> parent() const;

  void parent(const std::shared_ptr<Node> &node);

  [[nodiscard]] std::uint32_t joint_index() const;

  void joint_index(std::uint32_t joint_index);

protected:
  Node() = default;

  void Traverse(const State &state) {
    if (state.function && *state.function) {
      (*state.function)(shared_from_this(), state);
    }
  }

private:
  std::weak_ptr<Node> parent_;
  std::uint32_t joint_index_ = std::numeric_limits<std::uint32_t>::max();
};

} // namespace rigel::scene_graph
