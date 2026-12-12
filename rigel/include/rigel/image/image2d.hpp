#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <vector>

#include "rigel/image/image_exporter.hpp"
#include "rigel/image/image_importer.hpp"
#include "rigel/math/math.hpp"

namespace rigel::image {

template <typename T, const std::uint32_t NumChannels> class Image2D {
public:
  static_assert(NumChannels > 0);

  using Pixel = std::conditional_t<
      1 == NumChannels,
      T,
      std::conditional_t<
          2 == NumChannels,
          math::vec2<T>,
          std::conditional_t<
              3 == NumChannels,
              math::vec3<T>,
              std::conditional_t<4 == NumChannels, math::vec4<T>, std::array<T, NumChannels>>>>>;

  using Type = T;

  Image2D() = default;

  explicit Image2D(const std::byte *data, const std::size_t size) { Load(data, size); }

  explicit Image2D(const std::filesystem::path &path) { Load(path); }

  explicit Image2D(const std::uint32_t width, const std::uint32_t height) { Resize(width, height); }

  explicit Image2D(const std::uint32_t width, const std::uint32_t height, const Pixel &pixel) {
    Resize(width, height, pixel);
  }

  void Set(const std::uint32_t x, std::uint32_t y, const Pixel &pixel) {
    data_[y * width_ + x] = pixel;
  }

  [[nodiscard]] Pixel &Get(const std::uint32_t x, std::uint32_t y) { return data_[y * width_ + x]; }

  [[nodiscard]] const Pixel &Get(const std::uint32_t x, std::uint32_t y) const {
    return data_[y * width_ + x];
  }

  void
  Visit(const std::function<bool(std::uint32_t, std::uint32_t, const Pixel &)> &function) const {
    const Pixel *row = data_.data();

    for (std::uint32_t y = 0; y < height_; ++y) {
      for (std::uint32_t x = 0; x < width_; ++x) {
        if (function(x, y, row[x])) {
          return;
        }
      }

      row += width_;
    }
  }

  void Visit(const std::function<bool(std::uint32_t, std::uint32_t, Pixel &)> &function) {
    Pixel *row = data_.data();

    for (std::uint32_t y = 0; y < height_; ++y) {
      for (std::uint32_t x = 0; x < width_; ++x) {
        if (function(x, y, row[x])) {
          return;
        }
      }

      row += width_;
    }
  }

  void Load(const std::byte *data, const std::size_t size) {
    ImageImporter::Import(*this, data, size);
  }

  void Load(const std::filesystem::path &path) { ImageImporter::Import(*this, path); }

  void Save(const std::filesystem::path &path, const ImageExporter::Options &options = {}) const {
    ImageExporter::Export(path, *this, options);
  }

  void Resize(const std::uint32_t width, const std::uint32_t height) {
    data_.resize(width * height);
    width_ = width;
    height_ = height;
  }

  void Resize(const std::uint32_t width, const std::uint32_t height, const Pixel &pixel) {
    data_.resize(static_cast<std::size_t>(width * height), pixel);
    width_ = width;
    height_ = height;
  }

  [[nodiscard]] std::uint32_t BytesPerRow() const { return sizeof(Pixel) * width_; }

  [[nodiscard]] const std::size_t BytesSize() const { return sizeof(Pixel) * width_ * height_; }

  [[nodiscard]] const Pixel *data() const { return data_.data(); }

  [[nodiscard]] Pixel *data() { return data_.data(); }

  [[nodiscard]] std::size_t size() const { return data_.size(); }

  [[nodiscard]] std::uint32_t width() const { return width_; }

  [[nodiscard]] std::uint32_t height() const { return height_; }

  [[nodiscard]] std::uint32_t channels() const { return NumChannels; }

private:
  std::uint32_t width_ = 0;
  std::uint32_t height_ = 0;
  std::vector<Pixel> data_;
};

} // namespace rigel::image

#include "rigel/image/image2d_fwd.hpp"
