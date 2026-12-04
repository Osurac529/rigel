#include "rigel/image/convert.hpp"

namespace rigel::image {

Image2DRGBA8 ConvertRGBToRGBA(const Image2DRGB8 &source, const Image2DRGB8::Type alpha) {
  Image2DRGBA8 destination(source.width(), source.height());

  source.Visit(
      [&destination, &alpha](
          const std::uint32_t x, const std::uint32_t y, const Image2DRGB8::Pixel &pixel) -> bool {
        destination.Set(x, y, Image2DRGBA8::Pixel(pixel, alpha));

        return false;
      });

  return destination;
}

Image2DR8 ConvertRGBAToR(const Image2DRGBA8 &source) {
  // todo: add an options that says whether to slice or average
  Image2DR8 destination(source.width(), source.height());

  source.Visit(
      [&destination](
          const std::uint32_t x, const std::uint32_t y, const Image2DRGBA8::Pixel &pixel) -> bool {
        destination.Set(x, y, Image2DR8::Pixel(pixel.r()));

        return false;
      });

  return destination;
}

Image2DRG8 ConvertRGBAToRG(const Image2DRGBA8 &source) {
  // todo: add an options that says whether to slice or average
  Image2DRG8 destination(source.width(), source.height());

  source.Visit(
      [&destination](
          const std::uint32_t x, const std::uint32_t y, const Image2DRGBA8::Pixel &pixel) -> bool {
        destination.Set(x, y, Image2DRG8::Pixel(pixel.r(), pixel.g()));

        return false;
      });

  return destination;
}

Image2DRGB8 ConvertRGBAToRGB(const Image2DRGBA8 &source) {
  // todo: add an options that says whether to slice or average
  Image2DRGB8 destination(source.width(), source.height());

  source.Visit(
      [&destination](
          const std::uint32_t x, const std::uint32_t y, const Image2DRGBA8::Pixel &pixel) -> bool {
        destination.Set(x, y, Image2DRGB8::Pixel(pixel.r(), pixel.g(), pixel.b()));

        return false;
      });

  return destination;
}

} // namespace rigel::image
