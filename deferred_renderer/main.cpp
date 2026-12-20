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

    graphics::CPUAssetLibraryBuilder asset_library_builder;
    asset_library_builder.Import(R"(C:\Users\miker\Downloads\2CylinderEngine.glb)");

    graphics::AssetLibrary asset_library = asset_library_builder.Build().Build(device);
    // asset_library.Load("C:\\Users\\miker\\to_rigel_mesh\\asset_library.ral", device);

    graphics::Engine engine(
        device, application.window().GetWidth(), application.window().GetHeight(),
        application.GetCurrentTexture().GetFormat());

    // const graphics::Asset &asset = asset_library.assets[0];

    // graphics::AssetInstance asset_instance = engine.AddAsset(asset_library, asset);

    const auto sphere = engine.AddScene(asset_library, asset_library.scenes[0]);

    const float near_z = 0.1f;
    const float vertical_field_of_view = math::ToRadians(60.0f);

    graphics::Camera camera(application.window().GetWidth(), application.window().GetHeight());
    engine.SetCameraToProjection(camera.camera_to_projection());

    application.SetOnResize([&engine, &camera, &vertical_field_of_view,
                             &near_z](const std::uint32_t width, const std::uint32_t height) {
      engine.Resize(width, height);
      camera.Resize(width, height);
      engine.SetCameraToProjection(camera.camera_to_projection());
    });

    // put a point light in front of object
    const graphics::PointLight point_light(
        sphere.radius() * 4, sphere.center() + math::vec3f{0, 0, -sphere.radius() * 2},
        math::vec3f{1, 1, 1});
    engine.AddLight(point_light);

    float angle = 0;
    std::uint32_t frame_count = 0;
    auto last_time = std::chrono::steady_clock::now();

    float fit_distance = sphere.radius() / std::tan(vertical_field_of_view * 0.5f);

    if (fit_distance < near_z) {
      fit_distance = near_z + sphere.radius();
    }

    const math::vec3f home_camera_position(0, 0, -fit_distance);
    const math::vec3f home_camera_target(0, 0, 0);

    camera.LookAt(home_camera_position, home_camera_target);
    engine.SetWorldToCamera(camera.world_to_camera());

    std::cout << "center: " << sphere.center() << " radius: " << sphere.radius()
              << "\npoint light: " << point_light.position() << " " << point_light.radius()
              << "\ncamera position:" << camera.GetPosition() << '\n';

    input::Keyboard keyboard;
    input::Mouse mouse(application.window().GetHandle());
    mouse.sensitivity(0.4f);

    while (application.IsRunning()) {
      angle += 0.005f;

      //const math::mat4x4f transform_matrix = math::mat4x4f(math::MakeXRotation, angle) *
      //                                       math::mat4x4f(math::MakeYRotation, angle) *
      //                                       math::mat4x4f(math::MakeZRotation, angle);

      // asset_instance.draw_uniform.local_to_world(queue, transform_matrix);

      application.HandleEvents([&keyboard, &mouse](const Event &event) {
        keyboard.HandleEvent(event);
        mouse.HandleEvent(event);
      });

      if (keyboard.IsDown(input::Key::K_ESCAPE)) {
        application.Stop();
      }

      if (keyboard.IsDown(input::Key::K_W)) {
        camera.MoveForward();
      }

      if (keyboard.IsDown(input::Key::K_S)) {
        camera.MoveBackward();
      }

      if (keyboard.IsDown(input::Key::K_A)) {
        camera.StrafeLeft();
      }

      if (keyboard.IsDown(input::Key::K_D)) {
        camera.StrafeRight();
      }

      if (keyboard.IsDown(input::Key::K_R)) {
        camera.LookAt(home_camera_position, home_camera_target);
      }

      if (mouse.IsLeftButtonDown()) {
        camera.Orient(mouse.GetRelativeX(), mouse.GetRelativeY());
      }

      std::cout << mouse.GetMouseWheel() << "\n";

      engine.SetWorldToCamera(camera.world_to_camera());

      CommandEncoder command_encoder(device);

      const webgpu::Texture texture = application.GetCurrentTexture();
      engine.Render(command_encoder, TextureViewBuilder().Build(texture));

      webgpu::CommandBuffer command_buffer = command_encoder.Finish();

      device.GetQueue().Submit(command_buffer);

      if (WGPUStatus_Success != application.Present()) {
        std::cout << "failed present" << '\n';
      }

      const auto now = std::chrono::steady_clock::now();
      std::chrono::duration<double> elapsed_seconds = now - last_time;

      if (elapsed_seconds.count() >= 1) {
        last_time = now;
        std::cout << frame_count / elapsed_seconds.count() << '\n';
        frame_count = 0;
      }

      ++frame_count;
    }
  } catch (const std::exception &exception) {
    std::puts(exception.what());

    return EXIT_FAILURE;
  } catch (...) {
    std::puts("Unknown error\n");

    return EXIT_FAILURE;
  }


  return EXIT_SUCCESS;
}