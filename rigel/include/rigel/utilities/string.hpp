#pragma once

#include <charconv>
#include <string>
#include <string_view>
#include <vector>

#include "rigel/exception.hpp"

namespace rigel::utilities {

[[nodiscard]] std::wstring Widen(const std::string &narrow);

void Split(
    std::vector<std::string_view> &split,
    const std::string_view &string,
    const char delimiter);

template <typename T> [[nodiscard]] T FromString(const std::string_view &string) {
  T value;
  const auto *last = string.data() + string.size();
  const auto result = std::from_chars(string.data(), last, value);

  if (std::errc::invalid_argument == result.ec) {
    throw Exception("Failed to convert to primitive: " + std::string(string));
  } else if (std::errc::result_out_of_range == result.ec) {
    throw Exception("Failed to convert to primitive: " + std::string(string));
  } else if (result.ptr != last) {
    throw Exception("Failed to convert to primitive: " + std::string(string));
  }

  return value;
}

} // namespace rigel::utilities
