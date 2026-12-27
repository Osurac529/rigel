#pragma once

#include <cstdint>
#include <vector>

#include "rigel/window.hpp"
#include "rigel/math/vec2.hpp"

namespace rigel::input {

class Mouse {
public:
  explicit Mouse(const WindowHandle &window_handle);

  Mouse(const Mouse &) = default;
  Mouse(Mouse &&) = default;
  Mouse &operator=(const Mouse &) = default;
  Mouse &operator=(Mouse &&) = default;

  ~Mouse() noexcept;

  void HandleEvent(const Event &event);

  [[nodiscard]] bool IsLeftButtonDown() const;

  [[nodiscard]] bool IsMiddleButtonDown() const;

  [[nodiscard]] bool IsRightButtonDown() const;

  [[nodiscard]] float GetRelativeX() const;

  [[nodiscard]] float GetRelativeY() const;

  // positive is forward away from user, negative is backward toward the user
  [[nodiscard]] float GetMouseWheel() const;

  void sensitivity(float sensitivity);

  [[nodiscard]] float sensitivity() const;

private:
  void ParseInput(LPARAM lparam);

  void Capture(const Event &event);

  void Release();

  // valid values are [0,1]
  float sensitivity_ = 1.0f;
  float scale_ = 1.0;
  float relative_x_ = 0;
  float relative_y_ = 0;
  float mouse_wheel_ = 0;
  math::vec2i mouse_restore_position_;
  bool left_button_ = false;
  bool middle_button_ = false;
  bool right_button_ = false;
  bool inside_window_ = false;
  bool captured_ = false;
};

} // namespace rigel::input
