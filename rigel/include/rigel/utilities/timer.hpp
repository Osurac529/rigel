#pragma once

#include <chrono>

namespace rigel::utilities {

class Timer {
public:
  Timer();

  [[nodiscard]] float ElapsedSeconds() const;

  void Begin();

private:
  std::chrono::steady_clock::time_point last_time_;
};

} // namespace rigel::utilities
