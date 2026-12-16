#include "rigel/graphics/asset.hpp"

namespace rigel::graphics {

void Asset::Load(utilities::BinaryInputStream &stream) {
  stream.Read(material);
  stream.Read(vertex_index_buffer);
  stream.Read(base_vertex);
  stream.Read(first_index);
  stream.Read(index_count);
  sphere.Load(stream);
}

void Asset::Save(utilities::BinaryOutputStream &stream) const {
  stream.Write(material);
  stream.Write(vertex_index_buffer);
  stream.Write(base_vertex);
  stream.Write(first_index);
  stream.Write(index_count);
  sphere.Save(stream);
}

} // namespace rigel::graphics
