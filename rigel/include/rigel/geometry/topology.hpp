#pragma once

#include <cstdint>

namespace rigel::geometry {

enum class Topology : std::uint8_t {
  UNKNOWN,
  POINT_LIST,
  LINE_LIST,
  LINE_STRIP,
  TRIANGLE_LIST,
  TRIANGLE_STRIP
};

} // namespace rigel::geometry
