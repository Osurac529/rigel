#include "rigel/input/keyboard.hpp"

#include "rigel/exception.hpp"

#include <windows.h>

namespace rigel::input {

namespace {

[[nodiscard]] Key ToKey(const WPARAM wparam, const LPARAM lparam) {
  switch (wparam) {
  case VK_SHIFT:
  case VK_CONTROL: {
    const UINT scancode = (lparam & 0x00FF0000) >> 16;
    return ToKey(MapVirtualKeyW(scancode, MAPVK_VSC_TO_VK_EX), lparam);
  }
  case VK_LCONTROL:
    return Key::K_LEFT_CTRL;
  case VK_RCONTROL:
    return Key::K_RIGHT_CTRL;
  case VK_LSHIFT:
    return Key::K_LEFT_SHIFT;
  case VK_RSHIFT:
    return Key::K_RIGHT_SHIFT;
  case VK_MENU:
    return 0 == (lparam & (1 << 24)) ? Key::K_LEFT_ALT : Key::K_RIGHT_ALT;
  case VK_TAB:
    return Key::K_TAB;
  case VK_SPACE:
    return Key::K_SPACE;
  case VK_RETURN:
    return Key::K_ENTER;
  case VK_ESCAPE:
    return Key::K_ESCAPE;
  case VK_F1:
    return Key::K_F1;
  case VK_F2:
    return Key::K_F2;
  case VK_F3:
    return Key::K_F3;
  case VK_F4:
    return Key::K_F4;
  case VK_F5:
    return Key::K_F5;
  case VK_F6:
    return Key::K_F6;
  case VK_F7:
    return Key::K_F7;
  case VK_F8:
    return Key::K_F8;
  case VK_F9:
    return Key::K_F9;
  case VK_F10:
    return Key::K_F10;
  case VK_F11:
    return Key::K_F11;
  case VK_F12:
    return Key::K_F12;
  case 'A':
    return Key::K_A;
  case 'B':
    return Key::K_B;
  case 'C':
    return Key::K_C;
  case 'D':
    return Key::K_D;
  case 'E':
    return Key::K_E;
  case 'F':
    return Key::K_F;
  case 'G':
    return Key::K_G;
  case 'H':
    return Key::K_H;
  case 'I':
    return Key::K_I;
  case 'J':
    return Key::K_J;
  case 'K':
    return Key::K_K;
  case 'L':
    return Key::K_L;
  case 'M':
    return Key::K_M;
  case 'N':
    return Key::K_N;
  case 'O':
    return Key::K_O;
  case 'P':
    return Key::K_P;
  case 'Q':
    return Key::K_Q;
  case 'R':
    return Key::K_R;
  case 'S':
    return Key::K_S;
  case 'T':
    return Key::K_T;
  case 'U':
    return Key::K_U;
  case 'V':
    return Key::K_V;
  case 'W':
    return Key::K_W;
  case 'X':
    return Key::K_X;
  case 'Y':
    return Key::K_Y;
  case 'Z':
    return Key::K_Z;
  case '1':
    return Key::K_1;
  case '2':
    return Key::K_2;
  case '3':
    return Key::K_3;
  case '4':
    return Key::K_4;
  case '5':
    return Key::K_5;
  case '6':
    return Key::K_6;
  case '7':
    return Key::K_7;
  case '8':
    return Key::K_8;
  case '9':
    return Key::K_9;
  case '0':
    return Key::K_0;
  default:
    break;
  }

  return Key::K_UNKNOWN;
}

} // namespace

Keyboard::Keyboard() : keyboard_(static_cast<std::size_t>(Key::SIZE), false) {}

void Keyboard::HandleEvent(const Event &event) {
  if (WM_KEYDOWN == event.message || WM_SYSKEYDOWN == event.message) {
    keyboard_[static_cast<std::size_t>(ToKey(event.wparam, event.lparam))] = true;
  } else if (WM_KEYUP == event.message || WM_SYSKEYUP == event.message) {
    keyboard_[static_cast<std::size_t>(ToKey(event.wparam, event.lparam))] = false;
  }
}

bool Keyboard::IsDown(const Key key) const {
  return keyboard_[static_cast<std::size_t>(key)];
}

} // namespace rigel::input
