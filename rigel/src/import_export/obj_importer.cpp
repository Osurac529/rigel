#include "obj_importer.hpp"

#include <fstream>
#include <limits>
#include <string_view>
#include <vector>

#include "rigel/exception.hpp"
#include "rigel/geometry/center_operator.hpp"
#include "rigel/geometry/compute_tangents_operator.hpp"
#include "rigel/geometry/geometry.hpp"
#include "rigel/geometry/geometry_builder.hpp"
#include "rigel/geometry/invert_handedness_operator.hpp"
#include "rigel/geometry/pipeline.hpp"
#include "rigel/geometry/texture_coordinate_vertical_flip_operator.hpp"
#include "rigel/utilities/string.hpp"

namespace rigel::obj {

namespace {

[[nodiscard]] std::size_t ToIndex(const std::string_view &string, const std::size_t size) {
  const auto index = utilities::FromString<std::int64_t>(string);

  // obj indices can be negative, relative to the end
  if (index < 0) {
    return size - std::abs(index);
  }

  // obj indices are one based
  return index - 1;
}

void IgnoreWhiteSpace(std::istream &stream) {
  while (0 != std::isspace(stream.rdbuf()->sgetc())) {
    stream.get();
  }
}

void GetLine(std::istream &stream, std::string &line) {
  // leave EOF in the stream
  while (EOF != stream.rdbuf()->sgetc()) {
    const char character = static_cast<char>(stream.get());

    if ('\n' == character) {
      break;
    }

    line += character;
  }
}

void ReadFaces(
    std::istream &stream,
    std::vector<geometry::Vertex> &vertices,
    geometry::GeometryBuilder &builder,
    const std::vector<math::vec3f> &positions,
    const std::vector<math::vec2f> &texture_coordinates,
    const std::vector<math::vec3f> &normals) {
  std::string line;
  GetLine(stream, line);

  std::istringstream iss(line);
  std::string word;
  std::vector<std::string_view> split;

  vertices.clear();

  while (iss >> word) {
    if ('#' == word.front()) {
      break;
    }

    utilities::Split(split, word, '/');
    geometry::Vertex vertex;

    switch (split.size()) {
    case 3:
      vertex.Set(geometry::NORMAL_ATTRIBUTE, normals[ToIndex(split[2], normals.size())]);
      [[fallthrough]];
    case 2:
      vertex.Set(
          geometry::TEXTURE_ATTRIBUTE,
          texture_coordinates[ToIndex(split[1], texture_coordinates.size())]);
      [[fallthrough]];
    case 1:
      vertex.Set(geometry::POSITION_ATTRIBUTE, positions[ToIndex(split[0], positions.size())]);
      break;
    default:
      throw Exception("Face index split size invalid: " + std::to_string(split.size()));
    }

    vertices.push_back(std::move(vertex));
  }

  if (vertices.size() < 3) {
    throw Exception("Face must have at least three vertices.");
  }

  for (std::size_t i = 0; i < vertices.size() - 2; ++i) {
    builder.Add(vertices[0]);
    builder.Add(vertices[i + 1]);
    builder.Add(vertices[i + 2]);
  }
}

} // namespace

geometry::Geometry Import(const std::filesystem::path &path, const Options &options) {
  try {
    std::ifstream stream(path);

    if (!stream.is_open()) {
      throw Exception("Failed to open file: " + path.generic_string());
    }

    stream.exceptions(std::ifstream::badbit | std::ifstream::eofbit | std::ifstream::failbit);
    constexpr auto max_size = std::numeric_limits<std::streamsize>::max();
    std::string word;
    std::vector<math::vec3f> positions;
    std::vector<math::vec2f> texture_coordinates;
    std::vector<math::vec3f> normals;
    geometry::GeometryBuilder builder;
    std::vector<geometry::Vertex> vertices;

    vertices.reserve(3);

    while (EOF != stream.rdbuf()->sgetc()) {
      stream >> word;

      if ('#' == word.front()) {
        stream.ignore(max_size, '\n');
      } else if ("v" == word) {
        math::vec3f position;
        stream >> position;
        positions.push_back(position);
      } else if ("vt" == word) {
        math::vec2f texture_coordinate;
        stream >> texture_coordinate;
        texture_coordinates.push_back(texture_coordinate);
      } else if ("vn" == word) {
        math::vec3f normal;
        stream >> normal;
        normals.push_back(normal);
      } else if ("f" == word) {
        ReadFaces(stream, vertices, builder, positions, texture_coordinates, normals);
      }

      IgnoreWhiteSpace(stream);
    }

    geometry::Geometry geometry = builder.Build();

    geometry::Pipeline pipeline;

    pipeline.Register(std::make_unique<geometry::ComputeTangentsOperator>());
    pipeline.Register(std::make_unique<geometry::InvertHandednessOperator>());
    pipeline.Register(std::make_unique<geometry::TextureCoordinateVerticalFlipOperator>());

    if (options.center) {
      pipeline.Register(std::make_unique<geometry::CenterOperator>());
    }

    if (!pipeline.Run(geometry)) {
      throw Exception("Pipeline failed to run.");
    }

    return geometry;
  } catch (const std::ifstream::failure &failure) {
    throw Exception("Failed to read: " + path.generic_string() + " :" + failure.what());
  }
}

void Import(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const std::filesystem::path &path,
    const graphics::CPUAssetLibraryBuilderOptions &options) {
  geometry::Geometry geometry = Import(path, {.center = options.center});

  if (graphics::EMPTY_MATERIAL_INDEX == options.forced_material_index) {
    asset_library_builder.Add(geometry);
  } else {
    asset_library_builder.Add(geometry, options.forced_material_index);
  }
}

} // namespace rigel::obj
