#pragma once

#include <filesystem>

#include "rigel/image/image2d_fwd.hpp"

namespace rigel::image {

struct Header {
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t bit_depth;
  std::uint32_t channels;
};

struct ImageImporter {
  struct Options {
    Options();

    // if the format supports binary use it
    bool binary = true;
  };

  ImageImporter() = delete;

  static void
  Import(Image2DR8 &image, const std::filesystem::path &path, const Options &options = {});

  static void
  Import(Image2DRG8 &image, const std::filesystem::path &path, const Options &options = {});

  static void
  Import(Image2DRGB8 &image, const std::filesystem::path &path, const Options &options = {});

  static void
  Import(Image2DRGBA8 &image, const std::filesystem::path &path, const Options &options = {});

  static void
  Import(Image2DR8 &image, const std::byte *data, std::size_t size, const Options &options = {});

  static void
  Import(Image2DRG8 &image, const std::byte *data, std::size_t size, const Options &options = {});

  static void
  Import(Image2DRGB8 &image, const std::byte *data, std::size_t size, const Options &options = {});

  static void
  Import(Image2DRGBA8 &image, const std::byte *data, std::size_t size, const Options &options = {});

  [[nodiscard]] static Header ReadHeader(const std::filesystem::path &path);

  [[nodiscard]] static Header ReadHeader(const std::byte *data, std::size_t size);
};

} // namespace rigel::image
