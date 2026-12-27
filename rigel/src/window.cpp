#include "rigel/window.hpp"

#include <stdexcept>
#include <vector>

#include "rigel/utilities/numeric_cast.hpp"
#include "rigel/utilities/string.hpp"

namespace rigel {

Window::Window(const std::string &title, const std::uint32_t width, const std::uint32_t height)
    : width_(width), height_(height) {
#ifdef _WIN32
  WNDCLASSEX windowClass;
  memset(&windowClass, 0, sizeof(windowClass));
  windowClass.cbSize = sizeof(windowClass);
  windowClass.style = CS_OWNDC | CS_VREDRAW | CS_HREDRAW;
  windowClass.lpfnWndProc = WindowProc;
  windowClass.hInstance = GetModuleHandleW(nullptr);
  windowClass.lpszClassName = L"WindowClass";

  if (0 == ::RegisterClassExW(&windowClass)) {
    throw std::runtime_error("Failed to register window class");
  }

  RECT rect = {
      .left = 0,
      .top = 0,
      .right = utilities::NumericCast<LONG>(width),
      .bottom = utilities::NumericCast<LONG>(height)};

  auto const style(WS_OVERLAPPEDWINDOW);

  if (0 == ::AdjustWindowRect(&rect, style, 0)) {
    throw std::runtime_error("AdjustWindowRect failed");
  }

  const std::wstring title_wide = utilities::Widen(title);
  window_ = ::CreateWindowExW(
      0, windowClass.lpszClassName, title_wide.c_str(), style | WS_VISIBLE, CW_USEDEFAULT,
      CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr,
      windowClass.hInstance, nullptr);

  if (nullptr == window_) {
    throw std::runtime_error("CreateWindowExW failed");
  }

  ::SetWindowLongPtrW(window_, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

  ShowWindow(window_, SW_SHOW);
#elif defined(__linux__)

  connection = xcb_connect(nullptr, nullptr);

  if (xcb_connection_has_error(connection)) {
    throw std::runtime_error("Cannot open display");
  }

  // get the first screen
  auto s = xcb_setup_roots_iterator(xcb_get_setup(connection)).data;

  // create window
  window = xcb_generate_id(connection);
  auto mask = XCB_CW_BACK_PIXEL | XCB_CW_EVENT_MASK;
  std::uint32_t values[2];
  values[0] = s->white_pixel;
  values[1] = XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_KEY_PRESS;
  xcb_create_window(
      connection, s->root_depth, window, s->root, 10, 10, width, height, 1,
      XCB_WINDOW_CLASS_INPUT_OUTPUT, s->root_visual, mask, values);

  xcb_change_property(
      connection, XCB_PROP_MODE_REPLACE, window, XCB_ATOM_WM_NAME, XCB_ATOM_STRING, 8, title.size(),
      title.c_str());

  // map (show) the window
  xcb_map_window(connection, window);

  xcb_flush(connection);
#endif
}

Window::~Window() {
#ifdef _WIN32
  DestroyWindow(window_);
#elif defined(__linux__)
  xcb_destroy_window(connection, window);
#endif
}

WindowHandle Window::GetHandle() const {
  return window_;
}

void Window::SetOnDestroy(std::function<void()> on_destroy) {
  on_destroy_ = std::move(on_destroy);
}

void Window::SetOnResize(std::function<void(std::uint32_t, std::uint32_t)> on_resize) {
  on_resize_ = std::move(on_resize);
}

void Window::SetOnEvent(std::function<void(const Event &)> on_event) {
  on_event_ = std::move(on_event);
}

std::uint32_t Window::GetWidth() const {
  return width_;
}

std::uint32_t Window::GetHeight() const {
  return height_;
}

#ifdef _WIN32
HINSTANCE Window::GetApplicationInstance() {
  return GetModuleHandleW(nullptr);
}
#elif defined(__linux__)
xcb_connection_t *Window::GetConnection() const {
  return connection;
}
#endif

#ifdef _WIN32
LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  auto *window = reinterpret_cast<Window *>( // NOLINT(performance-no-int-to-ptr)
      ::GetWindowLongPtrW(hwnd, GWLP_USERDATA));

  switch (uMsg) {
  case WM_DESTROY: {
    if (nullptr != window && window->on_destroy_) {
      window->on_destroy_();
    }

    ::PostQuitMessage(0);

    break;
  }

  case WM_SIZE: {
    RECT rect;

    if (nullptr != window && window->on_resize_ && 0 != ::GetClientRect(hwnd, &rect)) {
      window->width_ = rect.right - rect.left;
      window->height_ = rect.bottom - rect.top;
      window->on_resize_(window->width_, window->height_);
    }

    break;
  }

  default: {
    if (nullptr != window && window->on_event_) {
      Event event{};
      event.lparam = lParam;
      event.wparam = wParam;
      event.message = uMsg;
      event.window_handle = hwnd;
      event.order = EventOrder::SEQUENTIAL;

      POINT point;

      if (TRUE == GetCursorPos(&point)) {
        event.screen_point.Set(point.x, point.y);
      }

      window->on_event_(event);
    }

    break;
  }
  }

  // a pass-through for now. We will return to this callback
  return ::DefWindowProcW(hwnd, uMsg, wParam, lParam);
}
#endif

} // namespace rigel
