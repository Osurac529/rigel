#pragma once

#include <cstddef>

namespace rigel::utilities {

inline constexpr std::byte operator""_b(unsigned long long int val) {
  return static_cast<std::byte>(val);
}

} // namespace rigel::utilities
