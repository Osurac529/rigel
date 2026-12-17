#pragma once

#include <cstdint>

#include <windows.h>

namespace rigel::input {

class Mouse {
public:
  void Poll(WPARAM wparam, LPARAM lparam, UINT message);

  [[nodiscard]] bool IsLeftButtonDown() const;

  [[nodiscard]] bool IsMiddleButtonDown() const;

  [[nodiscard]] bool IsRightButtonDown() const;

  [[nodiscard]] std::int32_t GetX() const;

  [[nodiscard]] std::int32_t GetY() const;

  [[nodiscard]] std::int32_t GetRelativeX() const;

  [[nodiscard]] std::int32_t GetRelativeY() const;

  [[nodiscard]] float GetMouseWheel() const;

private:
  void PollMouseLocation(const LPARAM lparam, bool mouse_button_down);

  std::int32_t last_x_ = 0;
  std::int32_t last_y_ = 0;
  std::int32_t relative_x_ = 0;
  std::int32_t relative_y_ = 0;
  std::int32_t x_ = 0;
  std::int32_t y_ = 0;
  float mouse_wheel_ = 0;
  bool left_button_ = false;
  bool middle_button_ = false;
  bool right_button_ = false;
};

} // namespace rigel::input
