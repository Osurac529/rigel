#pragma once

#include "webgpu/webgpu.hpp"

#include "rigel/graphics/color_render_target.hpp"
#include "rigel/graphics/depth_stencil_render_target.hpp"

namespace rigel::graphics {

class RenderTargets {
public:
  void AddColorTarget(const ColorRenderTarget &color_target);

  void SetColorTarget(std::uint32_t index, const ColorRenderTarget &color_target);

  [[nodiscard]] ColorRenderTarget &GetColorTarget(std::uint32_t index);

  void SetDepthStencilTarget(const DepthStencilRenderTarget &depth_stencil_target);

  [[nodiscard]] DepthStencilRenderTarget &GetDepthStencilTarget();

  void Resize(const webgpu::Device &device, std::uint32_t width, std::uint32_t height);

  [[nodiscard]] const std::vector<ColorRenderTarget> &color_targets() const;

  [[nodiscard]] std::vector<ColorRenderTarget> &color_targets();

private:
  std::vector<ColorRenderTarget> color_targets_;
  DepthStencilRenderTarget depth_stencil_target_;
};

} // namespace rigel::graphics
