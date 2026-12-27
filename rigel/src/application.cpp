#include "rigel/application.hpp"

#include <iostream>
#include <sstream>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#endif

#include <miniz/miniz.h>
#include <nlohmann/json.hpp>
#include <spng/spng.h>

namespace rigel {

namespace {

webgpu::Adapter ChooseAdapter(const std::vector<webgpu::Adapter> &adapters) {
  std::vector<webgpu::Adapter> adapters_by_type;

  // look for discrete
  for (const auto &adapter : adapters) {
    if (WGPUAdapterType_DiscreteGPU == adapter.GetInfo().adapterType()) {
      adapters_by_type.push_back(adapter);
    }
  }

  if (adapters_by_type.empty()) {
    // look for integrated
    for (const auto &adapter : adapters) {
      if (WGPUAdapterType_IntegratedGPU == adapter.GetInfo().adapterType()) {
        adapters_by_type.push_back(adapter);
      }
    }
  }

  if (adapters_by_type.empty()) {
    // look for CPU
    for (const auto &adapter : adapters) {
      if (WGPUAdapterType_CPU == adapter.GetInfo().adapterType()) {
        adapters_by_type.push_back(adapter);
      }
    }
  }

  // look for vulkan
  std::vector<webgpu::Adapter> adapters_by_type_backend;

  for (const auto &adapter : adapters_by_type) {
    if (WGPUBackendType_Vulkan == adapter.GetInfo().backendType()) {
      adapters_by_type_backend.push_back(adapter);
    }
  }

  if (adapters_by_type_backend.empty()) {
    // look for platform specific backends
    for (const auto &adapter : adapters_by_type) {
#ifdef _WIN32
      if (WGPUBackendType_D3D12 == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#elif defined(__linux__) && !defined(__ANDROID__)
      if (WGPUBackendType_OpenGL == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#elif defined(__APPLE__)
      if (WGPUBackendType_Metal == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#elif defined(__linux__) && defined(__ANDROID__)
      if (WGPUBackendType_OpenGLES == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#endif
    }
  }

  if (adapters_by_type_backend.empty()) {
    // look for lesser platform specific backends
    for (const auto &adapter : adapters_by_type) {
#ifdef _WIN32
      if (WGPUBackendType_D3D11 == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#elif defined(__linux__) && !defined(__ANDROID__)
      if (WGPUBackendType_OpenGLES == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#elif defined(__APPLE__)
      if (WGPUBackendType_OpenGL == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#endif
    }
  }

  if (adapters_by_type_backend.empty()) {
    // look for lesser platform specific backends
    for (const auto &adapter : adapters_by_type) {
#ifdef _WIN32
      if (WGPUBackendType_OpenGL == adapter.GetInfo().backendType()) {
        adapters_by_type_backend.push_back(adapter);
      }
#endif
    }
  }

  if (adapters_by_type_backend.empty()) {
    throw std::runtime_error("Could not find an adapter.");
  }

  return adapters_by_type_backend.front();
}

void DeviceLost(
    WGPUDevice const *device,
    WGPUDeviceLostReason reason,
    WGPUStringView message,
    WGPU_NULLABLE void *userdata1,
    WGPU_NULLABLE void *userdata2) {
  std::ignore = userdata1;
  std::ignore = userdata2;
  std::ignore = device;

  std::ostringstream oss;
  oss << "device lost: " << reason;

  if (nullptr != message.data) {
    oss << " message: " << std::string_view(message.data, message.length);
  }

  std::cout << oss.str() << '\n';
}

void UncapturedError(
    WGPUDevice const *device,
    WGPUErrorType type,
    WGPUStringView message,
    WGPU_NULLABLE void *userdata1,
    WGPU_NULLABLE void *userdata2) {
  std::ignore = userdata1;
  std::ignore = userdata2;
  std::ignore = device;

  std::ostringstream oss;
  oss << "uncaptured error: " << type;

  if (nullptr != message.data) {
    oss << " message: " << std::string_view(message.data, message.length);
  }

  std::cout << oss.str() << '\n';
}

WGPUSurfaceConfiguration CreateSurfaceConfiguration(
    const Window &window,
    const webgpu::Adapter &adapter,
    const webgpu::Surface &surface,
    const webgpu::Device &device,
    const ApplicationOptions &options) {
  WGPUSurfaceConfiguration surface_configuration = WGPU_SURFACE_CONFIGURATION_INIT;

  surface_configuration.width = window.GetWidth();
  surface_configuration.height = window.GetHeight();
  surface_configuration.format = surface.GetPreferredFormat(adapter);
  surface_configuration.usage = WGPUTextureUsage_RenderAttachment;
  surface_configuration.device = device.handle();
  surface_configuration.presentMode = options.present_mode;
  surface_configuration.alphaMode = WGPUCompositeAlphaMode_Opaque;

  return surface_configuration;
}

webgpu::Device CreateDevice(const ApplicationOptions &options, const webgpu::Adapter &adapter) {
  webgpu::DeviceBuilder builder;

  for (const auto feature : options.device_features) {
    builder.AddRequiredFeatureName(feature);
  }

  for (const auto feature : options.device_native_features) {
    builder.AddRequiredFeatureName(static_cast<WGPUFeatureName>(feature));
  }

  return builder.SetLimits(options.device_limits)
      .RegisterDeviceLostCallback(DeviceLost)
      .RegisterUncapturedErrorCallback(UncapturedError)
      .Build(adapter);
}

void DisplayThirdParties() {
  const std::uint32_t version = wgpuGetVersion();
  const std::uint32_t major = (version >> 24) & 0xFF;
  const std::uint32_t minor = (version >> 16) & 0xFF;
  const std::uint32_t patch = (version >> 8) & 0xFF;
  const std::uint32_t native = version & 0xFF;

  std::cout << "WebGPU version: " << major << '.' << minor << '.' << patch << '.' << native << '\n';

  std::cout << "nlohmann/json: " << NLOHMANN_JSON_VERSION_MAJOR << '.'
            << NLOHMANN_JSON_VERSION_MINOR << '.' << NLOHMANN_JSON_VERSION_PATCH << '\n';

  std::cout << "libspng: " << SPNG_VERSION_MAJOR << '.' << SPNG_VERSION_MINOR << '.'
            << SPNG_VERSION_PATCH << '\n';

  std::cout << "miniz: " << MZ_VERSION << '\n';
}

} // namespace

Application::Console::Console() {
#if defined(_WIN32) && defined(_DEBUG)
  AllocConsole();
  FILE *console_out = nullptr;
  freopen_s(&console_out, "conout$", "w", stdout);
#endif
}

Application::Application(const ApplicationOptions &options)
    : instance_(options.instance ? *options.instance : webgpu::InstanceBuilder().Build()),
      adapter_(options.adapter ? options.adapter : ChooseAdapter(instance_.EnumerateAdapters())),
      window_(options.window_title, options.width, options.height),
      surface_(instance_, window_.GetHandle(), Window::GetApplicationInstance()),
      device_(CreateDevice(options, *adapter_)),
      surface_configuration_(
          CreateSurfaceConfiguration(window_, *adapter_, surface_, device_, options)),
      surface_configurator_(surface_, surface_configuration_) {
  DisplayThirdParties();

  const auto adapter_info = adapter_->GetInfo();
  std::cout << "Chosen device " << adapter_info.adapterType() << " " << adapter_info.backendType()
            << " " << adapter_info.vendor() << '\n';

  window_.SetOnResize([this](const std::uint32_t width, const std::uint32_t height) {
    surface_configuration_.width = width;
    surface_configuration_.height = height;
    surface_configurator_.Configure(surface_configuration_);

    if (on_resize_) {
      on_resize_(width, height);
    }
  });

  // adapter no longer needed
  adapter_.reset();
}

bool Application::IsRunning() const {
  return !done_;
}

void Application::Stop() {
  done_ = true;
}

webgpu::Texture Application::GetCurrentTexture() {
  auto surface_texture = surface_.GetCurrentTexture();

  if (const auto status = surface_texture.status();
      status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
      status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal) {
    surface_configurator_.Configure(surface_configuration_);
  }

  return surface_texture.texture();
}

void Application::HandleEvents() {
  Event event{};
  event.order = EventOrder::BEGIN;
  event.window_handle = window_.GetHandle();

  if (on_event_) {
    on_event_(event);
  }

  event.order = EventOrder::SEQUENTIAL;

#ifdef _WIN32
  MSG msg;
  while (TRUE == ::PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
    if (WM_QUIT == msg.message) {
      done_ = true;
      break;
    }

    event.lparam = msg.lParam;
    event.wparam = msg.wParam;
    event.message = msg.message;
    event.screen_point.Set(msg.pt.x, msg.pt.y);

    if (on_event_) {
      on_event_(event);
    }

    ::TranslateMessage(&msg);
    ::DispatchMessage(&msg);
  }
#elif defined(__linux__)
  xcb_generic_event_t *event = nullptr;

  while (nullptr != (event = xcb_poll_for_event(connection))) {
    switch (event->response_type & ~0x80) {
    case XCB_EXPOSE: {
      xcb_flush(connection);
      break;
    }

    case XCB_KEY_PRESS: {
      done = true;
      break;
    }
    }

    ::free(event);
  }

  xcb_disconnect(connection);
#endif
}

void Application::SetOnResize(std::function<void(std::uint32_t, std::uint32_t)> on_resize) {
  on_resize_ = std::move(on_resize);
}

void Application::SetOnEvent(std::function<void(const Event &)> on_event) {
  on_event_ = std::move(on_event);
  window_.SetOnEvent(on_event_);
}

WGPUStatus Application::Present() {
  return surface_.Present();
}

webgpu::Device &Application::device() {
  return device_;
}

const Window &Application::window() const {
  return window_;
}

} // namespace rigel
