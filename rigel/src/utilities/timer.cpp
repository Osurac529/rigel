#include "rigel/utilities/timer.hpp"

namespace rigel::utilities {

Timer::Timer() {
  Begin();
}

float Timer::ElapsedSeconds() const {
  const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
  const std::chrono::duration<float> duration = now - last_time_;

  return duration.count();
}

void Timer::Begin() {
  last_time_ = std::chrono::steady_clock::now();
}

} // namespace rigel::utilities
