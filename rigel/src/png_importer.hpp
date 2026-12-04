#pragma once

#include <filesystem>

#include "rigel/image/image2d.hpp"

namespace rigel::image {

void ImportPNG(Image2DR8 &image, const std::filesystem::path &path);

void ImportPNG(Image2DRG8 &image, const std::filesystem::path &path);

void ImportPNG(Image2DRGB8 &image, const std::filesystem::path &path);

void ImportPNG(Image2DRGBA8 &image, const std::filesystem::path &path);

[[nodiscard]] Header ReadHeaderPNG(const std::filesystem::path &path);

} // namespace rigel::image
