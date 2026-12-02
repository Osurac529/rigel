#pragma once

#include "webgpu/webgpu.hpp"

namespace rigel::graphics {

class Texture2D {
public:
  explicit Texture2D(const webgpu::Texture &texture);

  [[nodiscard]] webgpu::TextureView View() const;

  [[nodiscard]] const webgpu::Texture &texture() const;

private:
  mutable webgpu::Texture texture_;
};

} // namespace rigel::graphics
