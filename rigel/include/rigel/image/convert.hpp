#include "rigel/image/image2d.hpp"

namespace rigel::image {

//struct Convert2DR8T final {
//} inline const Convert2DR8;
//
//struct Convert2DRG8T final {
//} inline const Convert2DRG8;
//
//struct Convert2DRGB8T final {
//} inline const Convert2DRGB8;

[[nodiscard]] Image2DRGBA8
ConvertRGBToRGBA(const Image2DRGB8 &image, Image2DRGB8::Type alpha = 255);

[[nodiscard]] Image2DR8 ConvertRGBAToR(const Image2DRGBA8 &source);

[[nodiscard]] Image2DRG8 ConvertRGBAToRG(const Image2DRGBA8 &source);

[[nodiscard]] Image2DRGB8 ConvertRGBAToRGB(const Image2DRGBA8 &source);

} // namespace rigel::image
