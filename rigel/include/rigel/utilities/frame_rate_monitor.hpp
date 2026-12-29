#pragma once

#include <chrono>
#include <functional>

namespace rigel::utilities {

class FrameRateMonitor {
public:
  void Update(const std::function<void(const float)> &function);

private:
  std::chrono::steady_clock::time_point last_time_;
  std::uint32_t count_ = 0;
};

} // namespace rigel::utilities
