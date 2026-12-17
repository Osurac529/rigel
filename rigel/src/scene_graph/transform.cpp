#include "rigel/scene_graph/transform.hpp"

namespace rigel::scene_graph {

std::shared_ptr<Transform> Transform::Create(const math::mat4x4f &matrix) {
  struct TransformPassThrough : public Transform {
    explicit TransformPassThrough(const math::mat4x4f &matrix) : Transform(matrix) {}
  };

  return std::make_shared<TransformPassThrough>(matrix);
}

Transform::Transform(const math::mat4x4f &matrix) : matrix_(matrix) {}

void Transform::PreOrderTraverse(State state) {
  state.matrix = state.matrix * matrix_;

  Group::PreOrderTraverse(state);
}

void Transform::PostOrderTraverse(State state) {
  state.matrix = state.matrix * matrix_;

  Group::PostOrderTraverse(state);
}

const math::mat4x4f &Transform::matrix() const {
  return matrix_;
}

math::mat4x4f &Transform::matrix() {
  return matrix_;
}

} // namespace rigel::scene_graph
