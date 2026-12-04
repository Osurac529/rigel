#include <iostream>

#include "rigel/rigel.hpp"

using namespace rigel;

int main(int argc, const char **argv) {
  try {
    const std::string INPUT_MESH = "input_mesh";
    const std::string OUTPUT_MESH = "output_mesh";
    const std::string ALBEDO_TEXTURE = "albedo";
    const std::string ALBEDO_COLOR = "albedo_color";
    const std::string NORMAL_TEXTURE = "normal";
    const std::string ROUGHNESS_METALLIC_TEXTURE = "roughness_metallic";
    const std::string ROUGHNESS_TEXTURE = "roughness";
    const std::string ROUGHNESS_VALUE = "roughness_value";
    const std::string METALLIC_TEXTURE = "metallic";
    const std::string METALLIC_VALUE = "metallic_value";
    const std::string OCCLUSION_TEXTURE = "occlusion";
    const std::string EMISSIVE_TEXTURE = "emissive";
    const std::string EMISSIVE_COLOR = "emissive_color";

    argument_parser::ArgumentParser argument_parser("Rigel asset builder.");

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(INPUT_MESH)
            .SetDescription("Path to input mesh.")
            .SetRequired(true)
            .Build());

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(OUTPUT_MESH)
            .SetDescription("Path to output asset.")
            .SetRequired(true)
            .Build());

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(ALBEDO_TEXTURE)
            .SetDescription("Path to albedo image.")
            .Build());

    argument_parser.Add(
        argument_parser::FloatArgumentBuilder()
            .SetName(ALBEDO_COLOR)
            .SetDescription("Set albedo by color instead of an image.")
            .SetQuantity(4)
            .SetMin(0.0f)
            .SetMax(1.0f)
            .Build());

    argument_parser.SetMutuallyExclusive({ALBEDO_COLOR, ALBEDO_TEXTURE});

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(NORMAL_TEXTURE)
            .SetDescription("Path to normal image.")
            .Build());

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(ROUGHNESS_METALLIC_TEXTURE)
            .SetDescription("Path to roughness/metallic image.")
            .Build());

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(ROUGHNESS_TEXTURE)
            .SetDescription("Path to roughness image.")
            .Build());

    argument_parser.Add(
        argument_parser::FloatArgumentBuilder()
            .SetName(ROUGHNESS_VALUE)
            .SetDescription("Set roughness by value instead of an image.")
            .SetMin(0.0f)
            .SetMax(1.0f)
            .Build());

    argument_parser.SetMutuallyExclusive(
        {ROUGHNESS_METALLIC_TEXTURE, ROUGHNESS_TEXTURE, ROUGHNESS_VALUE});

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(METALLIC_TEXTURE)
            .SetDescription("Path to metallic image.")
            .Build());

    argument_parser.Add(
        argument_parser::FloatArgumentBuilder()
            .SetName(METALLIC_VALUE)
            .SetDescription("Set metallic by value instead of an image.")
            .SetMin(0.0f)
            .SetMax(1.0f)
            .Build());

    argument_parser.SetMutuallyExclusive(
        {ROUGHNESS_METALLIC_TEXTURE, METALLIC_TEXTURE, METALLIC_VALUE});

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(OCCLUSION_TEXTURE)
            .SetDescription("Path to occlusion image.")
            .Build());

    argument_parser.Add(
        argument_parser::PathArgumentBuilder()
            .SetName(EMISSIVE_TEXTURE)
            .SetDescription("Path to emissive image.")
            .Build());

    argument_parser.Add(
        argument_parser::FloatArgumentBuilder()
            .SetName(EMISSIVE_COLOR)
            .SetDescription("Set emissive by color instead of an image.")
            .SetQuantity(3)
            .SetMin(0.0f)
            .SetMax(1.0f)
            .Build());

    argument_parser.SetMutuallyExclusive({EMISSIVE_COLOR, EMISSIVE_TEXTURE});

    argument_parser::ArgumentParser::ArgumentValues arguments = argument_parser.Parse(argc, argv);

    geometry::Geometry geometry =
        geometry::GeometryImporter::Import(std::get<std::filesystem::path>(arguments[INPUT_MESH]));

    geometry::Pipeline pipeline;
    pipeline.Register(std::make_unique<geometry::ComputeTangentsOperator>());
    pipeline.Register(std::make_unique<geometry::InvertHandednessOperator>());

    if (!pipeline.Run(geometry)) {
      std::cout << "Pipeline failed to run." << std::endl;
    }

    graphics::MaterialBuilder material_builder;

    image::Image2DR8 roughness_image;
    image::Image2DR8 metallic_image;
    image::Image2DRG8 roughness_metallic_image;
    std::optional<float> roughness;
    std::optional<float> metallic;

    if (const auto both_texture_iter = arguments.find(ROUGHNESS_METALLIC_TEXTURE);
        arguments.end() != both_texture_iter) {
      const std::filesystem::path path = std::get<std::filesystem::path>(both_texture_iter->second);
      const image::Header header = image::ImageImporter::ReadHeader(path);

      if (2 == header.channels) {
        roughness_metallic_image.Load(path);
      } else {
        throw Exception(
            "Roughness/Metallic texture does not have two channels: " +
            std::to_string(header.channels));
      }
    } else if (
        const auto texture_iter = arguments.find(ROUGHNESS_TEXTURE);
        arguments.end() != texture_iter) {
      const std::filesystem::path path = std::get<std::filesystem::path>(texture_iter->second);
      const image::Header header = image::ImageImporter::ReadHeader(path);

      if (1 == header.channels) {
        roughness_image.Load(path);
      } else {
        throw Exception(
            "Roughness texture does not have one channel: " + std::to_string(header.channels));
      }
    } else if (
        const auto value_iter = arguments.find(ROUGHNESS_VALUE); arguments.end() != value_iter) {
      roughness = std::get<float>(value_iter->second);
    }

    if (const auto texture_iter = arguments.find(METALLIC_TEXTURE);
        arguments.end() != texture_iter) {
      const std::filesystem::path path = std::get<std::filesystem::path>(texture_iter->second);
      const image::Header header = image::ImageImporter::ReadHeader(path);

      if (1 == header.channels) {
        metallic_image.Load(path);
      } else {
        throw Exception(
            "Metallic texture does not have one channel: " + std::to_string(header.channels));
      }
    } else if (
        const auto value_iter = arguments.find(METALLIC_VALUE); arguments.end() != value_iter) {
      metallic = std::get<float>(value_iter->second);
    }

    // now we can decide what to do with roughness/metallic
    if (roughness_metallic_image.size() > 0) {
      material_builder.SetRoughnessMetallic(std::move(roughness_metallic_image));
    } else if (roughness_image.size() > 0 && metallic_image.size() > 0) {
      if (roughness_image.width() != metallic_image.width() ||
          roughness_image.height() != metallic_image.height()) {
        throw Exception("roughness and metallic images are not the same size.");
      }

      roughness_metallic_image.Resize(roughness_image.width(), roughness_image.height());

      // combine roughness and metallic textures into one
      roughness_image.Visit(
          [&roughness_metallic_image, &metallic_image](
              const std::uint32_t x, const std::uint32_t y,
              const image::Image2DR8::Pixel &pixel) -> bool {
            roughness_metallic_image.Set(
                x, y, image::Image2DRG8::Pixel(pixel, metallic_image.Get(x, y)));

            return false;
          });

      material_builder.SetRoughnessMetallic(std::move(roughness_metallic_image));
    } else if (roughness_image.size() > 0 && metallic) {
      roughness_metallic_image.Resize(roughness_image.width(), roughness_image.height());

      roughness_image.Visit(
          [&roughness_metallic_image, &metallic](
              const std::uint32_t x, const std::uint32_t y,
              const image::Image2DR8::Pixel &pixel) -> bool {
            roughness_metallic_image.Set(
                x, y,
                image::Image2DRG8::Pixel(
                    pixel, static_cast<image::Image2DRG8::Type>(*metallic * 255)));

            return false;
          });

      material_builder.SetRoughnessMetallic(std::move(roughness_metallic_image));
    } else if (roughness && metallic_image.size() > 0) {
      roughness_metallic_image.Resize(metallic_image.width(), metallic_image.height());

      metallic_image.Visit(
          [&roughness_metallic_image, &roughness](
              const std::uint32_t x, const std::uint32_t y,
              const image::Image2DR8::Pixel &pixel) -> bool {
            roughness_metallic_image.Set(
                x, y,
                image::Image2DRG8::Pixel(
                    static_cast<image::Image2DRG8::Type>(*roughness * 255), pixel));

            return false;
          });

      material_builder.SetRoughnessMetallic(std::move(roughness_metallic_image));
    } else if (roughness && metallic) {
      material_builder.SetRoughnessMetallic(*roughness, *metallic);
    } else {
      throw Exception("Must provide a roughness and metallic.");
    }

    if (const auto texture_iter = arguments.find(ALBEDO_TEXTURE); arguments.end() != texture_iter) {
      material_builder.SetAlbedo(
          image::Image2DRGBA8{std::get<std::filesystem::path>(texture_iter->second)});
    } else if (
        const auto color_iter = arguments.find(ALBEDO_COLOR); arguments.end() != color_iter) {
      material_builder.SetAlbedo(math::vec4f{std::get<std::vector<float>>(color_iter->second)});
    }

    if (const auto iter = arguments.find(NORMAL_TEXTURE); arguments.end() != iter) {
      material_builder.SetNormal(image::Image2DRGB8{std::get<std::filesystem::path>(iter->second)});
    }

    if (const auto iter = arguments.find(OCCLUSION_TEXTURE); arguments.end() != iter) {
      material_builder.SetOcclusion(
          image::Image2DR8{std::get<std::filesystem::path>(iter->second)});
    }

    if (const auto iter = arguments.find(EMISSIVE_TEXTURE); arguments.end() != iter) {
      material_builder.SetEmissive(
          image::Image2DRGB8{std::get<std::filesystem::path>(iter->second)});
    } else if (
        const auto color_iter = arguments.find(EMISSIVE_COLOR); arguments.end() != color_iter) {
      material_builder.SetEmissive(math::vec3f{std::get<std::vector<float>>(color_iter->second)});
    }

    geometry::GeometryExporter::Export(
        std::get<std::filesystem::path>(arguments[OUTPUT_MESH]), geometry,
        material_builder.Build());

  } catch (const std::exception &exception) {
    std::cout << exception.what() << std::endl;

    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
