#include <iostream>
#include <cstdio>

#include "rigel/rigel.hpp"

#include <nlohmann/json.hpp>

using namespace rigel;

constexpr std::string_view ASSETS("assets");
constexpr std::string_view OUTPUT_ASSET_LIBRARY("output_asset_library");

[[nodiscard]] static argument_parser::ArgumentValues
ParseCommandLineArguments(int argc, const char **argv) {
  argument_parser::ArgumentParser argument_parser("Rigel asset builder.");

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(ASSETS)
          .SetDescription("Path to input assets json file.")
          .SetRequired(true)
          .Build());

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(OUTPUT_ASSET_LIBRARY)
          .SetDescription("Output path of asset library.")
          .SetRequired(true)
          .Build());

  return argument_parser.Parse(argc, argv);
}

[[nodiscard]] static nlohmann::json ParseJson(const std::filesystem::path &path) {

  try {
    std::ifstream stream(path);
    stream.exceptions(std::ios_base::badbit | std::ios_base::failbit | std::ios_base::eofbit);

    nlohmann::json json;

    stream >> json;

    return json;
  } catch (const std::ifstream::failure &exception) {
    throw Exception("Failed to read json from: " + path.string() + " error: " + exception.what());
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
    material_builder.SetOcclusion(builder.Add(image::Image2DR8(material_json["occlusion"])));
  }

  return builder.Add(material_builder.Build());
}

int main(int argc, const char **argv) {
  try {
    const argument_parser::ArgumentValues arguments = ParseCommandLineArguments(argc, argv);

    const nlohmann::json assets_json = ParseJson(arguments.Get<std::filesystem::path>(ASSETS));

    graphics::CPUAssetLibraryBuilder asset_library_builder;

    for (const nlohmann::json &asset_json : assets_json["assets"]) {
      graphics::CPUAssetLibraryBuilderOptions options;
      options.center = asset_json.value("center", false);

      if (asset_json.contains("material")) {
        options.forced_material_index =
            BuildMaterial(asset_library_builder, asset_json["material"]);
      }

      asset_library_builder.Import(asset_json["geometry"], options);
    }

    asset_library_builder.Build().Save(arguments.Get<std::filesystem::path>(OUTPUT_ASSET_LIBRARY));
  } catch (const std::exception &exception) {
    std::puts(exception.what());

    return EXIT_FAILURE;
  } catch (...) {
    std::puts("Unknown error\n");

    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
