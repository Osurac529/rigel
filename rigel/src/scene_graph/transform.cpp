#include "rigel/scene_graph/transform.hpp"

#include "rigel/exception.hpp"

namespace rigel::scene_graph {

namespace {

struct TransformPassThrough : public Transform {
  explicit TransformPassThrough(const math::mat4x4f &matrix) : Transform(matrix) {}

  explicit TransformPassThrough(
      const math::vec4f &translation,
      const math::quaternionf &rotation,
      const math::vec3f &scale)
      : Transform(translation, rotation, scale) {}

  explicit TransformPassThrough(const math::vec4f &translation, const math::quaternionf &rotation)
      : Transform(translation, rotation) {}

  explicit TransformPassThrough(const math::vec4f &translation, const math::vec3f &scale)
      : Transform(translation, scale) {}

  explicit TransformPassThrough(const math::quaternionf &rotation, const math::vec3f &scale)
      : Transform(rotation, scale) {}

  explicit TransformPassThrough(const math::vec4f &translation) : Transform(translation) {}

  explicit TransformPassThrough(const math::quaternionf &rotation) : Transform(rotation) {}

  explicit TransformPassThrough(const math::vec3f &scale) : Transform(scale) {}
};

} // namespace

std::shared_ptr<Transform> Transform::CreateMatrix(const math::mat4x4f &matrix) {
  return std::make_shared<TransformPassThrough>(matrix);
}

std::shared_ptr<Transform> Transform::CreateTranslation(const math::vec3f &translation) {
  return std::make_shared<TransformPassThrough>(translation.Homogeneous());
}

std::shared_ptr<Transform> Transform::CreateScale(const math::vec3f &scale) {
  return std::make_shared<TransformPassThrough>(scale);
}

std::shared_ptr<Transform> Transform::CreateRotation(const math::quaternionf &rotation) {
  return std::make_shared<TransformPassThrough>(rotation);
}

std::shared_ptr<Transform>
Transform::CreateTranslationScale(const math::vec3f &translation, const math::vec3f &scale) {
  return std::make_shared<TransformPassThrough>(translation.Homogeneous(), scale);
}

std::shared_ptr<Transform> Transform::CreateTranslationRotation(
    const math::vec3f &translation,
    const math::quaternionf &rotation) {
  return std::make_shared<TransformPassThrough>(translation.Homogeneous(), rotation);
}

std::shared_ptr<Transform> Transform::CreateTranslationRotationScale(
    const math::vec3f &translation,
    const math::quaternionf &rotation,
    const math::vec3f &scale) {
  return std::make_shared<TransformPassThrough>(translation.Homogeneous(), rotation, scale);
}

std::shared_ptr<Transform>
Transform::CreateRotationScale(const math::quaternionf &rotation, const math::vec3f &scale) {
  return std::make_shared<TransformPassThrough>(rotation, scale);
}

Transform::Transform(const math::mat4x4f &matrix) : transform_(matrix) {}

Transform::Transform(
    const math::vec4f &translation,
    const math::quaternionf &rotation,
    const math::vec3f &scale)
    : transform_(Transforms{.translation = translation, .rotation = rotation, .scale = scale}) {}

Transform::Transform(const math::vec4f &translation, const math::quaternionf &rotation)
    : transform_(Transforms{.translation = translation, .rotation = rotation}) {}

Transform::Transform(const math::vec4f &translation, const math::vec3f &scale)
    : transform_(Transforms{.translation = translation, .scale = scale}) {}

Transform::Transform(const math::quaternionf &rotation, const math::vec3f &scale)
    : transform_(Transforms{.rotation = rotation, .scale = scale}) {}

Transform::Transform(const math::vec4f &translation)
    : transform_(Transforms{.translation = translation}) {}

Transform::Transform(const math::quaternionf &rotation)
    : transform_(Transforms{.rotation = rotation}) {}

Transform::Transform(const math::vec3f &scale) : transform_(Transforms{.scale = scale}) {}

void Transform::PreOrderTraverse(State state) {
  state.matrix = state.matrix * matrix();

  Group::PreOrderTraverse(state);
}

void Transform::PostOrderTraverse(State state) {
  state.matrix = state.matrix * matrix();

  Group::PostOrderTraverse(state);
}

math::mat4x4f Transform::matrix() const {
  if (std::holds_alternative<math::mat4x4f>(transform_)) {
    return std::get<math::mat4x4f>(transform_);
  }

  const auto &transforms = std::get<Transforms>(transform_);

  if (transforms.translation && transforms.rotation && transforms.scale) {
    return math::mat4x4f{*transforms.translation} * math::mat4x4f{*transforms.rotation} *
           math::mat4x4f{*transforms.scale};
  }

  if (transforms.translation && transforms.rotation) {
    return math::mat4x4f{*transforms.translation} * math::mat4x4f{*transforms.rotation};
  }

  if (transforms.translation && transforms.scale) {
    return math::mat4x4f(*transforms.translation) * math::mat4x4f{*transforms.scale};
  }

  if (transforms.rotation && transforms.scale) {
    return math::mat4x4f{*transforms.rotation} * math::mat4x4f{*transforms.scale};
  }

  if (transforms.translation) {
    return math::mat4x4f{*transforms.translation};
  }

  if (transforms.rotation) {
    return math::mat4x4f{*transforms.rotation};
  }

  if (transforms.scale) {
    return math::mat4x4f{*transforms.scale};
  }

  throw Exception("Invalid TRS state.");
}

void Transform::matrix(const math::mat4x4f &matrix) {
  transform_ = matrix;
}

math::vec3f Transform::translation() const {
  return std::get<Transforms>(transform_).translation->Unhomogeneous();
}

void Transform::translation(const math::vec3f &translation) {
  std::get<Transforms>(transform_).translation = translation.Homogeneous();
}

math::quaternionf Transform::rotation() const {
  return std::get<Transforms>(transform_).rotation.value();
}

void Transform::rotation(const math::quaternionf &rotation) {
  std::get<Transforms>(transform_).rotation = rotation;
}

math::vec3f Transform::scale() const {
  return std::get<Transforms>(transform_).scale.value();
}

void Transform::scale(const math::vec3f &scale) {
  std::get<Transforms>(transform_).scale = scale;
}

} // namespace rigel::scene_graph
