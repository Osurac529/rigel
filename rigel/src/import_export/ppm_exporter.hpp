#pragma once

#include <cstdint>
#include <filesystem>

#include "rigel/image/image2d.hpp"

namespace rigel::ppm {

enum class Format : std::uint8_t { ASCII, BINARY };

void Export(
    const std::filesystem::path &path,
    const image::Image2DRGB8 &image,
    Format format = Format::ASCII);

} // namespace rigel::ppm
