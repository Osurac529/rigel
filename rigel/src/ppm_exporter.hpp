#pragma once

#include <filesystem>

#include "rigel/image/image2d.hpp"

namespace rigel::image {

enum class PPMFormat { ASCII, BINARY };

void ExportPPM(
    const std::filesystem::path &path,
    const Image2DRGB8 &image,
    PPMFormat format = PPMFormat::ASCII);

} // namespace rigel::image
