#include "webgpu/device.hpp"

#include "webgpu/exception.hpp"
#include "webgpu/queue.hpp"

namespace webgpu {

WGPULimits Device::GetLimits() const {
  WGPULimits limits = WGPU_LIMITS_INIT;

  if (WGPUStatus_Success != wgpuDeviceGetLimits(handle(), &limits)) {
    throw Exception("Device limits retrieval failed.");
  }

  return limits;
}

std::vector<WGPUFeatureName> Device::GetFeatures() const {
  WGPUSupportedFeatures wgpu_features = WGPU_SUPPORTED_FEATURES_INIT;
  wgpuDeviceGetFeatures(handle(), &wgpu_features);

  std::vector<WGPUFeatureName> features;
  features.reserve(wgpu_features.featureCount);

  for (std::size_t i = 0; i < wgpu_features.featureCount; ++i) {
    features.push_back(wgpu_features.features[i]);
  }

  wgpuSupportedFeaturesFreeMembers(wgpu_features);

  return features;
}

Queue Device::GetQueue() const {
  return Queue{wgpuDeviceGetQueue(handle())}; // NOLINT(modernize-return-braced-init-list)
}

} // namespace webgpu
