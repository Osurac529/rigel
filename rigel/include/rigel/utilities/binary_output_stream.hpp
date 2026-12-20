#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <type_traits>
#include <vector>

namespace rigel::utilities {

class BinaryOutputStream {
public:
  explicit BinaryOutputStream(const std::filesystem::path &path);

  BinaryOutputStream &Write(std::byte value);

  BinaryOutputStream &Write(bool value);

  BinaryOutputStream &Write(std::int8_t value);

  BinaryOutputStream &Write(std::uint8_t value);

  BinaryOutputStream &Write(std::int16_t value);

  BinaryOutputStream &Write(std::uint16_t value);

  BinaryOutputStream &Write(std::int32_t value);

  BinaryOutputStream &Write(std::uint32_t value);

  BinaryOutputStream &Write(std::int64_t value);

  BinaryOutputStream &Write(std::uint64_t value);

  BinaryOutputStream &Write(float value);

  BinaryOutputStream &Write(const std::string &value);

  BinaryOutputStream &Write(const std::vector<std::byte> &value);

  BinaryOutputStream &Write(const void *data, std::streamsize size);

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
