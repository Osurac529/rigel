#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "rigel/math/math.hpp"

namespace rigel::utilities {

class BinaryInputStream {
public:
  explicit BinaryInputStream(const std::filesystem::path &path);

  BinaryInputStream &Read(std::byte &value);

  BinaryInputStream &Read(std::int8_t &value);

  BinaryInputStream &Read(std::uint8_t &value);

  BinaryInputStream &Read(std::int16_t &value);

  BinaryInputStream &Read(std::uint16_t &value);

  BinaryInputStream &Read(std::int32_t &value);

  BinaryInputStream &Read(std::uint32_t &value);

  BinaryInputStream &Read(std::int64_t &value);

  BinaryInputStream &Read(std::uint64_t &value);

  BinaryInputStream &Read(float &value);

  BinaryInputStream &Read(std::string &value);

  BinaryInputStream &Read(std::vector<std::byte> &value);

  BinaryInputStream &Read(std::byte *data, std::size_t size);

  std::ifstream &stream();

private:
  std::ifstream stream_;
};

} // namespace rigel::utilities
