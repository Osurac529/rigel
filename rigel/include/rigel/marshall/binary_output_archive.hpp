#pragma once

#include <array>
#include <concepts>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "rigel/utilities/binary_output_stream.hpp"

namespace rigel::marshall {

class BinaryOutputArchive;

template <typename T>
void InvokeCallOperatorOrFunction(const T &obj, BinaryOutputArchive &archive) {
  if constexpr (requires { std::forward<T>(obj)(archive); }) {
    std::forward<T>(obj)(archive);
  } else {
    Marshall(archive, obj);
  }
}

template <typename T> void InvokeCallOperatorOrFunction(T &obj, BinaryOutputArchive &archive) {
  if constexpr (requires { std::forward<T>(obj)(archive); }) {
    std::forward<T>(obj)(archive);
  } else {
    Marshall(archive, obj);
  }
}

class BinaryOutputArchive {
public:
  explicit BinaryOutputArchive(const std::filesystem::path &path) : stream_(path) {}

  template <typename T> void operator()(const T &value) {
    InvokeCallOperatorOrFunction(value, *this);
  }

  template <typename T> void operator()(T &value) { InvokeCallOperatorOrFunction(value, *this); }

  template <typename T>
    requires std::is_enum_v<T>
  void operator()(const T &value) {
    operator()(static_cast<std::underlying_type_t<T>>(value));
  }

  template <typename T>
    requires std::is_enum_v<T>
  void operator()(T &value) {
    operator()(static_cast<std::underlying_type_t<T>>(value));
  }

  template <typename T> void operator()(const std::vector<T> &vector) {
    stream_.Write(vector.size());

    for (const T &entry : vector) {
      operator()(entry);
    }
  }

  template <typename T> void operator()(std::vector<T> &vector) {
    stream_.Write(vector.size());

    for (T &entry : vector) {
      operator()(entry);
    }
  }

  void operator()(const void *data, const std::streamsize bytes_size) {
    stream_.Write(data, bytes_size);
  }

  void operator()(const std::string &value) { stream_.Write(value); }

  void operator()(const std::vector<std::byte> &vector) { stream_.Write(vector); }

  void operator()(const std::byte value) { stream_.Write(value); }

  void operator()(const bool value) { stream_.Write(value); }

  void operator()(const std::uint8_t value) { stream_.Write(value); }

  void operator()(const std::uint16_t value) { stream_.Write(value); }

  void operator()(const std::int16_t value) { stream_.Write(value); }

  void operator()(const std::uint32_t value) { stream_.Write(value); }

  void operator()(const std::int32_t value) { stream_.Write(value); }

  void operator()(const std::uint64_t value) { stream_.Write(value); }

  void operator()(const std::int64_t value) { stream_.Write(value); }

  void operator()(const float value) { stream_.Write(value); }

private:
  utilities::BinaryOutputStream stream_;
};

} // namespace rigel::marshall
