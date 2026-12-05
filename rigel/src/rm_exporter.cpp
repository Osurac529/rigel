#include "rm_exporter.hpp"

#include <fstream>

#include "rigel/bounding_volume/sphere.hpp"
#include "rigel/exception.hpp"
#include "rigel/geometry/geometry.hpp"
#include "rigel/graphics/index_buffer_builder.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/graphics/vertex_buffer_builder.hpp"
#include "rigel/utilities/binary_output_stream.hpp"
#include "rm_common.hpp"

namespace rigel::rm {

namespace {

[[nodiscard]] WGPUPrimitiveTopology ToToplogy(const geometry::Topology topology) {
  switch (topology) {
  case geometry::Topology::LINE_LIST:
    return WGPUPrimitiveTopology_LineList;
  case geometry::Topology::LINE_STRIP:
    return WGPUPrimitiveTopology_LineStrip;
  case geometry::Topology::POINT_LIST:
    return WGPUPrimitiveTopology_PointList;
  case geometry::Topology::TRIANGLE_LIST:
    return WGPUPrimitiveTopology_TriangleList;
  case geometry::Topology::TRIANGLE_STRIP:
    return WGPUPrimitiveTopology_TriangleStrip;
  }

  throw Exception("Unknown topology.");
}

void WriteChunk(
    utilities::BinaryOutputStream &stream,
    const ChunkType type,
    const std::uint16_t version,
    const std::function<void(utilities::BinaryOutputStream &)> &function) {
  stream.Write(static_cast<std::uint16_t>(type));
  stream.Write(version);

  std::uint64_t chunk_size = 0;
  const std::ofstream::pos_type chunk_size_position = stream.stream().tellp();
  stream.Write(chunk_size);

  function(stream);

  const std::ofstream::pos_type current_position = stream.stream().tellp();
  chunk_size = current_position - chunk_size_position - sizeof(chunk_size);
  stream.stream().seekp(chunk_size_position);
  stream.Write(chunk_size);
  stream.stream().seekp(current_position);
}

void WriteVertexBufferChunk(
    utilities::BinaryOutputStream &stream,
    const graphics::CPUVertexBuffer &vertex_buffer,
    const geometry::Topology topology) {
  WriteChunk(
      stream, ChunkType::VERTEX_BUFFER, 1,
      [&vertex_buffer, topology](utilities::BinaryOutputStream &stream) {
        stream.Write(*vertex_buffer.buffer);
        stream.Write(ToToplogy(topology));
      });
}

void WriteVertexBufferLayoutChunk(
    utilities::BinaryOutputStream &stream,
    graphics::CPUVertexBuffer &vertex_buffer) {
  WriteChunk(
      stream, ChunkType::VERTEX_BUFFER_LAYOUT, 1,
      [&vertex_buffer](utilities::BinaryOutputStream &stream) {
        const WGPUVertexBufferLayout &layout = vertex_buffer.layout.Get();

        stream.Write(layout.stepMode).Write(layout.arrayStride).Write(layout.attributeCount);

        for (std::size_t i = 0; i < layout.attributeCount; ++i) {
          const WGPUVertexAttribute &vertex_attribute = layout.attributes[i];

          stream.Write(vertex_attribute.format)
              .Write(vertex_attribute.offset)
              .Write(vertex_attribute.shaderLocation);
        }
      });
}

void WriteVertexBufferAndLayoutChunks(
    utilities::BinaryOutputStream &stream,
    const geometry::Geometry &geometry) {
  graphics::CPUVertexBuffer vertex_buffer = graphics::VertexBufferBuilder().Add(geometry).Build();

  WriteVertexBufferChunk(stream, vertex_buffer, geometry.topology());

  WriteVertexBufferLayoutChunk(stream, vertex_buffer);
}

void WriteIndexBufferChunk(
    utilities::BinaryOutputStream &stream,
    const geometry::Geometry &geometry) {
  if (!geometry.HasIndices()) {
    return;
  }

  WriteChunk(
      stream, ChunkType::INDEX_BUFFER, 1, [&geometry](utilities::BinaryOutputStream &stream) {
        const graphics::CPUIndexBuffer index_buffer =
            graphics::IndexBufferBuilder().Add(geometry).Build();

        stream.Write(index_buffer.format);
        stream.Write(*index_buffer.buffer);
        stream.Write(geometry.GetIndexCount());
      });
}

void WriteSphereBoundingVolumeChunk(
    utilities::BinaryOutputStream &stream,
    const geometry::Geometry &geometry) {
  WriteChunk(
      stream, ChunkType::SPHERE_BOUNDING_VOLUME, 1,
      [&geometry](utilities::BinaryOutputStream &stream) {
        const bounding_volume::Sphere sphere(geometry);
        stream.Write(
            reinterpret_cast<const std::byte *>(sphere.center().data()),
            sphere.center().BytesSize());
        stream.Write(sphere.radius());
      });
}

void WriteMaterial(utilities::BinaryOutputStream &stream, const graphics::CPUMaterial &material) {
  WriteChunk(stream, ChunkType::MATERIAL, 1, [&material](utilities::BinaryOutputStream &stream) {
    stream.Write(static_cast<std::uint8_t>(TextureSource::EMBEDDED));
    stream.Write(material.albedo().width());
    stream.Write(material.albedo().height());
    stream.Write(
        reinterpret_cast<const std::byte *>(material.albedo().data()),
        material.albedo().BytesSize());

    stream.Write(static_cast<std::uint8_t>(TextureSource::EMBEDDED));
    stream.Write(material.roughness_metallic().width());
    stream.Write(material.roughness_metallic().height());
    stream.Write(
        reinterpret_cast<const std::byte *>(material.roughness_metallic().data()),
        material.roughness_metallic().BytesSize());

    stream.Write(static_cast<std::uint8_t>(TextureSource::EMBEDDED));
    stream.Write(material.emissive().width());
    stream.Write(material.emissive().height());
    stream.Write(
        reinterpret_cast<const std::byte *>(material.emissive().data()),
        material.emissive().BytesSize());

    stream.Write(static_cast<std::uint8_t>(TextureSource::EMBEDDED));
    stream.Write(material.normal().width());
    stream.Write(material.normal().height());
    stream.Write(
        reinterpret_cast<const std::byte *>(material.normal().data()),
        material.normal().BytesSize());

    stream.Write(static_cast<std::uint8_t>(TextureSource::EMBEDDED));
    stream.Write(material.occlusion().width());
    stream.Write(material.occlusion().height());
    stream.Write(
        reinterpret_cast<const std::byte *>(material.occlusion().data()),
        material.occlusion().BytesSize());
  });
}

void WriteEnd(utilities::BinaryOutputStream &stream) {
  WriteChunk(stream, ChunkType::END, 1, [](utilities::BinaryOutputStream &) {});
}

} // namespace

void ExportRigelMesh(
    const std::filesystem::path &path,
    const geometry::Geometry &geometry,
    const graphics::CPUMaterial &material) {
  try {
    utilities::BinaryOutputStream stream(path);

    stream.stream().write(reinterpret_cast<const char *>(UUID.data()), UUID.size());

    stream.Write(VERSION);

    WriteVertexBufferAndLayoutChunks(stream, geometry);

    WriteIndexBufferChunk(stream, geometry);

    WriteSphereBoundingVolumeChunk(stream, geometry);

    WriteMaterial(stream, material);

    WriteEnd(stream);
  } catch (const std::ofstream::failure &failure) {
    throw Exception("Failed to write: " + path.generic_string() + " :" + failure.what());
  }
}

} // namespace rigel::rm
