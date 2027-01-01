#pragma once

#include <optional>
#include <variant>

#include "rigel/math/math.hpp"
#include "rigel/scene_graph/group.hpp"

namespace rigel::scene_graph {

class Transform : public Group {
public:
  [[nodiscard]] static std::shared_ptr<Transform> CreateMatrix(const math::mat4x4f &matrix);

  [[nodiscard]] static std::shared_ptr<Transform> CreateTranslationRotationScale(
      const math::vec3f &translation,
      const math::quaternionf &rotation,
      const math::vec3f &scal);

  [[nodiscard]] static std::shared_ptr<Transform>
  CreateTranslationRotation(const math::vec3f &translation, const math::quaternionf &rotation);

  [[nodiscard]] static std::shared_ptr<Transform>
  CreateTranslationScale(const math::vec3f &translation, const math::vec3f &scale);

  [[nodiscard]] static std::shared_ptr<Transform>
  CreateRotationScale(const math::quaternionf &rotation, const math::vec3f &scale);

  [[nodiscard]] static std::shared_ptr<Transform> CreateTranslation(const math::vec3f &translation);

  [[nodiscard]] static std::shared_ptr<Transform> CreateScale(const math::vec3f &scale);

  [[nodiscard]] static std::shared_ptr<Transform> CreateRotation(const math::quaternionf &rotation);

  void PreOrderTraverse(State state) override;

  void PostOrderTraverse(State state) override;

  [[nodiscard]] math::mat4x4f matrix() const;

  [[nodiscard]] void matrix(const math::mat4x4f &matrix);

  [[nodiscard]] math::vec3f translation() const;

  [[nodiscard]] void translation(const math::vec3f &translation);

  [[nodiscard]] math::quaternionf rotation() const;

  [[nodiscard]] void rotation(const math::quaternionf &rotation);

  [[nodiscard]] math::vec3f scale() const;

  [[nodiscard]] void scale(const math::vec3f &scale);

protected:
  explicit Transform(const math::mat4x4f &matrix);

  // using vec4f for translation to distinguish constructors
  explicit Transform(
      const math::vec4f &translation,
      const math::quaternionf &rotation,
      const math::vec3f &scale);

  explicit Transform(const math::vec4f &translation, const math::quaternionf &rotation);

  explicit Transform(const math::vec4f &translation, const math::vec3f &scale);

  explicit Transform(const math::quaternionf &rotation, const math::vec3f &scale);

  explicit Transform(const math::vec4f &translation);

  explicit Transform(const math::quaternionf &rotation);

  explicit Transform(const math::vec3f &scale);

private:
  struct Transforms {
    std::optional<math::vec4f> translation;
    std::optional<math::quaternionf> rotation;
    std::optional<math::vec3f> scale;
  };

  // Don't need monostate because by design cannot be empty.
  std::variant<math::mat4x4f, Transforms> transform_;
};

} // namespace rigel::scene_graph
