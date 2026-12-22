#pragma once

#include <concepts>
#include <stdexcept>
#include <utility>

namespace rigel::utilities {

template <std::integral To, std::integral From> constexpr To NumericCast(const From value) {
  if (!std::in_range<To>(value)) {
    throw std::overflow_error("Numeric cast out of range");
  }

  return static_cast<To>(value);
}

} // namespace rigel::utilities
