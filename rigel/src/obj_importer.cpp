#include "obj_importer.hpp"

#include <fstream>
#include <limits>
#include <string_view>
#include <vector>

#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"
#include "rigel/geometry/geometry_builder.hpp"
#include "rigel/utilities/string.hpp"

namespace rigel::geometry {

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

} // namespace

Geometry ImportOBJ(const std::filesystem::path &path) {
  try {
    std::ifstream stream(path);

    stream.exceptions(std::ifstream::badbit | std::ifstream::eofbit | std::ifstream::failbit);
    constexpr auto max_size = std::numeric_limits<std::streamsize>::max();
    std::string word;
    std::vector<std::string_view> split;
    std::vector<math::vec3f> positions;
    std::vector<math::vec2f> texture_coordinates;
    std::vector<math::vec3f> normals;
    GeometryBuilder builder;
    std::vector<Vertex> vertices;

    vertices.reserve(3);

    while (stream.rdbuf()->in_avail() > 0) {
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
        std::string line;
        std::getline(stream, line);

        std::istringstream iss(line);
        iss.exceptions(std::ifstream::badbit | std::ifstream::eofbit | std::ifstream::failbit);

        vertices.clear();

        while (iss.rdbuf()->in_avail() > 0) {
          iss >> word;

          if ('#' == word.front()) {
            stream.ignore(max_size, '\n');
            continue;
          }

          utilities::Split(split, word, '/');
          Vertex vertex;

          switch (split.size()) {
          case 3:
            vertex.Set(NORMAL_ATTRIBUTE, normals[ToIndex(split[2], normals.size())]);
            [[fallthrough]];
          case 2:
            vertex.Set(
                TEXTURE_ATTRIBUTE,
                texture_coordinates[ToIndex(split[1], texture_coordinates.size())]);
            [[fallthrough]];
          case 1:
            vertex.Set(POSITION_ATTRIBUTE, positions[ToIndex(split[0], positions.size())]);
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
          builder.Add(vertices[i + 1]);
          builder.Add(vertices[i + 2]);
          builder.Add(vertices[0]);
        }
      } else {
        stream.ignore(max_size, '\n');
      }
    }

    return builder.Build();
  } catch (const std::ifstream::failure &failure) {
    throw Exception("Failed to read: " + path.generic_string() + " :" + failure.what());
  }
}

} // namespace rigel::geometry
