#pragma once

#include <concepts>
#include <ios>
#include <stdexcept>
#include <utility>

namespace rigel::utilities {

template <std::integral To, std::integral From> constexpr To NumericCast(const From value) {
  if (!std::in_range<To>(value)) {
    throw std::overflow_error("Numeric cast out of range.");
  }

  return static_cast<To>(value);
}

template <std::integral To> constexpr To NumericCast(const std::streampos &position) {
  const auto offset = static_cast<std::streamoff>(position);

  if (!std::in_range<To>(offset)) {
    throw std::overflow_error("Stream position is invalid or exceeds 4GB limit.");
  }

  return static_cast<To>(offset);
}

} // namespace rigel::utilities
