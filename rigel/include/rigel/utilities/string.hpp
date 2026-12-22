#pragma once

#include <charconv>
#include <string>
#include <string_view>
#include <vector>

#include "rigel/exception.hpp"

namespace rigel::utilities {

[[nodiscard]] std::wstring Widen(const std::string &narrow);

void Split(std::vector<std::string_view> &split, const std::string_view &string, char delimiter);

template <typename T> [[nodiscard]] T FromString(const std::string_view &string) {
  T value{};
  const auto result = std::from_chars(string.data(), string.data() + string.size(), value);

  if (std::errc::invalid_argument == result.ec) {
    throw Exception("Failed to convert to primitive invalid argument: " + std::string(string));
  }

  if (std::errc::result_out_of_range == result.ec) {
    throw Exception("Failed to convert to primitive out of range: " + std::string(string));
  }

  if (result.ptr != string.data() + string.size()) {
    throw Exception("Failed to convert to primitive: " + std::string(string));
  }

  return value;
}

} // namespace rigel::utilities
