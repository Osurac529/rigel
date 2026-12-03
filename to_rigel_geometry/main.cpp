#include <iostream>

#include "rigel/rigel.hpp"

using namespace rigel;

int main(int argc, char **argv) {
  try {
    const std::string INPUT_MESH = "input_mesh";
    const std::string OUTPUT_MESH = "output_mesh";

    utilities::ArgumentParser argument_parser("Convert mesh formats into Rigel mesh format.");

    argument_parser.AddPath(INPUT_MESH, true);
    argument_parser.AddPath(OUTPUT_MESH, true);

    utilities::ArgumentParser::Arguments arguments = argument_parser.Parse(argc, argv);

    std::cout << std::get<std::filesystem::path>(arguments[INPUT_MESH]) << std::endl;

    geometry::Geometry geometry =
        geometry::GeometryImporter::Import(std::get<std::filesystem::path>(arguments[INPUT_MESH]));

    geometry::Pipeline pipeline;
    // pipeline.Register(std::make_unique<geometry::Import>(std::get<std::filesystem::path>(arguments[INPUT_MESH])));
    pipeline.Register(std::make_unique<geometry::ComputeTangentsOperator>());
    pipeline.Register(std::make_unique<geometry::InvertHandednessOperator>());
    // pipeline.Register(std::make_unique<geometry::Export>(std::get<std::filesystem::path>(arguments[OUTPUT_MESH])));

    if (!pipeline.Run(geometry)) {
      std::cout << "Pipeline failed to run." << std::endl;
    }

    geometry::GeometryExporter::Export(
        std::get<std::filesystem::path>(arguments[OUTPUT_MESH]), geometry);

  } catch (const std::exception &exception) {
    std::cout << exception.what() << std::endl;
  }

  return EXIT_SUCCESS;
}
