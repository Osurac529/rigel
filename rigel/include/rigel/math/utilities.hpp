#pragma once

#include <cmath>
#include <numbers>

namespace rigel::math {

inline float ToDegrees(const float radians) {
  return static_cast<float>(radians / std::numbers::pi * 180.0);
}

inline float ToRadians(const float degrees) {
  return static_cast<float>(degrees / 180.0 * std::numbers::pi);
}

} // namespace rigel::math
