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
    const std::string ROUGHNESS = "roughness_value";
    const std::string METALLIC = "metallic_value";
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
        argument_parser::FloatArgumentBuilder()
            .SetName(ROUGHNESS)
            .SetDescription("Set roughness by value instead of an image.")
            .SetMin(0.0f)
            .SetMin(1.0f)
            .Build());

    argument_parser.Add(
        argument_parser::FloatArgumentBuilder()
            .SetName(METALLIC)
            .SetDescription("Set metallic by value instead of an image.")
            .SetMin(0.0f)
            .SetMin(1.0f)
            .Build());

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

    if (const auto iter = arguments.find(ALBEDO_TEXTURE); arguments.end() != iter) {
      material_builder.SetAlbedo(
          image::Image2DRGBA8{std::get<std::filesystem::path>(iter->second)});
    }

    if (const auto iter = arguments.find(NORMAL_TEXTURE); arguments.end() != iter) {
      material_builder.SetNormal(image::Image2DRGB8{std::get<std::filesystem::path>(iter->second)});
    }

    if (const auto iter = arguments.find(ROUGHNESS_METALLIC_TEXTURE); arguments.end() != iter) {
      material_builder.SetRoughnessMetallic(
          image::Image2DRG8{std::get<std::filesystem::path>(iter->second)});
    }

    if (const auto iter = arguments.find(OCCLUSION_TEXTURE); arguments.end() != iter) {
      material_builder.SetOcclusion(
          image::Image2DR8{std::get<std::filesystem::path>(iter->second)});
    }

    if (const auto iter = arguments.find(EMISSIVE_TEXTURE); arguments.end() != iter) {
      material_builder.SetEmissive(
          image::Image2DRGB8{std::get<std::filesystem::path>(iter->second)});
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
