#pragma once

#include <filesystem>

namespace rigel {

namespace geometry {
class Geometry;
}

namespace obj {

[[nodiscard]] geometry::Geometry Import(const std::filesystem::path &path);

}

} // namespace rigel
