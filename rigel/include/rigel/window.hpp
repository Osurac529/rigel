#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "rigel/math/vec2.hpp"

#ifdef _WIN32
#include <windows.h>
using WindowHandle = HWND;
#elif defined(__linux__)
#include <xcb/xcb.h>
using WindowHandle = xcb_window_t;
#else
#error "Unknown platform."
#endif

namespace rigel {

enum class EventOrder : std::uint8_t { BEGIN, SEQUENTIAL };

struct Event {
  EventOrder order = EventOrder::BEGIN;
  WindowHandle window_handle{};
  math::vec2i screen_point;

#ifdef _WIN32
  WPARAM wparam = 0;
  LPARAM lparam = 0;
  UINT message = 0;
#endif
};

class Window {
public:
  Window(const std::string &title, std::uint32_t width, std::uint32_t height);

  Window(const Window &) = delete;
  Window(Window &&) = delete;
  Window &operator=(const Window &) = delete;
  Window &operator=(Window &&) = delete;

  ~Window();

  [[nodiscard]] WindowHandle GetHandle() const;

  [[nodiscard]] static HINSTANCE GetApplicationInstance();

  [[nodiscard]] std::uint32_t GetWidth() const;

  [[nodiscard]] std::uint32_t GetHeight() const;

  void SetOnDestroy(std::function<void()> on_destroy);

  void SetOnResize(std::function<void(std::uint32_t, std::uint32_t)> on_resize);

  void SetOnEvent(std::function<void(const Event &)> on_event);

private:
  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

  std::uint32_t width_;
  std::uint32_t height_;
  WindowHandle window_;
  std::function<void()> on_destroy_;
  std::function<void(std::uint32_t, std::uint32_t)> on_resize_;
  std::function<void(const Event &)> on_event_;
};

} // namespace rigel
