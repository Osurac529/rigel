#pragma once

#include <vector>
#include <string>

#include <webgpu/wgpu.h>

namespace webgpu {

class BindGroupLayout;
class Device;

class BindGroupLayoutBuilder {
public:
  BindGroupLayoutBuilder &AddLayoutEntry(const WGPUBindGroupLayoutEntry &entry);

  [[nodiscard]] BindGroupLayout Build(const Device &device, const std::string &label = {});

private:
  std::vector<WGPUBindGroupLayoutEntry> entries_;
  WGPUBindGroupLayoutDescriptor descriptor_ = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
};

} // namespace webgpu
