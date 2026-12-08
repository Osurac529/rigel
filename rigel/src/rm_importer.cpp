#include "rm_importer.hpp"

#include "rigel/exception.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"
#include "rigel/utilities/binary_input_stream.hpp"
#include "rm_common.hpp"

namespace rigel::rm {

namespace {

void ReadVertexBufferChunk(
    utilities::BinaryInputStream &stream,
    graphics::VertexBufferBuilder &vertex_buffer_builder,
    WGPUPrimitiveTopology &topology,
    const std::uint16_t version) {
  if (1 != version) {
    throw Exception("wrong vertex buffer chunk version.");
  }

  std::uint64_t buffer_size;
  stream.Read(buffer_size);

  std::vector<std::byte> buffer(buffer_size);
  stream.Read(buffer.data(), buffer.size());

  // WGPUPrimitiveTopology topology;
  std::int32_t topology_raw;
  stream.Read(topology_raw);
  topology = static_cast<WGPUPrimitiveTopology>(topology_raw);

  vertex_buffer_builder.SetBuffer(std::move(buffer));
}

void ReadVertexBufferLayoutChunk(
    utilities::BinaryInputStream &stream,
    graphics::VertexBufferBuilder &vertex_buffer_builder,
    const std::uint16_t version) {
  if (1 != version) {
    throw Exception("wrong vertex buffer layout chunk version.");
  }

  std::int32_t step_mode;
  stream.Read(step_mode);

  std::uint64_t stride;
  stream.Read(stride);

  std::uint64_t attribute_count;
  stream.Read(attribute_count);

  webgpu::VertexBufferLayoutBuilder builder;
  builder.SetStepMode(static_cast<WGPUVertexStepMode>(step_mode)).SetStride(stride);

  for (std::uint64_t i = 0; i < attribute_count; ++i) {
    std::int32_t format;
    stream.Read(format);

    std::uint64_t offset;
    stream.Read(offset);

    std::uint32_t shader_location;
    stream.Read(shader_location);

    builder.AddAttribute(static_cast<WGPUVertexFormat>(format), offset, shader_location);
  }

  vertex_buffer_builder.SetLayout(builder.Build());
}

void ReadIndexBufferChunk(
    utilities::BinaryInputStream &stream,
    graphics::IndexBufferBuilder &index_buffer_builder,
    std::uint32_t &index_count,
    const std::uint16_t version) {
  if (1 != version) {
    throw Exception("wrong index buffer chunk version.");
  }

  std::int32_t format;
  stream.Read(format);

  std::uint64_t buffer_size;
  stream.Read(buffer_size);

  std::vector<std::byte> buffer(buffer_size);
  stream.Read(buffer.data(), buffer.size());

  stream.Read(index_count);

  index_buffer_builder.SetBuffer(std::move(buffer)).SetFormat(static_cast<WGPUIndexFormat>(format));
}

template <typename T> void ReadEmbeddedTexture(T &image, utilities::BinaryInputStream &stream) {
  std::uint32_t width;
  stream.Read(width);

  std::uint32_t height;
  stream.Read(height);

  image.Resize(width, height);
  stream.Read(reinterpret_cast<std::byte *>(image.data()), image.BytesSize());
}

void ReadAlbedo(utilities::BinaryInputStream &stream, graphics::MaterialBuilder &builder) {
  std::uint8_t source;
  stream.Read(source);

  switch (static_cast<TextureSource>(source)) {
  case TextureSource::EMBEDDED: {
    image::Image2DRGBA8 image;
    ReadEmbeddedTexture(image, stream);
    builder.SetAlbedo(std::move(image));

    break;
  }
  default:
    throw Exception("Other source not supported yet.");
  }
}

void ReadRoughnessMetallic(
    utilities::BinaryInputStream &stream,
    graphics::MaterialBuilder &builder) {
  std::uint8_t source;
  stream.Read(source);

  switch (static_cast<TextureSource>(source)) {
  case TextureSource::EMBEDDED: {
    image::Image2DRG8 image;
    ReadEmbeddedTexture(image, stream);
    builder.SetRoughnessMetallic(std::move(image));

    break;
  }
  default:
    throw Exception("Other source not supported yet.");
  }
}

void ReadEmissive(utilities::BinaryInputStream &stream, graphics::MaterialBuilder &builder) {
  std::uint8_t source;
  stream.Read(source);

  switch (static_cast<TextureSource>(source)) {
  case TextureSource::EMBEDDED: {
    image::Image2DRGB8 image;
    ReadEmbeddedTexture(image, stream);
    builder.SetEmissive(std::move(image));

    break;
  }
  default:
    throw Exception("Other source not supported yet.");
  }
}

void ReadNormal(utilities::BinaryInputStream &stream, graphics::MaterialBuilder &builder) {
  std::uint8_t source;
  stream.Read(source);

  switch (static_cast<TextureSource>(source)) {
  case TextureSource::EMBEDDED: {
    image::Image2DRGB8 image;
    ReadEmbeddedTexture(image, stream);
    builder.SetNormal(std::move(image));

    break;
  }
  default:
    throw Exception("Other source not supported yet.");
  }
}

void ReadOcclusion(utilities::BinaryInputStream &stream, graphics::MaterialBuilder &builder) {
  std::uint8_t source;
  stream.Read(source);

  switch (static_cast<TextureSource>(source)) {
  case TextureSource::EMBEDDED: {
    image::Image2DR8 image;
    ReadEmbeddedTexture(image, stream);
    builder.SetOcclusion(std::move(image));

    break;
  }
  default:
    throw Exception("Other source not supported yet.");
  }
}

void ReadMaterialChunk(
    utilities::BinaryInputStream &stream,
    const std::uint16_t version,
    graphics::MaterialBuilder &material_builder) {
  if (1 != version) {
    throw Exception("wrong material chunk version.");
  }

  ReadAlbedo(stream, material_builder);
  ReadRoughnessMetallic(stream, material_builder);
  ReadEmissive(stream, material_builder);
  ReadNormal(stream, material_builder);
  ReadOcclusion(stream, material_builder);
}

[[nodiscard]] bounding_volume::Sphere
ReadSphereBoundingVolumeChunk(utilities::BinaryInputStream &stream, const std::uint16_t version) {
  if (1 != version) {
    throw Exception("wrong bounding sphere chunk version.");
  }

  math::vec3f center;
  stream.Read(reinterpret_cast<std::byte *>(center.data()), center.BytesSize());

  float radius;
  stream.Read(radius);

  return bounding_volume::Sphere{center, radius};
}

} // namespace

asset::Asset Import(const std::filesystem::path &path, const webgpu::Device &device) {
  try {
    utilities::BinaryInputStream stream(path);

    UUIDv4 uuid;
    stream.Read(uuid.data(), uuid.size());

    if (uuid != UUID) {
      throw Exception("Not a rm file.");
    }

    std::uint16_t file_version;
    stream.Read(file_version);

    if (file_version != VERSION) {
      throw Exception("Wrong version.");
    }

    graphics::VertexBufferBuilder vertex_buffer_builder;
    graphics::IndexBufferBuilder index_buffer_builder;
    graphics::MaterialBuilder material_builder;
    std::unique_ptr<bounding_volume::Sphere> sphere;
    WGPUPrimitiveTopology topology = WGPUPrimitiveTopology_Undefined;
    std::uint32_t index_count = 0;

    bool done = false;

    while (!done && stream.stream()) {
      std::uint16_t type;
      stream.Read(type);

      std::uint16_t version;
      stream.Read(version);

      std::uint64_t chunk_size;
      stream.Read(chunk_size);

      switch (static_cast<ChunkType>(type)) {
      case ChunkType::VERTEX_BUFFER:
        ReadVertexBufferChunk(stream, vertex_buffer_builder, topology, version);
        break;

      case ChunkType::VERTEX_BUFFER_LAYOUT:
        ReadVertexBufferLayoutChunk(stream, vertex_buffer_builder, version);
        break;

      case ChunkType::INDEX_BUFFER:
        ReadIndexBufferChunk(stream, index_buffer_builder, index_count, version);
        break;

      case ChunkType::MATERIAL:
        ReadMaterialChunk(stream, version, material_builder);
        break;

      case ChunkType::SPHERE_BOUNDING_VOLUME:
        sphere = std::make_unique<bounding_volume::Sphere>(
            ReadSphereBoundingVolumeChunk(stream, version));
        break;

      case ChunkType::END:
        done = true;
        break;

      default:
        stream.stream().seekg(chunk_size, std::ifstream::cur);
        break;
      }
    }

    return asset::Asset{
        vertex_buffer_builder.Build(device),
        index_buffer_builder.Build(device),
        material_builder.Build(device),
        std::move(*sphere),
        topology,
        index_count};
  } catch (const std::ofstream::failure &failure) {
    throw Exception("Failed to read: " + path.generic_string() + " :" + failure.what());
  }
}

} // namespace rigel::rm
