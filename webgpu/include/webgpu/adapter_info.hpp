#pragma once

#include <cstdint>
#include <string_view>

#include <webgpu/wgpu.h>

namespace webgpu {

class Adapter;

class AdapterInfo {
public:
  explicit AdapterInfo(const Adapter &adapter);

  AdapterInfo(const AdapterInfo &) = delete;
  AdapterInfo &operator=(const AdapterInfo &) = delete;

  AdapterInfo(AdapterInfo &&) = default;
  AdapterInfo &operator=(AdapterInfo &&) = default;

  ~AdapterInfo();

  [[nodiscard]] std::string_view vendor() const;

  [[nodiscard]] std::string_view architecture() const;

  [[nodiscard]] std::string_view device() const;

  [[nodiscard]] std::string_view description() const;

  [[nodiscard]] WGPUBackendType backendType() const;

  [[nodiscard]] WGPUAdapterType adapterType() const;

  [[nodiscard]] std::uint32_t vendorID() const;

  [[nodiscard]] std::uint32_t deviceID() const;

  [[nodiscard]] std::uint32_t subgroupMinSize() const;

  [[nodiscard]] std::uint32_t subgroupMaxSize() const;

private:
  WGPUAdapterInfo adapter_info_ = WGPU_ADAPTER_INFO_INIT;
};

} // namespace webgpu
