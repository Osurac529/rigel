#include "rigel/input/mouse.hpp"

#include "rigel/exception.hpp"

#include <cmath>
#include <iostream>

#include <hidusage.h>
#include <windowsx.h>

namespace rigel::input {

namespace {

void ShowCursor() {
  while (::ShowCursor(TRUE) < 0)
    ;
}

void HideCursor() {
  while (::ShowCursor(FALSE) >= 0)
    ;
}

} // namespace

Mouse::Mouse(const WindowHandle &window_handle) {
  RAWINPUTDEVICE raw_input_device{};

  raw_input_device.usUsagePage = HID_USAGE_PAGE_GENERIC;
  raw_input_device.usUsage = HID_USAGE_GENERIC_MOUSE;
  raw_input_device.hwndTarget = window_handle;

  if (!RegisterRawInputDevices(&raw_input_device, 1, sizeof(raw_input_device))) {
    throw Exception("Could not register for mouse input.");
  }
}

Mouse::~Mouse() {
  RAWINPUTDEVICE raw_input_device{};

  raw_input_device.usUsagePage = HID_USAGE_PAGE_GENERIC;
  raw_input_device.usUsage = HID_USAGE_GENERIC_MOUSE;
  raw_input_device.dwFlags = RIDEV_REMOVE;

  if (!RegisterRawInputDevices(&raw_input_device, 1, sizeof(raw_input_device))) {
    // do not throw exception in a destructor
    std::cout << "Could not register for mouse input." << std::endl;
  }
}

void Mouse::ParseInput(const LPARAM lparam) {
  if (!inside_window_) {
    return;
  }

  constexpr UINT ERROR_CODE = static_cast<UINT>(-1);
  RAWINPUT raw_input;
  UINT size = sizeof(raw_input);

  if (ERROR_CODE == GetRawInputData(
                        reinterpret_cast<HRAWINPUT>(lparam), RID_INPUT, &raw_input, &size,
                        sizeof(RAWINPUTHEADER))) {
    throw Exception("GetRawInputData error.");
  }

  if (RIM_TYPEMOUSE != raw_input.header.dwType) {
    return;
  }

  const RAWMOUSE &raw_mouse = raw_input.data.mouse;

  // MOUSE_MOVE_RELATIVE is useless because it is zero.
  if (0 == (raw_mouse.usFlags & MOUSE_MOVE_ABSOLUTE)) {
    relative_x_ += raw_mouse.lLastX * scale_;
    relative_y_ += raw_mouse.lLastY * scale_;
  }

  if (raw_mouse.usButtonFlags & RI_MOUSE_LEFT_BUTTON_DOWN) {
    left_button_ = true;
    HideCursor();
  } else if (raw_mouse.usButtonFlags & RI_MOUSE_LEFT_BUTTON_UP) {
    left_button_ = false;
    ShowCursor();
  }

  if (raw_mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN) {
    middle_button_ = true;
  } else if (raw_mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_UP) {
    middle_button_ = false;
  }

  if (raw_mouse.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN) {
    right_button_ = true;
  } else if (raw_mouse.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_UP) {
    right_button_ = false;
  }

  if ((raw_mouse.usButtonFlags & RI_MOUSE_HWHEEL) || (raw_mouse.usButtonFlags & RI_MOUSE_WHEEL)) {
    mouse_wheel_ += raw_mouse.usButtonData / static_cast<float>(WHEEL_DELTA);
  }
}

void Mouse::HandleEvent(const Event &event) {
  if (EventOrder::BEGIN == event.order) {
    relative_x_ = 0;
    relative_y_ = 0;
    mouse_wheel_ = 0;
  }

  switch (event.message) {
  case WM_MOUSEMOVE:
    inside_window_ = true;
    break;

  case WM_MOUSELEAVE:
    inside_window_ = false;
    break;

  case WM_INPUT: {
    ParseInput(event.lparam);
    break;
  }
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

float Mouse::GetRelativeX() const {
  return relative_x_;
}

float Mouse::GetRelativeY() const {
  return relative_y_;
}

float Mouse::GetMouseWheel() const {
  return mouse_wheel_;
}

void Mouse::sensitivity(const float sensitivity) {
  sensitivity_ = sensitivity;
  scale_ = sensitivity_ * sensitivity_ * sensitivity_;
}

float Mouse::sensitivity() const {
  return sensitivity_;
}

} // namespace rigel::input
