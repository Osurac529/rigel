#include "jpg_importer.hpp"

#include "jpeglib.h"

namespace rigel::jpg {

void Import(const std::filesystem::path &) {
  jpeg_decompress_struct cinfo{};
  jpeg_create_decompress(&cinfo);

  jpeg_read_header(&cinfo, TRUE);

  //cinfo.out_color_space = JCS_RGB;

  jpeg_start_decompress(&cinfo);
}

} // namespace rigel::jpg
