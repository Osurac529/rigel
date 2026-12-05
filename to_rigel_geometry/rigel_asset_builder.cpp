#include <iostream>

#include "rigel/rigel.hpp"

using namespace rigel;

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
const std::string OCCLUSION_VALUE = "occlusion_value";
const std::string EMISSIVE_TEXTURE = "emissive";
const std::string EMISSIVE_COLOR = "emissive_color";

[[nodiscard]] static argument_parser::ArgumentValues
ParseCommandLineArguments(int argc, const char **argv) {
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
          .SetRequired(true)
          .Build());

  argument_parser.Add(
      argument_parser::FloatArgumentBuilder()
          .SetName(ALBEDO_COLOR)
          .SetDescription("Set albedo by color instead of an image.")
          .SetQuantity(4)
          .SetMin(0.0f)
          .SetMax(1.0f)
          .SetRequired(true)
          .Build());

  argument_parser.SetMutuallyExclusive({ALBEDO_COLOR, ALBEDO_TEXTURE});

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(NORMAL_TEXTURE)
          .SetDescription("Path to normal image.")
          .SetRequired(true)
          .Build());

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(ROUGHNESS_METALLIC_TEXTURE)
          .SetDescription("Path to roughness/metallic image.")
          .SetRequired(true)
          .Build());

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(ROUGHNESS_TEXTURE)
          .SetDescription("Path to roughness image.")
          .SetRequired(true)
          .Build());

  argument_parser.Add(
      argument_parser::FloatArgumentBuilder()
          .SetName(ROUGHNESS_VALUE)
          .SetDescription("Set roughness by value instead of an image.")
          .SetMin(0.0f)
          .SetMax(1.0f)
          .SetRequired(true)
          .Build());

  argument_parser.SetMutuallyExclusive(
      {ROUGHNESS_METALLIC_TEXTURE, ROUGHNESS_TEXTURE, ROUGHNESS_VALUE});

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(METALLIC_TEXTURE)
          .SetDescription("Path to metallic image.")
          .SetRequired(true)
          .Build());

  argument_parser.Add(
      argument_parser::FloatArgumentBuilder()
          .SetName(METALLIC_VALUE)
          .SetDescription("Set metallic by value instead of an image.")
          .SetMin(0.0f)
          .SetMax(1.0f)
          .SetRequired(true)
          .Build());

  argument_parser.SetMutuallyExclusive(
      {ROUGHNESS_METALLIC_TEXTURE, METALLIC_TEXTURE, METALLIC_VALUE});

  argument_parser.Add(
      argument_parser::PathArgumentBuilder()
          .SetName(OCCLUSION_TEXTURE)
          .SetDescription("Path to occlusion image.")
          .Build());

  argument_parser.Add(
      argument_parser::FloatArgumentBuilder()
          .SetName(OCCLUSION_VALUE)
          .SetDescription("Set occlusion by value instead of an image.")
          .SetMin(0.0f)
          .SetMax(1.0f)
          .Build());

  argument_parser.SetMutuallyExclusive({OCCLUSION_TEXTURE, OCCLUSION_VALUE});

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

  return argument_parser.Parse(argc, argv);
}

static void BuildRoughnessMetallicMaterial(
    graphics::MaterialBuilder &material_builder,
    const argument_parser::ArgumentValues &arguments) {
  image::Image2DRG8 roughness_metallic_image;

  arguments.Run(
      ROUGHNESS_METALLIC_TEXTURE,
      [&roughness_metallic_image](const argument_parser::ArgumentValue &argument_value) {
        const std::filesystem::path path = std::get<std::filesystem::path>(argument_value);
        const image::Header header = image::ImageImporter::ReadHeader(path);

        if (2 == header.channels) {
          roughness_metallic_image.Load(path);
        } else {
          throw Exception(
              "Roughness/Metallic texture does not have two channels: " +
              std::to_string(header.channels));
        }
      });

  image::Image2DR8 roughness_image;

  arguments.Run(
      ROUGHNESS_TEXTURE, [&roughness_image](const argument_parser::ArgumentValue &argument_value) {
        const std::filesystem::path path = std::get<std::filesystem::path>(argument_value);
        const image::Header header = image::ImageImporter::ReadHeader(path);

        if (1 == header.channels) {
          roughness_image.Load(path);
        } else {
          throw Exception(
              "Roughness texture does not have one channel: " + std::to_string(header.channels));
        }
      });

  std::optional<float> roughness;

  arguments.Run(
      ROUGHNESS_VALUE, [&roughness](const argument_parser::ArgumentValue &argument_value) {
        roughness = std::get<float>(argument_value);
      });

  image::Image2DR8 metallic_image;

  arguments.Run(
      METALLIC_TEXTURE, [&metallic_image](const argument_parser::ArgumentValue &argument_value) {
        const std::filesystem::path path = std::get<std::filesystem::path>(argument_value);
        const image::Header header = image::ImageImporter::ReadHeader(path);

        if (1 == header.channels) {
          metallic_image.Load(path);
        } else {
          throw Exception(
              "Metallic texture does not have one channel: " + std::to_string(header.channels));
        }
      });

  std::optional<float> metallic;

  arguments.Run(METALLIC_VALUE, [&metallic](const argument_parser::ArgumentValue &argument_value) {
    metallic = std::get<float>(argument_value);
  });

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
}

