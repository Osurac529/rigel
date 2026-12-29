#include "rigel/utilities/frame_rate_monitor.hpp"

namespace rigel::utilities {

void FrameRateMonitor::Update(const std::function<void(const float)> &function) {
  const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
  const std::chrono::duration<float> duration = now - last_time_;
  const float elapsed_seconds = duration.count();

  if (elapsed_seconds >= 1) {
    function(static_cast<float>(count_) / elapsed_seconds);

    last_time_ = now;
    count_ = 0;
  }

  ++count_;
}

} // namespace rigel::utilities
