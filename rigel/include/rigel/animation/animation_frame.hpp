#pragma once

#include <variant>

#include "rigel/math/math.hpp"

namespace rigel::animation {

struct AnimationFrame {
  float time_stamp = 0;
  std::variant<std::monostate, math::vec3f, math::quaternionf> property;
};

} // namespace rigel::animation
