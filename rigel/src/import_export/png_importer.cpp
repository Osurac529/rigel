#include "png_importer.hpp"

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <iostream>

#include <spng/spng.h>

#include "rigel/exception.hpp"
#include "rigel/image/convert.hpp"
#include "rigel/utilities/file.hpp"

namespace rigel::png {

namespace {

[[nodiscard]] const char *ToString(const spng_color_type color_type) {
  switch (color_type) {
  case SPNG_COLOR_TYPE_GRAYSCALE:
    return "grayscale";
  case SPNG_COLOR_TYPE_TRUECOLOR:
    return "truecolor";
  case SPNG_COLOR_TYPE_INDEXED:
    return "indexed color";
  case SPNG_COLOR_TYPE_GRAYSCALE_ALPHA:
    return "grayscale with alpha";
  case SPNG_COLOR_TYPE_TRUECOLOR_ALPHA:
    return "truecolor with alpha";
  default:
    return "(invalid)";
  }
}

[[nodiscard]] std::uint32_t GetNumChannels(const spng_color_type color_type) {
  switch (color_type) {
  case SPNG_COLOR_TYPE_GRAYSCALE:
    return 1;
  case SPNG_COLOR_TYPE_TRUECOLOR:
    return 3;
  case SPNG_COLOR_TYPE_GRAYSCALE_ALPHA:
    return 2;
  case SPNG_COLOR_TYPE_TRUECOLOR_ALPHA:
    return 4;
  case SPNG_COLOR_TYPE_INDEXED:
  default:
    throw Exception("Unsupported color type.");
  }
}

class PNGContext {
public:
  explicit PNGContext(const std::byte *data, const std::size_t size) : PNGContext(spng_ctx_new(0)) {
    if (const int status = spng_set_png_buffer(context_, data, size); 0 != status) {
      spng_ctx_free(context_);
      throw Exception(spng_strerror(status));
    }
  }

