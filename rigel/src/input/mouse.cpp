#include "rigel/input/mouse.hpp"

#include <iostream>

#include <windowsx.h>

namespace rigel::input {

void Mouse::PollMouseLocation(const LPARAM lparam, const bool mouse_button_down) {
  if (!mouse_button_down) {
    last_x_ = x_;
    last_y_ = y_;
  }

  x_ = GET_X_LPARAM(lparam);
  y_ = GET_Y_LPARAM(lparam);

  if (mouse_button_down) {
    last_x_ = x_;
    last_y_ = y_;
  }
}

void Mouse::Poll(const WPARAM wparam, const LPARAM lparam, const UINT message) {
  last_x_ = x_;
  last_y_ = y_;

  switch (message) {
    // order matters, need to check for buttons before WM_MOUSEMOVE
  case WM_LBUTTONDOWN:
    left_button_ = true;
    PollMouseLocation(lparam, left_button_);
    std::cout << "LEFT DOWN" << std::endl;
    break;

  case WM_LBUTTONUP:
    left_button_ = false;
    PollMouseLocation(lparam, left_button_);
    std::cout << "LEFT UP" << std::endl;
    break;

  case WM_MBUTTONDOWN:
    std::cout << "MID DOWN" << std::endl;
    middle_button_ = true;
    PollMouseLocation(lparam, middle_button_);
    break;

  case WM_MBUTTONUP:
    std::cout << "MID UP" << std::endl;
    middle_button_ = false;
    PollMouseLocation(lparam, middle_button_);
    break;

  case WM_RBUTTONDOWN:
    std::cout << "RIGHT DOWN" << std::endl;
    right_button_ = true;
    PollMouseLocation(lparam, right_button_);
    break;

  case WM_RBUTTONUP:
    std::cout << "RIGHT UP" << std::endl;
    right_button_ = false;
    PollMouseLocation(lparam, right_button_);
    break;

  case WM_MOUSEMOVE: {
    std::cout << "MOUSE MOVE" << std::endl;
    last_x_ = x_;
    last_y_ = y_;

    x_ = GET_X_LPARAM(lparam);
    y_ = GET_Y_LPARAM(lparam);

    // std::cout << last_x_ << " " << last_y_ << " " << x_ << " " << y_ << std::endl;
    break;
  }

  case WM_MOUSEWHEEL: {
    // Positive = scrolled forward/away from user; Negative = scrolled backward/toward user
    const short delta = GET_WHEEL_DELTA_WPARAM(wparam);
    mouse_wheel_ += static_cast<float>(delta) / WHEEL_DELTA;

    break;
  }

  default:
    // no mouse activity
    last_x_ = x_;
    last_y_ = y_;
    std::cout << "mouse stopped" << std::endl;
    break;
  }
}

bool Mouse::IsLeftButtonDown() const {
  return left_button_;
}

bool Mouse::IsMiddleButtonDown() const {
  return middle_button_;
}

bool Mouse::IsRightButtonDown() const {
  return right_button_;
}

std::int32_t Mouse::GetX() const {
  return x_;
}

std::int32_t Mouse::GetY() const {
  return y_;
}

std::int32_t Mouse::GetRelativeX() const {
  return x_ - last_x_;
}

std::int32_t Mouse::GetRelativeY() const {
  return y_ - last_y_;
}

float Mouse::GetMouseWheel() const {
  return mouse_wheel_;
}

} // namespace rigel::input
