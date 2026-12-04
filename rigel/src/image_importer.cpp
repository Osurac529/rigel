#include "rigel/image/image_importer.hpp"

#include <iostream>

#include "png_importer.hpp"
#include "rigel/exception.hpp"
#include "rigel/image/image2d.hpp"

namespace rigel::image {

namespace {

template <typename T>
void ImportInternal(T &image, const std::filesystem::path &path, const ImageImporter::Options &) {
  const std::string extension = path.extension().generic_string();

  if (".png" == extension) {
    return ImportPNG(image, path);
  }

  throw Exception("No importer for image extension: " + extension);
}

} // namespace

void ImageImporter::Import(
    Image2DR8 &image,
    const std::filesystem::path &path,
    const Options &options) {
  ImportInternal(image, path, options);
}

void ImageImporter::Import(
    Image2DRG8 &image,
    const std::filesystem::path &path,
    const Options &options) {
  ImportInternal(image, path, options);
}

void ImageImporter::Import(
    Image2DRGB8 &image,
    const std::filesystem::path &path,
    const Options &options) {
  ImportInternal(image, path, options);
}

void ImageImporter::Import(
    Image2DRGBA8 &image,
    const std::filesystem::path &path,
    const Options &options) {
  ImportInternal(image, path, options);
}

} // namespace rigel::image