int main(int argc, const char **argv) {
  try {
    const argument_parser::ArgumentValues arguments = ParseCommandLineArguments(argc, argv);

    geometry::Geometry geometry;

    arguments.Run(INPUT_MESH, [&geometry](const argument_parser::ArgumentValue &argument_value) {
      geometry =
          geometry::GeometryImporter::Import(std::get<std::filesystem::path>(argument_value));

      geometry.Validate();

      geometry::Pipeline pipeline;

      pipeline.Register(std::make_unique<geometry::ComputeTangentsOperator>());
      pipeline.Register(std::make_unique<geometry::InvertHandednessOperator>());
      pipeline.Register(std::make_unique<geometry::TextureCoordinateVerticalFlipOperator>());

      if (!pipeline.Run(geometry)) {
        throw Exception("Pipeline failed to run.");
      }

      geometry.Validate();

      {
        ply::PlyStream ply_stream(ply::Topology::LINE);

        geometry.VisitAttribute(
            geometry::TANGENT_ATTRIBUTE,
            [&ply_stream, &geometry](const std::uint32_t index, const math::vec4f &tangent) {
              const auto position = geometry.Get<math::vec3f>(geometry::POSITION_ATTRIBUTE, index);

              ply_stream << ply_stream.current_index();
              ply_stream << position;

              ply_stream << ply_stream.current_index();
              ply_stream << (position + math::vec3f(tangent));
            });

        ply_stream.Save("tangents.ply");
      }

      {
        ply::PlyStream ply_stream(ply::Topology::LINE);

        geometry.VisitAttribute(
            geometry::NORMAL_ATTRIBUTE,
            [&ply_stream, &geometry](const std::uint32_t index, const math::vec3f &normal) {
              const auto position = geometry.Get<math::vec3f>(geometry::POSITION_ATTRIBUTE, index);

              ply_stream << ply_stream.current_index();
              ply_stream << position;

              ply_stream << ply_stream.current_index();
              ply_stream << (position + (normal * 0.1f));
            });

        ply_stream.Save("normals.ply");
      }
    });

    graphics::MaterialBuilder material_builder;

    BuildRoughnessMetallicMaterial(material_builder, arguments);

    arguments.Run(
        ALBEDO_TEXTURE, [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetAlbedo(
              image::Image2DRGBA8{std::get<std::filesystem::path>(argument_value)});
        });

    arguments.Run(
        ALBEDO_COLOR, [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetAlbedo(math::vec4f{std::get<std::vector<float>>(argument_value)});
        });

    arguments.Run(
        NORMAL_TEXTURE, [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetNormal(
              image::Image2DRGB8{std::get<std::filesystem::path>(argument_value)});
        });

    arguments.Run(
        EMISSIVE_TEXTURE,
        [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetEmissive(
              image::Image2DRGB8{std::get<std::filesystem::path>(argument_value)});
        });

    arguments.Run(
        EMISSIVE_COLOR, [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetEmissive(math::vec3f{std::get<std::vector<float>>(argument_value)});
        });

    arguments.Run(
        OCCLUSION_TEXTURE,
        [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetOcclusion(
              image::Image2DR8{std::get<std::filesystem::path>(argument_value)});
        });

    arguments.Run(
        OCCLUSION_VALUE, [&material_builder](const argument_parser::ArgumentValue &argument_value) {
          material_builder.SetOcclusion(std::get<float>(argument_value));
        });

    arguments.Run(
        OUTPUT_MESH,
        [&geometry, &material_builder](const argument_parser::ArgumentValue &argument_value) {
          asset::AssetExporter::Export(
              std::get<std::filesystem::path>(argument_value), geometry, material_builder.Build());
        });
  } catch (const std::exception &exception) {
    std::cout << exception.what() << std::endl;

    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
