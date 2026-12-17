#include <array>
#include <chrono>
#include <iostream>
#include <string_view>
#include <thread>

#include <rigel/rigel.hpp>

using namespace rigel;
using namespace webgpu;

class Navigator {
public:
private:
};

class Camera {
public:
  explicit Camera(const std::uint32_t width, const std::uint32_t height)
      : near_z_(0.1f), far_z_(10'000), vertical_field_of_view_(60),
        aspect_ratio_(static_cast<float>(width) / height) {
    UpdateProjection();
  }

  void Resize(const std::uint32_t width, const std::uint32_t height) {
    aspect_ratio_ = static_cast<float>(width) / height;
    UpdateProjection();
  }

  void SetVerticalFieldOfView(const float angle_degrees) {
    vertical_field_of_view_ = angle_degrees;
    UpdateProjection();
  }

  void SetNear(const float near_z) {
    near_z_ = near_z;
    UpdateProjection();
  }

  void StrafeLeft(const float scale = 1) {
    math::vec4f column = camera_to_world_.column(3);
    column -= camera_to_world_.column(0) * scale;
    camera_to_world_.SetColumn(3, column);
  }

  void StrafeRight(const float scale = 1) {
    math::vec4f column = camera_to_world_.column(3);
    column += camera_to_world_.column(0) * scale;
    camera_to_world_.SetColumn(3, column);
  }

  void MoveForward(const float scale = 1) {
    math::vec4f column = camera_to_world_.column(3);
    column += camera_to_world_.column(2) * scale;
    camera_to_world_.SetColumn(3, column);
  }

  void MoveBackward(const float scale = 1) {
    math::vec4f column = camera_to_world_.column(3);
    column -= camera_to_world_.column(2) * scale;
    camera_to_world_.SetColumn(3, column);
  }

  void Orient(const float heading_degrees, const float pitch_degrees) {
    math::mat3x3f orientation(camera_to_world_);

    orientation *=
        math::mat3x3f{math::quaternionf{math::vec3f(0, 1, 0), math::ToRadians(heading_degrees)}};
    orientation *=
        math::mat3x3f{math::quaternionf{math::vec3f(1, 0, 0), math::ToRadians(pitch_degrees)}};

    const math::vec4f position = camera_to_world_.column(3);
    camera_to_world_ = math::mat4x4f(orientation);
    camera_to_world_.SetColumn(3, position);
  }

  void LookAt(
      const math::vec3f &eye,
      const math::vec3f &target,
      const math::vec3f &up = math::vec3f{0, 1, 0}) {
    const math::vec3f z_axis = (target - eye).Normalized();
    const math::vec3f x_axis = up.Cross(z_axis).Normalized();
    const math::vec3f y_axis = z_axis.Cross(x_axis);

    camera_to_world_.SetColumn(0, math::vec4f(x_axis, 0));
    camera_to_world_.SetColumn(1, math::vec4f(y_axis, 0));
    camera_to_world_.SetColumn(2, math::vec4f(z_axis, 0));
    camera_to_world_.SetColumn(3, eye.Homogeneous());
  }

  void SetPosition(const math::vec3f &position) {
    camera_to_world_.SetColumn(3, math::vec4f(position, 1));
  }

  math::vec3f GetPosition() const { return math::vec3f(camera_to_world_.column(3)); }

  math::mat4x4f world_to_camera() const {
    math::mat3x3f orientation(camera_to_world_);
    orientation.Transpose();

    math::mat4x4f world_to_camera(orientation);
    world_to_camera.SetColumn(3, math::vec4f(-(orientation * GetPosition())));

    return world_to_camera;
  }

  const math::mat4x4f &camera_to_world() const { return camera_to_world_; }

  const math::mat4x4f &camera_to_projection() const { return camera_to_projection_; }

private:
  void UpdateProjection() {
    camera_to_projection_ =
        math::mat4x4f(math::ToRadians(vertical_field_of_view_), aspect_ratio_, near_z_, far_z_);
  }

  float near_z_;
  float far_z_;
  float vertical_field_of_view_; // degrees
  float aspect_ratio_;
  math::mat4x4f camera_to_world_;
  math::mat4x4f camera_to_projection_;
};

int main() {
  try {
    WGPULimits device_limits = WGPU_LIMITS_INIT;
    // todo: Get this from DeferredRender statically
    device_limits.maxColorAttachmentBytesPerSample = 36;
    Application application({.device_limits = device_limits});

    for (const float angle : std::array{0.0f, 30.0f, 45.0f, 60.0f, 90.0f}) {
      const float angle_radians = math::ToRadians(angle);
      const math::quaternionf quaternion(math::vec3f{1, 0, 0}, angle_radians);
      const math::mat3x3f quat_to_mat(quaternion);
      const math::mat3x3f rot_mat(math::MakeXRotation, angle_radians);
      const math::vec3f point(0, 1, 0);

      std::cout << "=======================" << std::endl;
      std::cout << "angle: " << angle << std::endl;
      std::cout << "quat: " << quaternion << std::endl;
      std::cout << "quat to mat:\n" << quat_to_mat << std::endl;
      std::cout << "rot mat:\n" << rot_mat << std::endl;
      std::cout << "point: " << point << std::endl;
      std::cout << "quat mat point: " << quat_to_mat * point << std::endl;
      std::cout << "rot mat point: " << rot_mat * point << std::endl;
    }

    Device &device = application.device();
    Queue queue = device.GetQueue();

    graphics::CPUAssetLibraryBuilder asset_library_builder;
    asset_library_builder.Import("C:\\Users\\miker\\Downloads\\2CylinderEngine.glb");

    graphics::AssetLibrary asset_library = asset_library_builder.Build().Build(device);
    // asset_library.Load("C:\\Users\\miker\\to_rigel_mesh\\asset_library.ral", device);

    graphics::Engine engine(
        device, application.window().GetWidth(), application.window().GetHeight(),
        application.GetCurrentTexture().GetFormat());

    // const graphics::Asset &asset = asset_library.assets[0];

    // graphics::AssetInstance asset_instance = engine.AddAsset(asset_library, asset);

    const auto sphere = engine.AddScene(asset_library, asset_library.scenes[0]);

    const float mouse_sensitivity = 0.1f;
    const float near_z = 0.1f;
    const float vertical_field_of_view = math::ToRadians(60.0f);

    Camera camera(application.window().GetWidth(), application.window().GetHeight());
    engine.SetCameraToProjection(camera.camera_to_projection());

    application.SetOnResize([&engine, &camera, &vertical_field_of_view,
                             &near_z](const std::uint32_t width, const std::uint32_t height) {
      engine.Resize(width, height);
      camera.Resize(width, height);
      engine.SetCameraToProjection(camera.camera_to_projection());
    });

    // put a point light over the object
    // const graphics::PointLight point_light(
    //    sphere.center() + math::vec3f{0, 0, -sphere.radius() * 2}, math::vec3f{1, 1, 1}, 1, 0,
    //    0.001f);
    const graphics::PointLight point_light(
        sphere.radius() * 4, sphere.center() + math::vec3f{0, 0, -sphere.radius() * 2},
        math::vec3f{1, 1, 1});
    std::cout << "point light: " << point_light.radius() << std::endl;
    engine.AddLight(point_light);

    float angle = 0;
    std::uint32_t frame_count = 0;
    auto last_time = std::chrono::steady_clock::now();

    float fit_distance = sphere.radius() / std::tan(vertical_field_of_view * 0.5f);

    if (fit_distance < near_z) {
      fit_distance = near_z + sphere.radius();
    }

    camera.LookAt(math::vec3f{1, 1, 1}.Normalized() * (-fit_distance * 5), math::vec3f(0, 0, 0));
    // const math::vec3f camera_position(0, 0, -fit_distance * 5);
    // const math::mat4x4 world_to_camera(camera_position, math::vec3f(0, 0, 0), math::vec3f(0, 1,
    // 0));
    engine.SetWorldToCamera(camera.world_to_camera());

    std::cout << "center: " << sphere.center() << " radius: " << sphere.radius()
              << " camera position:" << camera.GetPosition() << std::endl;

    input::Keyboard keyboard;
    input::Mouse mouse;

    while (application.IsRunning()) {
      angle += 0.005f;

      const math::mat4x4f transform_matrix = math::mat4x4f(math::MakeXRotation, angle) *
                                             math::mat4x4f(math::MakeYRotation, angle) *
                                             math::mat4x4f(math::MakeZRotation, angle);

      // asset_instance.draw_uniform.local_to_world(queue, transform_matrix);

      application.PollEvents(
          [&keyboard,
           &mouse](WPARAM wparam, LPARAM lparam, UINT message, const float, const float) {
            keyboard.Poll(wparam, lparam, message);
            mouse.Poll(wparam, lparam, message);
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
        camera.LookAt(math::vec3f{0, 0, -fit_distance * 5}, math::vec3f(0, 0, 0));
      }

      if (mouse.IsLeftButtonDown()) {
        // std::cout << mouse.GetRelativeX() << " "
        //         << mouse.GetRelativeY() << std::endl;
        camera.Orient(
            static_cast<float>(mouse.GetRelativeX()) * mouse_sensitivity,
            static_cast<float>(mouse.GetRelativeY()) * mouse_sensitivity);
      }

      engine.SetWorldToCamera(camera.world_to_camera());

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