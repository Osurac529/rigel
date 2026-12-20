#pragma once

#include <vector>

#include <webgpu/wgpu.h>

#include "webgpu/object.hpp"

namespace webgpu {

class AdapterInfo;

class Adapter : public Object<WGPUAdapter, wgpuAdapterAddRef, wgpuAdapterRelease> {
public:
  using Object::Object;

  [[nodiscard]] AdapterInfo GetInfo() const;

  [[nodiscard]] WGPULimits GetLimits() const;

  [[nodiscard]] std::vector<WGPUFeatureName> GetFeatures() const;
};

} // namespace webgpu
