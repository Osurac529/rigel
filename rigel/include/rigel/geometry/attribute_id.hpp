#pragma once

#include <cstdint>
#include <limits>

namespace rigel::geometry {

using AttributeID = std::uint32_t;
constexpr inline std::uint32_t ATTRIBUTE_BEGIN = 0;
constexpr inline std::uint32_t POSITION_ATTRIBUTE = ATTRIBUTE_BEGIN;
constexpr inline std::uint32_t NORMAL_ATTRIBUTE = POSITION_ATTRIBUTE + 1;
constexpr inline std::uint32_t TANGENT_ATTRIBUTE = NORMAL_ATTRIBUTE + 1;
constexpr inline std::uint32_t TEXTURE_ATTRIBUTE_BEGIN = TANGENT_ATTRIBUTE + 1;
constexpr inline std::uint32_t TEXTURE_ATTRIBUTE = TEXTURE_ATTRIBUTE_BEGIN;
constexpr inline std::uint32_t TEXTURE_ATTRIBUTE_END = TEXTURE_ATTRIBUTE_BEGIN + 5;
constexpr inline std::uint32_t COLOR_ATTRIBUTE_BEGIN = TEXTURE_ATTRIBUTE_END + 1;
constexpr inline std::uint32_t COLOR_ATTRIBUTE = COLOR_ATTRIBUTE_BEGIN;
constexpr inline std::uint32_t COLOR_ATTRIBUTE_END = 11;
constexpr inline std::uint32_t ATTRIBUTE_END = COLOR_ATTRIBUTE_END;
constexpr inline std::uint32_t EMPTY_ATTRIBUTE = std::numeric_limits<std::uint32_t>::max();

} // namespace rigel::geometry
