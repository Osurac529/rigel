#pragma once

#include <filesystem>

#include "rigel/image/image2d_fwd.hpp"

namespace rigel::image {

struct ImageExporter {
  struct Options {
    Options();

    // if the format supports binary use it
    bool binary = false;
  };

  ImageExporter() = delete;

  static void
  Export(const std::filesystem::path &path, const Image2DRGB8 &image, const Options &options = {});

  static void
  Export(const std::filesystem::path &path, const Image2DRGBA8 &image, const Options &options = {});
};

} // namespace rigel::image
