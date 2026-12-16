#include <array>
#include <chrono>
#include <iostream>
#include <string_view>
#include <thread>

#include <rigel/rigel.hpp>

using namespace rigel;
using namespace webgpu;

int main() {
  try {
    WGPULimits device_limits = WGPU_LIMITS_INIT;
    // todo: Get this from DeferredRender statically
    device_limits.maxColorAttachmentBytesPerSample = 36;
    Application application({.device_limits = device_limits});

    Device &device = application.device();
    Queue queue = device.GetQueue();

    graphics::AssetLibrary asset_library;
    asset_library.Load("C:\\Users\\miker\\to_rigel_mesh\\asset_library.ral", device);

    graphics::Engine engine(
        device, application.window().GetWidth(), application.window().GetHeight(),
        application.GetCurrentTexture().GetFormat());

    const graphics::Asset &asset = asset_library.assets[0];

    graphics::AssetInstance asset_instance = engine.AddAsset(asset_library, asset);

    const float near_z = 0.1f;
    const float vertical_field_of_view = math::ToRadians(60.0f);

    math::mat4x4f camera_to_projection(
        vertical_field_of_view,
        static_cast<float>(application.window().GetWidth()) / application.window().GetHeight(),
        near_z, 10'000.0f);
    engine.SetCameraToProjection(camera_to_projection);

    application.SetOnResize([&engine, &camera_to_projection, &vertical_field_of_view,
                             &near_z](const std::uint32_t width, const std::uint32_t height) {
      engine.Resize(width, height);
      camera_to_projection = math::mat4x4f(
          vertical_field_of_view, static_cast<float>(width) / height, near_z, 10'000.0f);
      engine.SetCameraToProjection(camera_to_projection);
    });

    // put a point light over the object
    engine.AddLight(
        graphics::PointLight(
            asset.sphere.center() + math::vec3f{0, asset.sphere.radius() * 2, 0},
            math::vec3f{1, 1, 1}, 0.1f, 0, 0.001f));

    float angle = 0;
    std::uint32_t frame_count = 0;
    auto last_time = std::chrono::steady_clock::now();

    float fit_distance = asset.sphere.radius() / std::tan(vertical_field_of_view * 0.5f);

    if (fit_distance < near_z) {
      fit_distance = near_z + asset.sphere.radius();
    }

    const math::vec3f camera_position(0, 0, -fit_distance);
    const math::mat4x4 world_to_camera(camera_position, math::vec3f(0, 0, 0), math::vec3f(0, 1, 0));
    engine.SetWorldToCamera(world_to_camera);

    std::cout << "center: " << asset.sphere.center() << " radius: " << asset.sphere.radius()
              << " camera position:" << camera_position << std::endl;

    while (application.IsRunning()) {
      angle += 0.005f;

      const math::mat4x4f transform_matrix = math::mat4x4f(math::MakeXRotation, angle) *
                                             math::mat4x4f(math::MakeYRotation, angle) *
                                             math::mat4x4f(math::MakeZRotation, angle);

      asset_instance.draw_uniform.local_to_world(queue, transform_matrix);

      application.PollEvents([&application](const int key, const float, const float) {
        switch (key) {
        case VK_ESCAPE:
          application.Stop();
          break;
        }

        std::cout << key << std::endl;
      });

      CommandEncoder command_encoder(device);

      const webgpu::Texture texture = application.GetCurrentTexture();
      engine.Render(command_encoder, TextureViewBuilder().Build(texture));

      webgpu::CommandBuffer command_buffer = command_encoder.Finish();

      device.GetQueue().Submit(command_buffer);

      if (WGPUStatus_Success != application.Present()) {
        std::cout << "failed present" << std::endl;
      }

      const auto now = std::chrono::steady_clock::now();
      std::chrono::duration<double> elapsed_seconds = now - last_time;

      if (elapsed_seconds.count() >= 1) {
        last_time = now;
        std::cout << frame_count / elapsed_seconds.count() << std::endl;
        frame_count = 0;
      }

      ++frame_count;
    }
  } catch (const std::exception &exception) {
    std::cout << "Exception: " << exception.what() << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
