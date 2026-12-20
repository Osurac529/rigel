#pragma once

#include <vector>

#include <webgpu/wgpu.h>

#include "webgpu/object.hpp"

namespace webgpu {

class Queue;

class Device : public Object<WGPUDevice, wgpuDeviceAddRef, wgpuDeviceRelease> {
public:
  using Object::Object;

  [[nodiscard]] WGPULimits GetLimits() const;

  [[nodiscard]] std::vector<WGPUFeatureName> GetFeatures() const;

  [[nodiscard]] Queue GetQueue() const;
};

} // namespace webgpu
