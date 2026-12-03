#include "rm_exporter.hpp"

#include <fstream>

#include "rigel/boundingvolume/sphere.hpp"
#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"

namespace rigel::geometry {

namespace {

// todo: move to utilities
class BinaryOutputStream {
public:
  explicit BinaryOutputStream(const std::filesystem::path &path) : stream_(path) {
    stream_.exceptions(std::ofstream::badbit | std::ofstream::eofbit | std::ofstream::failbit);
  }

  BinaryOutputStream &Write(const std::byte value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::int8_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::uint8_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::int16_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::uint16_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::int32_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::uint32_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::int64_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const std::uint64_t value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  BinaryOutputStream &Write(const float value) {
    stream_.write(reinterpret_cast<const char *>(&value), sizeof(value));

    return *this;
  }

  template <typename T> BinaryOutputStream &Write(const math::vec3<T> &value) {
    stream_.write(reinterpret_cast<const char *>(value.data()), value.BytesSize());

    return *this;
  }

  BinaryOutputStream &Write(const std::string &value) {
    if (value.length() > std::numeric_limits<std::uint16_t>::max()) {
      throw Exception("String too long.");
    }

    const auto length = static_cast<std::uint16_t>(value.length());
    Write(length);

    stream_.write(value.data(), length);

    return *this;
  }

  BinaryOutputStream &Write(const std::vector<std::byte> &value) {
    Write(value.size());
    stream_.write(reinterpret_cast<const char *>(value.data()), value.size());

    return *this;
  }

  std::ofstream &stream() { return stream_; }

private:
  std::ofstream stream_;
};

enum class ChunkType : std::uint16_t {
  VERTEX_BUFFER = 1,
  VERTEX_BUFFER_LAYOUT = 2,
  INDEX_BUFFER = 3,
  SPHERE_BOUNDING_VOLUME = 4,
  AABB_BOUNDING_VOLUME = 5,
  OBB_BOUNDING_VOLUME = 6
};

constexpr std::byte operator""_b(unsigned long long int val) {
  return static_cast<std::byte>(val);
}

void WriteVertexBufferChunk(
    BinaryOutputStream &stream,
    const graphics::CPUVertexBuffer &vertex_buffer) {
  stream.Write(static_cast<std::uint16_t>(ChunkType::VERTEX_BUFFER));

  const std::uint16_t VERSION = 1;
  stream.Write(VERSION);

  std::uint64_t chunk_size = 0;
  stream.Write(chunk_size);
  const std::ofstream::pos_type chunk_size_position = stream.stream().tellp();

  stream.Write(*vertex_buffer.buffer);

  chunk_size = stream.stream().tellp() - chunk_size_position;
  stream.stream().seekp(chunk_size_position);
  stream.Write(chunk_size);
  stream.stream().seekp(0, std::ofstream::end);
}

void WriteVertexBufferLayoutChunk(
    BinaryOutputStream &stream,
    graphics::CPUVertexBuffer &vertex_buffer) {
  stream.Write(static_cast<std::uint16_t>(ChunkType::VERTEX_BUFFER_LAYOUT));

  const std::uint16_t VERSION = 1;
  stream.Write(VERSION);

  std::uint64_t chunk_size = 0;
  stream.Write(chunk_size);
  const std::ofstream::pos_type chunk_size_position = stream.stream().tellp();

  const WGPUVertexBufferLayout &layout = vertex_buffer.layout.Get();

  stream.Write(layout.stepMode).Write(layout.arrayStride).Write(layout.attributeCount);

  for (std::size_t i = 0; i < layout.attributeCount; ++i) {
    const WGPUVertexAttribute &vertex_attribute = layout.attributes[i];

    stream.Write(vertex_attribute.format)
        .Write(vertex_attribute.offset)
        .Write(vertex_attribute.shaderLocation);
  }

  chunk_size = stream.stream().tellp() - chunk_size_position;
  stream.stream().seekp(chunk_size_position);
  stream.Write(chunk_size);
  stream.stream().seekp(0, std::ofstream::end);
}

void WriteVertexBufferAndLayoutChunks(BinaryOutputStream &stream, const Geometry &geometry) {
  graphics::CPUVertexBuffer vertex_buffer = graphics::VertexBufferBuilder().Add(geometry).Build();

  WriteVertexBufferChunk(stream, vertex_buffer);

  WriteVertexBufferLayoutChunk(stream, vertex_buffer);
}

void WriteIndexBufferChunk(BinaryOutputStream &stream, const Geometry &geometry) {
  if (!geometry.HasIndices()) {
    return;
  }

  stream.Write(static_cast<std::uint16_t>(ChunkType::INDEX_BUFFER));

  const std::uint16_t VERSION = 1;
  stream.Write(VERSION);

  std::uint64_t chunk_size = 0;
  stream.Write(chunk_size);
  const std::ofstream::pos_type chunk_size_position = stream.stream().tellp();

  const graphics::CPUIndexBuffer index_buffer =
      graphics::IndexBufferBuilder().Add(geometry).Build();

  stream.Write(index_buffer.format);
  stream.Write(*index_buffer.buffer);

  chunk_size = stream.stream().tellp() - chunk_size_position;
  stream.stream().seekp(chunk_size_position);
  stream.Write(chunk_size);
  stream.stream().seekp(0, std::ofstream::end);
}

void WriteSphereBoundingVolumeChunk(BinaryOutputStream &stream, const Geometry &geometry) {
  stream.Write(static_cast<std::uint16_t>(ChunkType::SPHERE_BOUNDING_VOLUME));

  const std::uint16_t VERSION = 1;
  stream.Write(VERSION);

  std::uint64_t chunk_size = 0;
  stream.Write(chunk_size);
  const std::ofstream::pos_type chunk_size_position = stream.stream().tellp();

  const boundingvolume::Sphere sphere(geometry);
  stream.Write(sphere.center());
  stream.Write(sphere.radius());

  chunk_size = stream.stream().tellp() - chunk_size_position;
  stream.stream().seekp(chunk_size_position);
  stream.Write(chunk_size);
  stream.stream().seekp(0, std::ofstream::end);
}

} // namespace

void ExportRigelMesh(const std::filesystem::path &path, const Geometry &geometry) {
  try {
    BinaryOutputStream stream(path);

    const std::array UUID = {0x81_b, 0x87_b, 0xd9_b, 0x67_b, 0x24_b, 0x86_b, 0x49_b, 0xec_b,
                             0xb8_b, 0x23_b, 0x80_b, 0x32_b, 0x8e_b, 0x9c_b, 0x9c_b, 0xb0_b};

    stream.stream().write(reinterpret_cast<const char *>(UUID.data()), UUID.size());

    const std::uint16_t VERSION = 1;
    stream.Write(VERSION);

    WriteVertexBufferAndLayoutChunks(stream, geometry);

    WriteIndexBufferChunk(stream, geometry);

    WriteSphereBoundingVolumeChunk(stream, geometry);
  } catch (const std::ofstream::failure &failure) {
    throw Exception("Failed to write: " + path.generic_string() + " :" + failure.what());
  }
}

} // namespace rigel::geometry
