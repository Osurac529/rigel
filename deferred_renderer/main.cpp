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

    geometry::Geometry loaded_mesh =
        geometry::GeometryImporter::Import("C:\\Users\\miker\\Downloads\\Rocky_Asteroid_5.obj");

    image::Image2DRGBA8 image_checker_board =
        image::ImageBuilder::BuildCheckerBoardWithAlpha(2048, 2048, 64);
    image::ImageExporter::Export("checker_board.ppm", image_checker_board);

    const graphics::Texture2D texture_checker_board = graphics::Texture2DBuilder()
                                                          .SetUsage(WGPUTextureUsage_TextureBinding)
                                                          .Build(device, image_checker_board);
    const webgpu::TextureView texture_view_checker_board = texture_checker_board.View();
    const webgpu::Sampler sampler = SamplerBuilder().Build(device);

    const geometry::Geometry mesh = geometry::ParametricGeometryBuilder::BuildCube(
        {.texture_coordinates = true, .normals = true, .tangents = true});
    mesh.Validate();

    ply::PlyStream ply_stream(ply::Topology::LINE);

    mesh.VisitAttribute(
        geometry::TANGENT_ATTRIBUTE,
        [&ply_stream, &mesh](const std::uint32_t index, const math::vec4f &tangent) {
          const auto position = mesh.Get<math::vec3f>(geometry::POSITION_ATTRIBUTE, index);

          ply_stream << ply_stream.current_index();
          ply_stream << position;

          ply_stream << ply_stream.current_index();
          ply_stream << (position + math::vec3f(tangent));
        });

    ply_stream.Save("tangents.ply");

    const graphics::VertexBuffer vertex_buffer =
        graphics::VertexBufferBuilder().Add(mesh).Build(device);
    const graphics::IndexBuffer index_buffer =
        graphics::IndexBufferBuilder().Add(mesh).Build(device);

    float time = 0;
    const std::uint32_t render_scale = 1;
    graphics::DeferredRenderer deferred_renderer(
        device, {vertex_buffer.layout}, application.window().GetWidth() / render_scale,
        application.window().GetHeight() / render_scale);

    graphics::BlitRenderer blit_renderer(device, application.GetCurrentTexture().GetFormat());

    generated::per_draw_uniforms per_draw_uniforms(device);

    const graphics::Material material =
        graphics::MaterialBuilder()
            .SetAlbedo(std::move(image_checker_board))
            .SetNormal(image::Image2DRGB8(2048, 2048, image::Image2DRGB8::Pixel(128, 64, 200)))
            .SetRoughnessMetallic(image::Image2DRG8(2048, 2048, image::Image2DRG8::Pixel(128, 0)))
            .SetBindGroupLayout(deferred_renderer.material_bind_group_layout())
            .Build(device);

    const webgpu::BindGroup per_draw_bind_group =
        webgpu::BindGroupBuilder()
            .AddBinding(
                webgpu::BindingBuilder()
                    .SetBinding(0)
                    .SetBuffer(per_draw_uniforms.buffer())
                    .Build())
            .SetLayout(deferred_renderer.per_draw_bind_group_layout())
            .Build(device);

    application.SetOnResize(
        [&device, &deferred_renderer](const std::uint32_t width, const std::uint32_t height) {
          deferred_renderer.Resize(device, width / render_scale, height / render_scale);
        });

    float angle = 0;
    std::uint32_t frame_count = 0;
    auto last_time = std::chrono::steady_clock::now();

    while (application.IsRunning()) {
      ++time;
      angle += 0.01f;

      const math::mat4x4 world_to_camera(
          math::vec3f(0, 0, -3), math::vec3f(0, 0, 0), math::vec3f(0, 1, 0));

      const math::mat4x4f camera_to_projection(
          math::ToRadians(60.0f),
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

      application.PollEvents(
          [](const int key, const float, const float) { std::cout << key << std::endl; });

      CommandEncoder command_encoder(device);

      webgpu::RenderPassEncoder render_pass =
          deferred_renderer.CreateRenderPassEncoder(command_encoder);

      render_pass.SetIndexBuffer(index_buffer.buffer, index_buffer.format);
      render_pass.SetVertexBuffer(0, vertex_buffer.buffer);
      render_pass.SetBindGroup(1, material.bind_group());
      render_pass.SetBindGroup(2, per_draw_bind_group);
      render_pass.DrawIndexed(mesh.GetIndexCount(), 1, 0, 0, 0);
      render_pass.End();

      // todo: lighting pass

      // blit to output
      const webgpu::Texture texture = application.GetCurrentTexture();
      blit_renderer.Blit(
          TextureViewBuilder().Build(texture), deferred_renderer.GetAlbedoView(), device,
          command_encoder);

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
