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
    const std::string OCCLUSION_TEXTURE = "occlusion";
    const std::string EMISSIVE_TEXTURE = "emissive";

    utilities::ArgumentParser argument_parser("Convert mesh formats into Rigel mesh format.");

    argument_parser.AddPath(INPUT_MESH, true);
    argument_parser.AddPath(OUTPUT_MESH, true);
    argument_parser.AddPath(ALBEDO_TEXTURE);
    argument_parser.AddFloat(ALBEDO_COLOR, std::uint32_t{4});
    argument_parser.AddPath(NORMAL_TEXTURE);
    argument_parser.AddPath(ROUGHNESS_METALLIC_TEXTURE);
    argument_parser.AddPath(OCCLUSION_TEXTURE);
    argument_parser.AddPath(EMISSIVE_TEXTURE);

    utilities::ArgumentParser::Arguments arguments = argument_parser.Parse(argc, argv);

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
