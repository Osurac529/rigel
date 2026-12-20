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
      std::cout << "Could not register for mouse input.\n";
    }
  } catch (...) {
    // std::cout << "unknown exception\n";
    std::abort();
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

  if (0 != (button_flags & RI_MOUSE_LEFT_BUTTON_DOWN)) {
    left_button_ = true;
    HideCursor();
  } else if (0 != (button_flags & RI_MOUSE_LEFT_BUTTON_UP)) {
    left_button_ = false;
    ShowCursor();
  }

  if (0 != (button_flags & RI_MOUSE_MIDDLE_BUTTON_DOWN)) {
    middle_button_ = true;
  } else if (0 != (button_flags & RI_MOUSE_MIDDLE_BUTTON_UP)) {
    middle_button_ = false;
  }

  if (0 != (button_flags & RI_MOUSE_RIGHT_BUTTON_DOWN)) {
    right_button_ = true;
  } else if (0 != (button_flags & RI_MOUSE_RIGHT_BUTTON_UP)) {
    right_button_ = false;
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

  if (WM_MOUSEMOVE == event.message) {
    inside_window_ = true;
  } else if (WM_MOUSELEAVE == event.message) {
    inside_window_ = false;
  } else if (WM_INPUT == event.message) {
    ParseInput(event.lparam);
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
