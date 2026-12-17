#pragma once

#include "rigel/math/mat4x4.hpp"
#include "rigel/scene_graph/group.hpp"

namespace rigel::scene_graph {

class Transform : public Group {
public:
  [[nodiscard]] static std::shared_ptr<Transform> Create(const math::mat4x4f &matrix = {});

  void PreOrderTraverse(State state) override;

  void PostOrderTraverse(State state) override;

  [[nodiscard]] const math::mat4x4f &matrix() const;

  [[nodiscard]] math::mat4x4f &matrix();

protected:
  explicit Transform(const math::mat4x4f& matrix = {});

private:
  math::mat4x4f matrix_;
};

} // namespace rigel::scene_graph
