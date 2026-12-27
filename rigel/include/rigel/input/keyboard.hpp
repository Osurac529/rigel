#pragma once

#include <cstdint>
#include <vector>

#include "rigel/window.hpp"

namespace rigel::input {

enum class Key : std::uint8_t {
  K_UNKNOWN,
  K_A,
  K_B,
  K_C,
  K_D,
  K_E,
  K_F,
  K_G,
  K_H,
  K_I,
  K_J,
  K_K,
  K_L,
  K_M,
  K_N,
  K_O,
  K_P,
  K_Q,
  K_R,
  K_S,
  K_T,
  K_U,
  K_V,
  K_W,
  K_X,
  K_Y,
  K_Z,
  K_1,
  K_2,
  K_3,
  K_4,
  K_5,
  K_6,
  K_7,
  K_8,
  K_9,
  K_0,
  K_F1,
  K_F2,
  K_F3,
  K_F4,
  K_F5,
  K_F6,
  K_F7,
  K_F8,
  K_F9,
  K_F10,
  K_F11,
  K_F12,
  K_LEFT_SHIFT,
  K_LEFT_CTRL,
  K_LEFT_ALT,
  K_RIGHT_SHIFT,
  K_RIGHT_CTRL,
  K_RIGHT_ALT,
  K_SPACE,
  K_TAB,
  K_ENTER,
  K_UP_ARROW,
  K_DOWN_ARROW,
  K_LEFT_ARROW,
  K_RIGHT_ARROW,
  K_ESCAPE,
  SIZE
};

class Keyboard {
public:
  Keyboard();

  void HandleEvent(const Event &event);

  [[nodiscard]] bool IsDown(Key key) const;

private:
  std::vector<bool> keyboard_;
};

} // namespace rigel::input
