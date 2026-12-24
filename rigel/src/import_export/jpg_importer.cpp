#include "jpg_importer.hpp"

#include <cstdio>

#include <jpeglib.h>

#include "rigel/exception.hpp"
#include "rigel/utilities/numeric_cast.hpp"
#include "rigel/utilities/file.hpp"

namespace rigel::jpg {

namespace {

class JPGContext {
public:
  explicit JPGContext(const std::byte *data, const std::size_t size) : JPGContext() {
    jpeg_mem_src(
        &context_, reinterpret_cast<const std::uint8_t *>(data),
        utilities::NumericCast<unsigned long>(size));

    jpeg_read_header(&context_, TRUE);
  }

  explicit JPGContext(const std::filesystem::path &path) : JPGContext() {
    try {
      std::FILE *file = nullptr;

      if (const errno_t error = fopen_s(&file, path.generic_string().c_str(), "rb");
          0 != error) {
        std::ostringstream oss;
        std::array<char, 1024> buffer = {};

        if (0 != strerror_s(buffer.data(), buffer.size(), error)) {
          oss << "strerror_s failed when getting erro string for: " << error;
        } else {
          oss << buffer.data();
        }

        throw Exception("Error opening file: " + oss.str());
      }

      stream_ = utilities::File(file);

      jpeg_stdio_src(&context_, stream_.get());

      jpeg_read_header(&context_, TRUE);
    } catch (const Exception &) {
      Destroy();
      throw;
    }
  }

  JPGContext(const JPGContext &) = delete;
  JPGContext(JPGContext &&) = delete;
  JPGContext &operator=(const JPGContext &) = delete;
  JPGContext &operator=(JPGContext &&) = delete;

  ~JPGContext() { Destroy(); }

  [[nodiscard]] image::Header GetHeader() const {
    return {
        .width = utilities::NumericCast<std::uint32_t>(context_.output_width),
        .height = utilities::NumericCast<std::uint32_t>(context_.output_height),
        .bit_depth = 8,
        .channels = utilities::NumericCast<std::uint32_t>(context_.output_components)};
  }

  void DecodeImage(void *data) {
    // todo: RAII this
    jpeg_start_decompress(&context_);

    const auto width = utilities::NumericCast<std::uint32_t>(context_.output_width);
    const auto num_channels = context_.output_components;
    const auto row_stride = utilities::NumericCast<std::size_t>(width) * num_channels;

    while (context_.output_scanline < context_.output_height) {
      auto *row_ptr =
          reinterpret_cast<std::uint8_t *>(data) + context_.output_scanline * row_stride;
      jpeg_read_scanlines(&context_, &row_ptr, 1);
    }

    jpeg_finish_decompress(&context_);
  }

private:
  JPGContext() {
    context_.err = jpeg_std_error(&error_manager_);
    error_manager_.error_exit = custom_error_exit;

    jpeg_create_decompress(&context_);
  }

  static void custom_error_exit(j_common_ptr cinfo) {
    std::string buffer(JMSG_LENGTH_MAX, ' ');

    (*cinfo->err->format_message)(cinfo, buffer.data());

    throw Exception(buffer);
  }

  void Destroy() {
    jpeg_destroy_decompress(&context_);
  }

  jpeg_error_mgr error_manager_{};
  jpeg_decompress_struct context_{};
  utilities::File stream_;
};

template <typename T> void ImportInternal(T &image, JPGContext &context) {
  const image::Header header = context.GetHeader();

  image.Resize(header.width, header.height);

  context.DecodeImage(image.data());
}

} // namespace

void Import(image::Image2DR8 &image, const std::filesystem::path &path) {
  JPGContext context(path);
  ImportInternal(image, context);
}

void Import(image::Image2DRG8 &image, const std::filesystem::path &path) {
  JPGContext context(path);
  ImportInternal(image, context);
}

void Import(image::Image2DRGB8 &image, const std::filesystem::path &path) {
  JPGContext context(path);
  ImportInternal(image, context);
}

void Import(image::Image2DRGBA8 &image, const std::filesystem::path &path) {
  JPGContext context(path);
  ImportInternal(image, context);
}

void Import(image::Image2DR8 &image, const std::byte *data, std::size_t size) {
  JPGContext context(data, size);
  ImportInternal(image, context);
}

void Import(image::Image2DRG8 &image, const std::byte *data, std::size_t size) {
  JPGContext context(data, size);
  ImportInternal(image, context);
}

void Import(image::Image2DRGB8 &image, const std::byte *data, std::size_t size) {
  JPGContext context(data, size);
  ImportInternal(image, context);
}

void Import(image::Image2DRGBA8 &image, const std::byte *data, std::size_t size) {
  JPGContext context(data, size);
  ImportInternal(image, context);
}

image::Header ReadHeader(const std::filesystem::path &path) {
  return JPGContext(path).GetHeader();
}

image::Header ReadHeader(const std::byte *data, std::size_t size) {
  return JPGContext(data, size).GetHeader();
}

} // namespace rigel::jpg
