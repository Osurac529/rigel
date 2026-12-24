#include "rigel/image/image_importer.hpp"

#include <iostream>

#include "../import_export/jpg_importer.hpp"
#include "../import_export/png_importer.hpp"
#include "rigel/exception.hpp"
#include "rigel/image/image2d.hpp"
#include "rigel/utilities/byte_suffix.hpp"

using rigel::utilities::operator""_b;

namespace rigel::image {

namespace {

constexpr std::string_view PNG_EXTENSION = ".png";
constexpr std::string_view JPG_EXTENSION = ".jpg";

template <typename T>
void ImportInternal(
    T &image,
    const std::filesystem::path &path,
    [[maybe_unused]] const ImageImporter::Options &options) {
  const std::filesystem::path extension = path.extension().generic_string();

  if (PNG_EXTENSION == extension) {
    png::Import(image, path);
  } else if (JPG_EXTENSION == extension) {
    jpg::Import(image, path);
  } else {
    throw Exception(
        "Unknown image import extension: " + extension.generic_string() +
        " from path: " + path.generic_string());
  }
}

[[nodiscard]] bool IsPNG(const std::byte *data, const std::size_t size) {
  constexpr std::array PNG_MAGIC = {0x89_b, 0x50_b, 0x4E_b, 0x47_b, 0x0D_b, 0x0A_b, 0x1A_b, 0x0A_b};

  return size >= PNG_MAGIC.size() && 0 == std::memcmp(data, PNG_MAGIC.data(), PNG_MAGIC.size());
}

[[nodiscard]] bool IsJPG(const std::byte *data, const std::size_t size) {
  constexpr std::array JPEG_MAGIC = {0xFF_b, 0xD8_b};

  return size >= JPEG_MAGIC.size() && 0 == std::memcmp(data, JPEG_MAGIC.data(), JPEG_MAGIC.size());
}

template <typename T>
void ImportInternal(
    T &image,
    const std::byte *data,
    const std::size_t size,
    [[maybe_unused]] const ImageImporter::Options &options) {
  if (IsPNG(data, size)) {
    png::Import(image, data, size);
  } else if (IsJPG(data, size)) {
    jpg::Import(image, data, size);
  } else {
    throw Exception("Unknown image memory import.");
  }
}

} // namespace

ImageImporter::Options::Options() = default;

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

void ImageImporter::Import(
    Image2DR8 &image,
    const std::byte *data,
    const std::size_t size,
    const Options &options) {
  ImportInternal(image, data, size, options);
}

void ImageImporter::Import(
    Image2DRG8 &image,
    const std::byte *data,
    const std::size_t size,
    const Options &options) {
  ImportInternal(image, data, size, options);
}

void ImageImporter::Import(
    Image2DRGB8 &image,
    const std::byte *data,
    const std::size_t size,
    const Options &options) {
  ImportInternal(image, data, size, options);
}

void ImageImporter::Import(
    Image2DRGBA8 &image,
    const std::byte *data,
    const std::size_t size,
    const Options &options) {
  ImportInternal(image, data, size, options);
}

Header ImageImporter::ReadHeader(const std::filesystem::path &path) {
  const std::string extension = path.extension().generic_string();

  if (PNG_EXTENSION == extension) {
    return png::ReadHeader(path);
  }

  if (JPG_EXTENSION == extension) {
    return jpg::ReadHeader(path);
  }

  throw Exception(
      "No importer for image extension: " + extension + " from path: " + path.generic_string());
}

Header ImageImporter::ReadHeader(const std::byte *data, const std::size_t size) {
  if (IsPNG(data, size)) {
    return png::ReadHeader(data, size);
  }

  if (IsJPG(data, size)) {
    return jpg::ReadHeader(data, size);
  }

  throw Exception("No importer for memory image extension.");
}

} // namespace rigel::image
