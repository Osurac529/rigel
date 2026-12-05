#pragma once

#include <array>
#include <cstdint>

#include "rigel/utilities/byte_suffix.hpp"

using rigel::utilities::operator""_b;

namespace rigel::rm {

enum class ChunkType : std::uint16_t {
  VERTEX_BUFFER = 1,
  VERTEX_BUFFER_LAYOUT = 2,
  INDEX_BUFFER = 3,
  SPHERE_BOUNDING_VOLUME = 4,
  AABB_BOUNDING_VOLUME = 5,
  OBB_BOUNDING_VOLUME = 6,
  MATERIAL = 7,
  END = 8
};

enum class TextureSource : std::uint8_t { NONE = 1, EMBEDDED = 2, FILE = 3 };

using UUIDv4 = std::array<std::byte, 16>;

inline const UUIDv4 UUID = {0x81_b, 0x87_b, 0xd9_b, 0x67_b, 0x24_b, 0x86_b, 0x49_b, 0xec_b,
                            0xb8_b, 0x23_b, 0x80_b, 0x32_b, 0x8e_b, 0x9c_b, 0x9c_b, 0xb0_b};

inline const std::uint16_t VERSION = 1;

} // namespace rigel::rm
