#include <array>
#include <chrono>
#include <iostream>
#include <string_view>
#include <thread>

#include "rigel/generated/deferred_shaderper_draw_uniforms.hpp"
#include "rigel/rigel.hpp"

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

    auto glb = scene_graph::Importer::Import("C:\\Users\\miker\\Downloads\\Box.glb");

    asset::Asset asteroid_asset =
        asset::AssetImporter::Import("c:\\Users\\miker\\to_rigel_mesh\\asteroid.rm", device);

    std::cout << asteroid_asset.sphere.center() << " " << asteroid_asset.sphere.radius()
              << std::endl;

    float time = 0;
    const std::uint32_t render_scale = 1;
    graphics::DeferredRenderer deferred_renderer(
        device, {asteroid_asset.vertex_buffer.layout},
        application.window().GetWidth() / render_scale,
        application.window().GetHeight() / render_scale);

    graphics::LightRenderer light_renderer(
        device, application.window().GetWidth() / render_scale,
        application.window().GetHeight() / render_scale, WGPUTextureFormat_RGBA8Unorm);

    graphics::BlitRenderer blit_renderer(device, application.GetCurrentTexture().GetFormat());

    // put a point light over the object
    light_renderer.AddLight(
        graphics::PointLight(
            asteroid_asset.sphere.center() + math::vec3f{0, asteroid_asset.sphere.radius() * 2, 0},
            math::vec3f{1, 1, 1}));

    generated::per_draw_uniforms per_draw_uniforms(device);

    const webgpu::BindGroup per_draw_bind_group =
        webgpu::BindGroupBuilder()
            .AddBinding(
                webgpu::BindingBuilder()
                    .SetBinding(0)
                    .SetBuffer(per_draw_uniforms.buffer())
                    .Build())
            .SetLayout(deferred_renderer.per_draw_bind_group_layout())
            .Build(device);

    application.SetOnResize([&device, &deferred_renderer, &light_renderer](
                                const std::uint32_t width, const std::uint32_t height) {
      deferred_renderer.Resize(device, width / render_scale, height / render_scale);
      light_renderer.Resize(device, width / render_scale, height / render_scale);
    });

    const float vertical_field_of_view = math::ToRadians(60.0f);
    float angle = 0;
    std::uint32_t frame_count = 0;
    auto last_time = std::chrono::steady_clock::now();
    std::cout << -asteroid_asset.sphere.radius() / std::tan(vertical_field_of_view * 0.5f)
              << std::endl;

    while (application.IsRunning()) {
      ++time;
      angle += 0.005f;

      const math::vec3f camera_position(
          0, 0, -asteroid_asset.sphere.radius() / std::tan(vertical_field_of_view * 0.5f));

      const math::mat4x4 world_to_camera(
          camera_position, math::vec3f(0, 0, 0), math::vec3f(0, 1, 0));

      light_renderer.SetCameraPosition(queue, camera_position);

      const math::mat4x4f camera_to_projection(
          vertical_field_of_view,
          static_cast<float>(application.window().GetWidth()) / application.window().GetHeight(),
          0.1f, 10'000.0f);

      const math::mat4x4f transform_matrix = math::mat4x4f(math::MakeXRotation, angle) *
                                             math::mat4x4f(math::MakeYRotation, angle) *
                                             math::mat4x4f(math::MakeZRotation, angle);

      deferred_renderer.SetWorldToCamera(queue, world_to_camera);
      deferred_renderer.SetCameraToProjection(queue, camera_to_projection);
      per_draw_uniforms.local_to_world(queue, transform_matrix);
      per_draw_uniforms.normal_transform(
          queue, math::mat3x3f(transform_matrix).Transpose().Inverse());

      application.PollEvents([&application](const int key, const float, const float) {
        switch (key) {
        case VK_ESCAPE:
          application.Stop();
          break;
        }

        std::cout << key << std::endl;
      });

      CommandEncoder command_encoder(device);

      webgpu::RenderPassEncoder render_pass =
          deferred_renderer.CreateRenderPassEncoder(command_encoder);

      render_pass.SetIndexBuffer(
          asteroid_asset.index_buffer.buffer, asteroid_asset.index_buffer.format);
      render_pass.SetVertexBuffer(0, asteroid_asset.vertex_buffer.buffer);
      render_pass.SetBindGroup(
          1, asteroid_asset.material.bind_group(
                 deferred_renderer.material_bind_group_layout(), device));
      render_pass.SetBindGroup(2, per_draw_bind_group);
      render_pass.DrawIndexed(asteroid_asset.index_count, 1, 0, 0, 0);
      render_pass.End();

      // lighting pass
      light_renderer.Light(
          deferred_renderer.GetWorldPositionView(), deferred_renderer.GetAlbedoView(),
          deferred_renderer.GetNormalView(), deferred_renderer.GetRoughnessMetallicView(), device,
          command_encoder);

      // blit to output
      const webgpu::Texture texture = application.GetCurrentTexture();
      blit_renderer.Blit(
          TextureViewBuilder().Build(texture), light_renderer.GetView(), device, command_encoder);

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
