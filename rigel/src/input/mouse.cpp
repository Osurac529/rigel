#include "rigel/input/mouse.hpp"

#include "rigel/exception.hpp"

#include <cmath>
#include <iostream>

#include <hidusage.h>
#include <windowsx.h>

namespace rigel::input {

namespace {

void ShowCursor() {
  while (::ShowCursor(TRUE) < 0) {
  }
}

void HideCursor() {
  while (::ShowCursor(FALSE) >= 0) {
  }
}

} // namespace

Mouse::Mouse(const WindowHandle &window_handle) {
  RAWINPUTDEVICE raw_input_device{};

  raw_input_device.usUsagePage = HID_USAGE_PAGE_GENERIC;
  raw_input_device.usUsage = HID_USAGE_GENERIC_MOUSE;
  raw_input_device.hwndTarget = window_handle;

  if (0 == RegisterRawInputDevices(&raw_input_device, 1, sizeof(raw_input_device))) {
    throw Exception("Could not register for mouse input.");
  }
}

Mouse::~Mouse() noexcept {
  try {
    RAWINPUTDEVICE raw_input_device{};

    raw_input_device.usUsagePage = HID_USAGE_PAGE_GENERIC;
    raw_input_device.usUsage = HID_USAGE_GENERIC_MOUSE;
    raw_input_device.dwFlags = RIDEV_REMOVE;

    if (0 == RegisterRawInputDevices(&raw_input_device, 1, sizeof(raw_input_device))) {
      // do not throw exception in a destructor
      std::puts("Could not register for mouse input.\n");
    }
  } catch (...) {
    std::puts("unknown exception\n");
    std::abort();
  }
}

void Mouse::ParseInput(const LPARAM lparam) {
  constexpr UINT ERROR_CODE = static_cast<UINT>(-1);
  RAWINPUT raw_input;
  UINT size = sizeof(raw_input);

  if (ERROR_CODE == GetRawInputData(
                        reinterpret_cast<HRAWINPUT>(lparam), // NOLINT(performance-no-int-to-ptr)
                        RID_INPUT, &raw_input, &size, sizeof(RAWINPUTHEADER))) {
    throw Exception("GetRawInputData error.");
  }

  if (RIM_TYPEMOUSE != raw_input.header.dwType) {
    return;
  }

  const RAWMOUSE &raw_mouse =
      raw_input.data.mouse; // NOLINT(cppcoreguidelines-pro-type-union-access)
  const USHORT button_flags =
      raw_mouse.usButtonFlags; // NOLINT(cppcoreguidelines-pro-type-union-access)

  // MOUSE_MOVE_RELATIVE is useless because it is zero.
  if (0 == (raw_mouse.usFlags & MOUSE_MOVE_ABSOLUTE)) {
    relative_x_ += static_cast<float>(raw_mouse.lLastX) * scale_;
    relative_y_ += static_cast<float>(raw_mouse.lLastY) * scale_;
  }

  if (0 != (button_flags & RI_MOUSE_WHEEL)) {
    const auto wheel_delta = static_cast<std::int16_t>(
        raw_mouse.usButtonData); // NOLINT(cppcoreguidelines-pro-type-union-access)

    mouse_wheel_ += static_cast<float>(wheel_delta) / WHEEL_DELTA;
  }
}

void Mouse::HandleEvent(const Event &event) {
  if (EventOrder::BEGIN == event.order) {
    relative_x_ = 0;
    relative_y_ = 0;
    mouse_wheel_ = 0;
  }

  switch (event.message) {
  case WM_MOUSEMOVE: {
    if (inside_window_) {
      break;
    }

    inside_window_ = true;

    TRACKMOUSEEVENT trace_mouse_event{};
    trace_mouse_event.cbSize = sizeof(TRACKMOUSEEVENT);
    trace_mouse_event.dwFlags =
        TME_LEAVE; // Fires WM_MOUSELEAVE when cursor exits client area (including onto title bar)
    trace_mouse_event.hwndTrack = event.window_handle;
    TrackMouseEvent(&trace_mouse_event);

    break;
  }

  case WM_MOUSELEAVE: {
    inside_window_ = false;

    break;
  }

  case WM_LBUTTONDOWN: {
    left_button_ = true;
    break;
  }

  case WM_MBUTTONDOWN: {
    middle_button_ = true;
    break;
  }

  case WM_RBUTTONDOWN: {
    right_button_ = true;
    break;
  }

  case WM_LBUTTONUP: {
    left_button_ = false;
    break;
  }

  case WM_MBUTTONUP: {
    middle_button_ = false;
    break;
  }

  case WM_RBUTTONUP: {
    right_button_ = false;
    break;
  }

  case WM_CAPTURECHANGED: {
    // Windows can forcibly take mouse capture away, for example alt-tab.
    if (reinterpret_cast<HWND>(event.lparam) != // NOLINT(performance-no-int-to-ptr)
        event.window_handle) {
      ShowCursor();
      captured_ = left_button_ = middle_button_ = right_button_ = false;
    }

    break;
  }

  case WM_INPUT: {
    ParseInput(event.lparam);
    break;
  }

  default:
    // do nothing
    break;
  }

  if (left_button_ || middle_button_ || right_button_) {
    Capture(event);
  } else if (!left_button_ && !middle_button_ && !right_button_) {
    Release();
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

void Mouse::Capture(const Event &event) {
  if (captured_) {
    return;
  }

  HideCursor();
  SetCapture(event.window_handle);

  mouse_restore_position_ = event.screen_point;
  captured_ = true;
}

void Mouse::Release() {
  if (!captured_) {
    return;
  }

  ReleaseCapture();
  ShowCursor();
  SetCursorPos(mouse_restore_position_.x(), mouse_restore_position_.y());

  captured_ = false;
}

} // namespace rigel::input
