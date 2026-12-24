#include "rigel/image/image_exporter.hpp"

#include <iostream>

#include "../import_export/ppm_exporter.hpp"
#include "rigel/exception.hpp"

namespace rigel::image {

ImageExporter::Options::Options() = default;

void ImageExporter::Export(
    const std::filesystem::path &path,
    const Image2DRGB8 &image,
    const Options &options) {
  const std::string extension = path.extension().generic_string();

  if (".ppm" == extension) {
    ppm::Export(path, image, options.binary ? ppm::Format::BINARY : ppm::Format::ASCII);
  } else {
    throw Exception("No exporter for image extension: " + extension);
  }
}

void ImageExporter::Export(
    const std::filesystem::path &path,
    [[maybe_unused]] const Image2DRGBA8 &image,
    [[maybe_unused]] const Options &options) {
  const std::string extension = path.extension().generic_string();

  if (".ppm" == extension) {
    std::cout << "ppm does not support RGBA\n";
  } else {
    throw Exception("No exporter for image extension: " + extension);
  }
}

} // namespace rigel::image
