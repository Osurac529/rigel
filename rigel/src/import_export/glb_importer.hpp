#pragma once

#include <filesystem>

#include "rigel/graphics/asset_library_builder.hpp"

namespace rigel {

namespace glb {

[[nodiscard]] void Import(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const std::filesystem::path &path,
    const graphics::CPUAssetLibraryBuilder::Options& options);

} // namespace glb

} // namespace rigel
