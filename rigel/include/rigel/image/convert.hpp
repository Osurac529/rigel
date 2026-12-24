#include "rigel/image/image2d.hpp"

namespace rigel::image {

[[nodiscard]] Image2DRGBA8
ConvertRGBToRGBA(const Image2DRGB8 &source, Image2DRGB8::Type alpha = 255);

[[nodiscard]] Image2DR8 ConvertRGBAToR(const Image2DRGBA8 &source);

[[nodiscard]] Image2DRG8 ConvertRGBAToRG(const Image2DRGBA8 &source);

[[nodiscard]] Image2DRGB8 ConvertRGBAToRGB(const Image2DRGBA8 &source);

} // namespace rigel::image
