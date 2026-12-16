#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "rigel/utilities/binary_input_stream.hpp"

namespace rigel::marshall {

class BinaryInputArchive;

template <typename T> void InvokeCallOperatorOrFunction(T &obj, BinaryInputArchive &archive) {
  if constexpr (requires { std::forward<T>(obj)(archive); }) {
    std::forward<T>(obj)(archive);
  } else {
    Marshall(archive, obj);
  }
}

class BinaryInputArchive {
public:
  explicit BinaryInputArchive(const std::filesystem::path &path) : stream_(path) {}

  template <typename T> void operator()(T &value) { InvokeCallOperatorOrFunction(value, *this); }

  template <typename T>
    requires std::is_enum_v<T>
  void operator()(T &value) {
    std::underlying_type_t<T> underlying_value;
    operator()(underlying_value);
    value = static_cast<T>(underlying_value);
  }

  template <typename T> void operator()(std::vector<T> &vector) {
    std::size_t size = 0;
    stream_.Read(size);

    vector.clear();
    vector.reserve(size);

    for (std::size_t i = 0; i < size; ++i) {
      T entry{};
      operator()(entry);
      vector.push_back(std::move(entry));
    }
  }

  void operator()(void *data, const std::size_t bytes_size) {
    stream_.Read(static_cast<std::byte *>(data), bytes_size);
  }

  void operator()(std::string &value) { stream_.Read(value); }

  void operator()(std::vector<std::byte> &vector) { stream_.Read(vector); }

  void operator()(std::byte &value) { stream_.Read(value); }

  void operator()(bool &value) { stream_.Read(value); }

  void operator()(std::uint8_t &value) { stream_.Read(value); }

  void operator()(std::uint16_t &value) { stream_.Read(value); }

  void operator()(std::int16_t &value) { stream_.Read(value); }

  void operator()(std::uint32_t &value) { stream_.Read(value); }

  void operator()(std::int32_t &value) { stream_.Read(value); }

  void operator()(std::uint64_t &value) { stream_.Read(value); }

  void operator()(std::int64_t &value) { stream_.Read(value); }

  void operator()(float &value) { stream_.Read(value); }

private:
  utilities::BinaryInputStream stream_;
};

} // namespace rigel::marshall
