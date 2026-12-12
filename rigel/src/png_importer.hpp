#pragma once

#include <filesystem>

#include "rigel/image/image2d.hpp"

namespace rigel::png {

void Import(image::Image2DR8 &image, const std::filesystem::path &path);

void Import(image::Image2DRG8 &image, const std::filesystem::path &path);

void Import(image::Image2DRGB8 &image, const std::filesystem::path &path);

void Import(image::Image2DRGBA8 &image, const std::filesystem::path &path);

void Import(image::Image2DR8 &image, const std::byte *data, std::size_t size);

void Import(image::Image2DRG8 &image, const std::byte *data, std::size_t size);

void Import(image::Image2DRGB8 &image, const std::byte *data, std::size_t size);

void Import(image::Image2DRGBA8 &image, const std::byte *data, std::size_t size);

[[nodiscard]] image::Header ReadHeader(const std::filesystem::path &path);

[[nodiscard]] image::Header ReadHeader(const std::byte *data, std::size_t size);

} // namespace rigel::png
