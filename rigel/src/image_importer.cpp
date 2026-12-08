#include "rigel/image/image_importer.hpp"

#include <iostream>

#include "png_importer.hpp"
#include "rigel/exception.hpp"
#include "rigel/image/image2d.hpp"

namespace rigel::image {

namespace {

template <typename T>
void ImportInternal(T &image, const std::filesystem::path &path, const ImageImporter::Options &) {
  const std::filesystem::path extension = path.extension().generic_string();

  if (".png" == extension) {
    return png::Import(image, path);
  }

  throw Exception(
      "Unknown image import extension: " + extension.generic_string() +
      " from path: " + path.generic_string());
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

Header ImageImporter::ReadHeader(const std::filesystem::path &path) {
  const std::string extension = path.extension().generic_string();

  if (".png" == extension) {
    return png::ReadHeader(path);
  }

  throw Exception(
      "No importer for image extension: " + extension + " from path: " + path.generic_string());
}

} // namespace rigel::image
