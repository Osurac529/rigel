#pragma once

#include <filesystem>

#include "rigel/graphics/asset_library_builder.hpp"

namespace rigel {

namespace geometry {
class Geometry;
}

namespace obj {

struct Options {
  bool center = false;
};

[[nodiscard]] geometry::Geometry
Import(const std::filesystem::path &path, const Options &options = {});

void Import(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const std::filesystem::path &path,
    const graphics::CPUAssetLibraryBuilder::Options &options);

} // namespace obj

} // namespace rigel
