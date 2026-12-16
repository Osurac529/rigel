#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <type_traits>
#include <vector>

#include "rigel/math/math.hpp"

namespace rigel::utilities {

class BinaryOutputStream {
public:
  explicit BinaryOutputStream(const std::filesystem::path &path);

  BinaryOutputStream &Write(const std::byte value);

  BinaryOutputStream &Write(const bool value);

  BinaryOutputStream &Write(const std::int8_t value);

  BinaryOutputStream &Write(const std::uint8_t value);

  BinaryOutputStream &Write(const std::int16_t value);

  BinaryOutputStream &Write(const std::uint16_t value);

  BinaryOutputStream &Write(const std::int32_t value);

  BinaryOutputStream &Write(const std::uint32_t value);

  BinaryOutputStream &Write(const std::int64_t value);

  BinaryOutputStream &Write(const std::uint64_t value);

  BinaryOutputStream &Write(const float value);

  BinaryOutputStream &Write(const std::string &value);

  BinaryOutputStream &Write(const std::vector<std::byte> &value);

  BinaryOutputStream &Write(const std::byte *data, std::size_t size);

  template <typename T>
    requires std::is_enum_v<T>
  BinaryOutputStream &Write(const T &value) {
    Write(static_cast<std::underlying_type_t<T>>(value));

    return *this;
  }

  std::ofstream &stream();

private:
  std::ofstream stream_;
};

} // namespace rigel::utilities
