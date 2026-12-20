#include "rigel/utilities/binary_output_stream.hpp"

#include "rigel/exception.hpp"
#include "rigel/utilities/safe_numeric_cast.hpp"

namespace rigel::utilities {

BinaryOutputStream::BinaryOutputStream(const std::filesystem::path &path)
    : stream_(path, std::ofstream::binary) {
  stream_.exceptions(std::ofstream::badbit | std::ofstream::eofbit | std::ofstream::failbit);
}

BinaryOutputStream &BinaryOutputStream::Write(const std::byte value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const bool value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::int8_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::uint8_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::int16_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::uint16_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::int32_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::uint32_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::int64_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::uint64_t value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const float value) {
  stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::string &value) {
  if (value.length() > std::numeric_limits<std::uint16_t>::max()) {
    throw Exception("String too long.");
  }

  const auto length = static_cast<std::uint16_t>(value.length());
  Write(length);

  stream_.write(value.data(), length);

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const std::vector<std::byte> &value) {
  Write(value.size());

  stream_.write(
      reinterpret_cast<const char *>(value.data()), SafeNumericCast<std::streamsize>(value.size()));

  return *this;
}

BinaryOutputStream &BinaryOutputStream::Write(const void *data, const std::streamsize size) {
  stream_.write(reinterpret_cast<const char *>(data), size);

  return *this;
}

std::ofstream &BinaryOutputStream::stream() {
  return stream_;
}

} // namespace rigel::utilities