  explicit PNGContext(const std::filesystem::path &path) : PNGContext(spng_ctx_new(0)) {
    try {
      std::FILE *file = nullptr;

      if (const errno_t error = fopen_s(&file, path.generic_string().c_str(), "rb"); 0 != error) {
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

      if (const int status = spng_set_png_file(context_, stream_.get()); 0 != status) {
        throw Exception(spng_strerror(status));
      }
    } catch (const Exception &) {
      Destroy();
      throw;
    }
  }

  PNGContext(const PNGContext &) = delete;
  PNGContext(PNGContext &&) = delete;
  PNGContext &operator=(const PNGContext &) = delete;
  PNGContext &operator=(PNGContext &&) = delete;

  ~PNGContext() { Destroy(); }

  void SetChunkLimits(const std::size_t limit) {
    if (const int status = spng_set_chunk_limits(context_, limit, limit); 0 != status) {
      throw Exception(spng_strerror(status));
    }
  }

  [[nodiscard]] std::optional<spng_chrm> GetCHRM() const {
    spng_chrm chrm{};

    if (0 == spng_get_chrm(context_, &chrm)) {
      return std::make_optional<spng_chrm>(chrm);
    }

    return std::nullopt;
  }

  [[nodiscard]] std::optional<spng_iccp> GetICCP() const {
    spng_iccp iccp{};

    if (0 == spng_get_iccp(context_, &iccp)) {
      return std::make_optional<spng_iccp>(iccp);
    }

    return std::nullopt;
  }

  [[nodiscard]] spng_ihdr GetIHDR() const {
    spng_ihdr ihdr{};

    if (const int status = spng_get_ihdr(context_, &ihdr); 0 != status) {
      throw Exception("PNG header missing: " + std::string{spng_strerror(status)});
    }

    return ihdr;
  }

  [[nodiscard]] std::size_t GetImageSize(const int format) {
    std::size_t image_size_bytes = 0;

    if (const int status = spng_decoded_image_size(context_, format, &image_size_bytes);
        0 != status) {
      throw Exception(spng_strerror(status));
    }

    return image_size_bytes;
  }

  void DecodeImage(void *data, const std::size_t image_size_bytes, const int format) {
    if (const int status = spng_decode_image(context_, data, image_size_bytes, format, 0);
        0 != status) {
      throw Exception(spng_strerror(status));
    }
  }

private:
  explicit PNGContext(spng_ctx *context) : context_(context) {
    if (nullptr == context_) {
      throw Exception("Failed to initialize png decoder.");
    }

    SetChunkLimits(1024ULL * 1024ULL * 64ULL);
  }

  void Destroy() { spng_ctx_free(context_); }

  spng_ctx *context_ = nullptr;
  utilities::File stream_;
};

template <typename T> void ImportInternal(T &image, const int format, PNGContext &context) {
  if (std::optional<spng_chrm> chrm = context.GetCHRM(); chrm) {
    std::cout << "has chrm: " << chrm->red_x << " " << chrm->red_y << '\n';
  }

  if (std::optional<spng_iccp> iccp = context.GetICCP(); iccp) {
    std::cout << "has iccp: " << iccp->profile_name << '\n';
  }

  const spng_ihdr header = context.GetIHDR();

  std::cout << "width: " << header.width << " height: " << header.height
            << " bit depth: " << static_cast<std::uint32_t>(header.bit_depth)
            << " color: " << static_cast<std::uint32_t>(header.color_type) << " "
            << ToString(static_cast<spng_color_type>(header.color_type)) << '\n';

  const std::size_t image_size_bytes = context.GetImageSize(format);

  image.Resize(header.width, header.height);

  if (image_size_bytes != image.BytesSize()) {
    throw Exception("size mismatch");
  }

  context.DecodeImage(image.data(), image_size_bytes, format);
}

} // namespace

void Import(image::Image2DR8 &image, const std::filesystem::path &path) {
  PNGContext context(path);
  ImportInternal(image, SPNG_FMT_G8, context);
}

void Import(image::Image2DRG8 &image, const std::filesystem::path &path) {
  image::Image2DRGBA8 rgba_image;
  Import(rgba_image, path);
  image = ConvertRGBAToRG(rgba_image);
}

void Import(image::Image2DRGB8 &image, const std::filesystem::path &path) {
  PNGContext context(path);
  ImportInternal(image, SPNG_FMT_RGB8, context);
}

void Import(image::Image2DRGBA8 &image, const std::filesystem::path &path) {
  PNGContext context(path);
  ImportInternal(image, SPNG_FMT_RGBA8, context);
}

void Import(image::Image2DR8 &image, const std::byte *data, std::size_t size) {
  PNGContext context(data, size);
  ImportInternal(image, SPNG_FMT_G8, context);
}
void Import(image::Image2DRG8 &image, const std::byte *data, std::size_t size) {
  image::Image2DRGBA8 rgba_image;
  Import(rgba_image, data, size);
  image = ConvertRGBAToRG(rgba_image);
}

void Import(image::Image2DRGB8 &image, const std::byte *data, std::size_t size) {
  PNGContext context(data, size);
  ImportInternal(image, SPNG_FMT_RGB8, context);
}

void Import(image::Image2DRGBA8 &image, const std::byte *data, std::size_t size) {
  PNGContext context(data, size);
  ImportInternal(image, SPNG_FMT_RGBA8, context);
}

image::Header ReadHeader(const std::filesystem::path &path) {
  const spng_ihdr header = PNGContext(path).GetIHDR();

  return {
      .width = header.width,
      .height = header.height,
      .bit_depth = header.bit_depth,
      .channels = GetNumChannels(static_cast<spng_color_type>(header.color_type))};
}

image::Header ReadHeader(const std::byte *data, const std::size_t size) {
  const spng_ihdr header = PNGContext(data, size).GetIHDR();

  return {
      .width = header.width,
      .height = header.height,
      .bit_depth = header.bit_depth,
      .channels = GetNumChannels(static_cast<spng_color_type>(header.color_type))};
}

} // namespace rigel::png
