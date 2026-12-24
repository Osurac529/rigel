#include "rigel/geometry/geometry_builder.hpp"

#include "rigel/geometry/geometry.hpp"

namespace rigel::geometry {

namespace {

class AttributeSetter {
public:
  explicit AttributeSetter(Geometry &mesh) : mesh_(&mesh) {}

  void Set(const AttributeID attribute_id, const std::uint32_t index) {
    attribute_id_ = attribute_id;
    index_ = index;
  }

  template <typename T> void operator()(const T &attribute) {
    mesh_->Set(attribute_id_, index_, attribute);
  }

  void operator()([[maybe_unused]] std::monostate ignored) {}

private:
  Geometry *mesh_;
  AttributeID attribute_id_ = 0;
  std::uint32_t index_ = 0;
};

} // namespace

GeometryBuilder &GeometryBuilder::Add(const Vertex &vertex) {
  const auto iter = vertex_to_index_.try_emplace(vertex, next_index_);

  if (iter.second) {
    indices_.push_back(next_index_);
    ++next_index_;
  } else {
    indices_.push_back(iter.first->second);
  }

  return *this;
}

Geometry GeometryBuilder::Build(const GeometryBuilderOptions &options) {
  if (vertex_to_index_.empty()) {
    return {};
  }

  // All vertices should have the same attributes, so get them from the first one.
  Geometry geometry(options.topology);
  geometry.Resize(vertex_to_index_.begin()->first.attributes(), vertex_to_index_.size());

  AttributeSetter attribute_setter(geometry);

  for (const auto &[vertex, index] : vertex_to_index_) {
    for (const auto &[attribute_id, attribute] : vertex.attributes()) {
      attribute_setter.Set(attribute_id, index);
      std::visit(attribute_setter, attribute);
    }
  }

  if (options.index_mode == IndexMode::FULL) {
    geometry.SetIndices(indices_);
  } else {
    bool can_use_shorts = true;

    for (const auto index : indices_) {
      if (index >= std::numeric_limits<std::uint16_t>::max()) {
        can_use_shorts = false;
        break;
      }
    }

    if (can_use_shorts) {
      std::vector<std::uint16_t> indices;
      indices.reserve(indices_.size());

      for (const auto index : indices_) {
        indices.push_back(static_cast<std::uint16_t>(index));
      }

      geometry.SetIndices(std::move(indices));
    }
  }

  return geometry;
}

} // namespace rigel::geometry
