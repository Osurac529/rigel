#include "glb_importer.hpp"

#include "rigel/exception.hpp"
#include "rigel/scene_graph/group.hpp"
#include "rigel/utilities/binary_input_stream.hpp"

#include <nlohmann/json.hpp>

namespace rigel::glb {

std::shared_ptr<scene_graph::Group> Import(const std::filesystem::path &path) {
  try {
    utilities::BinaryInputStream stream(path);

    std::uint32_t magic;
    stream.Read(magic);

    if (0x46546C67U != magic) {
      throw Exception("Not a glb file: " + path.string());
    }

    std::uint32_t version;
    stream.Read(version);

    if (2 != version) {
      throw Exception("GLB version not supported: " + std::to_string(version));
    }

    std::uint32_t file_size;
    stream.Read(file_size);

    nlohmann::json json;
    std::vector<std::vector<std::byte>> buffers;

    while (stream.stream().tellg() < file_size) {
      std::uint32_t chunk_length;
      stream.Read(chunk_length);

      std::uint32_t chunk_type;
      stream.Read(chunk_type);

      switch (chunk_type) {
      case 0x4E4F534AU: {
        stream.stream() >> json;
        break;
      }

      case 0x004E4942: {
        std::vector<std::byte> buffer;
        buffer.resize(chunk_length);

        stream.Read(buffer.data(), buffer.size());
        buffers.push_back(std::move(buffer));
        break;
      }

      default:
        stream.stream().seekg(chunk_length, std::ios_base::cur);
        break;
      }
    }

    std::shared_ptr<scene_graph::Group> root = scene_graph::Group::Create();

    return root;
  } catch (const std::ofstream::failure &failure) {
    throw Exception("Failed to read: " + path.string() + " :" + failure.what());
  }
}

} // namespace rigel::glb
