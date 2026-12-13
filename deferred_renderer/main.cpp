#include <array>
#include <chrono>
#include <iostream>
#include <string_view>
#include <thread>

#include "rigel/generated/deferred_shaderper_draw_uniforms.hpp"
#include "rigel/rigel.hpp"

#include <nlohmann/json.hpp>

using namespace rigel;
using namespace webgpu;

[[nodiscard]] static nlohmann::json ParseJson(const std::filesystem::path &path) {

  try {
    std::ifstream stream(path);
    stream.exceptions(std::ios_base::badbit | std::ios_base::failbit | std::ios_base::eofbit);

    nlohmann::json json;

    stream >> json;

    return json;
  } catch (const std::ifstream::failure &exception) {
    throw rigel::Exception(
        "Failed to read json from: " + path.string() + " error: " + exception.what());
  }
}

[[nodiscard]] static std::uint16_t
BuildMaterial(graphics::CPUAssetLibraryBuilder &builder, const nlohmann::json &material_json) {
  graphics::CPUMaterialBuilder material_builder = builder.CreateMaterialBuilder();

  if (material_json.contains("albedo")) {
    material_builder.SetAlbedo(builder.Add(image::Image2DRGBA8(material_json["albedo"])));
  }

  if (material_json.contains("normal")) {
    material_builder.SetNormal(builder.Add(image::Image2DRGB8(material_json["normal"])));
  }

  if (material_json.contains("roughness")) {
    material_builder.SetRoughness(builder.Add(image::Image2DR8(material_json["roughness"])));
  }

  if (material_json.contains("metallic")) {
    material_builder.SetMetallic(builder.Add(image::Image2DR8(material_json["metallic"])));
  }

  if (material_json.contains("emissive")) {
    material_builder.SetEmissive(builder.Add(image::Image2DRGB8(material_json["emissive"])));
  }

  if (material_json.contains("occlusion")) {
    material_builder.SetEmissive(builder.Add(image::Image2DR8(material_json["occlusion"])));
  }

  return builder.Add(material_builder.Build());
}

int main() {
  try {
    WGPULimits device_limits = WGPU_LIMITS_INIT;
    // todo: Get this from DeferredRender statically
    device_limits.maxColorAttachmentBytesPerSample = 36;
    Application application({.device_limits = device_limits});

    Device &device = application.device();
    Queue queue = device.GetQueue();

    const nlohmann::json assets_json = ParseJson("C:\\Users\\miker\\to_rigel_mesh\\test.json");

    graphics::CPUAssetLibraryBuilder asset_library_builder;

    for (const nlohmann::json &asset_json : assets_json["assets"]) {
      graphics::CPUAssetLibraryBuilder::Options options;
      options.center = asset_json.value("center", false);

      if (asset_json.contains("material")) {
        options.forced_material_index =
            BuildMaterial(asset_library_builder, asset_json["material"]);
      }

      asset_library_builder.Import(asset_json["geometry"], options);
    }

    graphics::AssetLibrary asset_library = asset_library_builder.Build().Build(device);

    graphics::Engine engine(
        device, application.window().GetWidth(), application.window().GetHeight(),
        application.GetCurrentTexture().GetFormat());

    // engine.SetRenderScale(3);

    const graphics::Asset &asset = asset_library.assets[2];

    graphics::AssetInstance asset_instance = engine.AddAsset(asset_library, asset);
    //graphics::AssetInstance asset_instance2 =
    //    engine.AddAsset(asset_library, asset_library.assets[0]);

    application.SetOnResize([&engine](const std::uint32_t width, const std::uint32_t height) {
      engine.Resize(width, height);
    });

    // put a point light over the object
    engine.AddLight(
        graphics::PointLight(
            asset.sphere.center() + math::vec3f{0, asset.sphere.radius() * 16, 0},
            math::vec3f{.1f, .1f, .1f}, 0, 0.1f, .01f));

    const float vertical_field_of_view = math::ToRadians(60.0f);
    float angle = 0;
    std::uint32_t frame_count = 0;
    auto last_time = std::chrono::steady_clock::now();
    const float near_z = 0.1f;
    const math::mat4x4f camera_to_projection(
        vertical_field_of_view,
        static_cast<float>(application.window().GetWidth()) / application.window().GetHeight(),
        near_z, 10'000.0f);

    engine.SetCameraToProjection(camera_to_projection);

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
      //asset_instance2.draw_uniform.local_to_world(queue, transform_matrix);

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
