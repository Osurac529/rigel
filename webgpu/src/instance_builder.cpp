#include "webgpu/instance_builder.hpp"

#include "webgpu/instance.hpp"

namespace webgpu {

InstanceBuilder &InstanceBuilder::AddFeatureName(const WGPUInstanceFeatureName feature_name) {
  feature_names_.push_back(feature_name);

  return *this;
}

InstanceBuilder &InstanceBuilder::SetTimedWaitAnyMaxCount(const std::size_t count) {
  instance_limits_.timedWaitAnyMaxCount = count;

  return *this;
}

Instance InstanceBuilder::Build() {
#ifdef _DEBUG
  WGPUInstanceExtras instance_extras = {}; // NOLINT(bugprone-invalid-enum-default-initialization)
  instance_extras.chain.sType =
      static_cast<WGPUSType>( // NOLINT(clang-analyzer-optin.core.EnumCastOutOfRange)
          WGPUSType_InstanceExtras);
  instance_extras.flags =
      WGPUInstanceFlag_Debug | WGPUInstanceFlag_Validation | WGPUInstanceFlag_GPUBasedValidation;

  descriptor_.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&instance_extras);
#endif
  descriptor_.requiredFeatureCount = feature_names_.size();
  descriptor_.requiredFeatures = feature_names_.data();
  descriptor_.requiredLimits = &instance_limits_;

  return Instance{wgpuCreateInstance(&descriptor_)}; // NOLINT(modernize-return-braced-init-list)
}

} // namespace webgpu
