#include "rigel/utilities/binary_input_stream.hpp"

#include "rigel/exception.hpp"
#include "rigel/utilities/safe_numeric_cast.hpp"

namespace rigel::utilities {

BinaryInputStream::BinaryInputStream(const std::filesystem::path &path)
    : stream_(path, std::ofstream::binary) {
  stream_.exceptions(std::ifstream::badbit | std::ifstream::eofbit | std::ifstream::failbit);
}

BinaryInputStream &BinaryInputStream::Read(std::byte &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(bool &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::int8_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::uint8_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::int16_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::uint16_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::int32_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::uint32_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::int64_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::uint64_t &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(float &value) {
  stream_.read(reinterpret_cast<char *>(&value), sizeof(value));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::string &value) {
  value.clear();

  std::uint16_t length = 0;
  Read(length);

  stream_.read(value.data(), length);

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(std::vector<std::byte> &value) {
  std::size_t size = 0;
  Read(size);

  value.resize(size);

  stream_.read(
      reinterpret_cast<char *>(value.data()), SafeNumericCast<std::streamsize>(value.size()));

  return *this;
}

BinaryInputStream &BinaryInputStream::Read(void *data, const std::streamsize size) {
  stream_.read(reinterpret_cast<char *>(data), size);

  return *this;
}

std::ifstream &BinaryInputStream::stream() {
  return stream_;
}

} // namespace rigel::utilities
