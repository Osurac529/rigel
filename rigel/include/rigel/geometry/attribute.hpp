#pragma once

#include <variant>
#include <vector>

#include "rigel/math/math.hpp"

namespace rigel::geometry {

using Attribute = std::variant<
    std::monostate,
    math::vec2f,
    math::vec3f,
    math::vec4f,
    math::vec2u,
    math::vec3u,
    math::vec4u>;

using AttributeVector = std::variant<
    std::monostate,
    std::vector<math::vec2f>,
    std::vector<math::vec3f>,
    std::vector<math::vec4f>,
    std::vector<math::vec2u>,
    std::vector<math::vec3u>,
    std::vector<math::vec4u>>;

} // namespace rigel::geometry
