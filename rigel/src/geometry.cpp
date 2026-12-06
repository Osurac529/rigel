#include "rigel/geometry/geometry.hpp"

#include <unordered_set>

#include "rigel/exception.hpp"

namespace rigel::geometry {

namespace {

class TriangleIndicesVisitor {
public:
  explicit TriangleIndicesVisitor(
      const std::function<void(std::uint32_t, std::uint32_t, std::uint32_t)> &function)
      : const_function_(&function) {}

  explicit TriangleIndicesVisitor(
      const std::function<void(std::uint32_t &, std::uint32_t &, std::uint32_t &)> &function)
      : function_(&function) {}

  void operator()(std::monostate) {}

  template <typename T> void operator()(const std::vector<T> &indices) const {
    for (std::size_t i = 0; i < indices.size(); i += 3) {
      (*const_function_)(indices[i], indices[i + 1], indices[i + 2]);
    }
  }

  void operator()(std::vector<std::uint32_t> &indices) {
    for (std::size_t i = 0; i < indices.size(); i += 3) {
      (*function_)(indices[i], indices[i + 1], indices[i + 2]);
    }
  }

  void operator()(std::vector<std::uint16_t> &indices) {
    for (std::size_t i = 0; i < indices.size(); i += 3) {
      std::uint32_t index_a = indices[i];
      std::uint32_t index_b = indices[i + 1];
      std::uint32_t index_c = indices[i + 2];

      (*function_)(index_a, index_b, index_c);

      indices[i] = static_cast<std::uint16_t>(index_a);
      indices[i + 1] = static_cast<std::uint16_t>(index_b);
      indices[i + 2] = static_cast<std::uint16_t>(index_c);
    }
  }

private:
  const std::function<void(std::uint32_t, std::uint32_t, std::uint32_t)> *const_function_ = nullptr;
  const std::function<void(std::uint32_t &, std::uint32_t &, std::uint32_t &)> *function_ = nullptr;
};

class AttributeVisitor {
public:
  explicit AttributeVisitor(const std::function<void(std::uint32_t, const math::vec2f &)> &function)
      : const_function_vec2f_(&function) {}

  explicit AttributeVisitor(const std::function<void(std::uint32_t, const math::vec3f &)> &function)
      : const_function_vec3f_(&function) {}

  explicit AttributeVisitor(const std::function<void(std::uint32_t, const math::vec4f &)> &function)
      : const_function_vec4f_(&function) {}

  explicit AttributeVisitor(const std::function<void(std::uint32_t, math::vec2f &)> &function)
      : function_vec2f_(&function) {}

  explicit AttributeVisitor(const std::function<void(std::uint32_t, math::vec3f &)> &function)
      : function_vec3f_(&function) {}

  explicit AttributeVisitor(const std::function<void(std::uint32_t, math::vec4f &)> &function)
      : function_vec4f_(&function) {}

  void operator()(std::monostate) {}

  void operator()(std::vector<math::vec2f> &attribute_vector) const {
    const auto size = static_cast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      (*function_vec2f_)(i, attribute_vector[i]);
    }
  }

  void operator()(std::vector<math::vec3f> &attribute_vector) const {
    const auto size = static_cast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      (*function_vec3f_)(i, attribute_vector[i]);
    }
  }

  void operator()(std::vector<math::vec4f> &attribute_vector) const {
    const auto size = static_cast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      (*function_vec4f_)(i, attribute_vector[i]);
    }
  }

  void operator()(const std::vector<math::vec2f> &attribute_vector) const {
    const auto size = static_cast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      (*const_function_vec2f_)(i, attribute_vector[i]);
    }
  }

  void operator()(const std::vector<math::vec3f> &attribute_vector) const {
    const auto size = static_cast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      (*const_function_vec3f_)(i, attribute_vector[i]);
    }
  }

  void operator()(const std::vector<math::vec4f> &attribute_vector) const {
    const auto size = static_cast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      (*const_function_vec4f_)(i, attribute_vector[i]);
    }
  }

private:
  const std::function<void(std::uint32_t, const math::vec2f &)> *const_function_vec2f_ = nullptr;
  const std::function<void(std::uint32_t, const math::vec3f &)> *const_function_vec3f_ = nullptr;
  const std::function<void(std::uint32_t, const math::vec4f &)> *const_function_vec4f_ = nullptr;
  const std::function<void(std::uint32_t, math::vec2f &)> *function_vec2f_ = nullptr;
  const std::function<void(std::uint32_t, math::vec3f &)> *function_vec3f_ = nullptr;
  const std::function<void(std::uint32_t, math::vec4f &)> *function_vec4f_ = nullptr;
};

class SizeVisitor {
public:
  void operator()(std::monostate) {}

  template <typename T> void operator()(const std::vector<T> &attribute) {
    size_ = static_cast<std::uint32_t>(attribute.size());
  }

  std::uint32_t size() const { return size_; }

private:
  std::uint32_t size_ = 0;
};

std::uint32_t GetSize(const AttributeVector &attribute) {
  SizeVisitor size_visitor;
  std::visit(size_visitor, attribute);

  return size_visitor.size();
}

std::uint32_t GetSize(const Indices &indices) {
  SizeVisitor size_visitor;
  std::visit(size_visitor, indices);

  return size_visitor.size();
}

class IndicesValidator {
public:
  explicit IndicesValidator(const std::uint32_t vertex_count, const Topology topology)
      : vertex_count_(vertex_count), topology_(topology) {}

  void operator()(std::monostate) {}

  template <typename T> void operator()(const std::vector<T> &indices) const {
    for (const auto index : indices) {
      if (index >= vertex_count_) {
        throw Exception("Index out of bounds.");
      }
    }

    if (Topology::TRIANGLE_LIST == topology_) {
      for (std::size_t i = 0; i < indices.size(); i += 3) {
        if (indices[i] == indices[i + 1] || indices[i] == indices[i + 2] ||
            indices[i + 1] == indices[i + 2]) {
          throw Exception("Degenerate by indices.");
        }
      }
    } else if (Topology::LINE_LIST == topology_) {
      for (std::size_t i = 0; i < indices.size(); i += 2) {
        if (indices[i] == indices[i + 1]) {
          throw Exception("Degenerate by indices.");
        }
      }
    }
  }

private:
  std::uint32_t vertex_count_;
  Topology topology_;
};

class Reserver {
public:
  explicit Reserver(
      const AttributeID attribute_id,
      std::unordered_map<AttributeID, AttributeVector> &attributes,
      const std::size_t size)
      : attribute_id_(attribute_id), attributes_(attributes), size_(size) {}

  void operator()(std::monostate) {}

  template <typename T> void operator()(const T &) {
    std::get<std::vector<T>>(attributes_[attribute_id_]).reserve(size_);
  }

private:
  AttributeID attribute_id_;
  std::unordered_map<AttributeID, AttributeVector> &attributes_;
  std::size_t size_;
};

class Resizer {
public:
  explicit Resizer(
      const AttributeID attribute_id,
      std::unordered_map<AttributeID, AttributeVector> &attributes,
      const std::size_t size)
      : attribute_id_(attribute_id), attributes_(attributes), size_(size) {}

  void operator()(std::monostate) {}

  template <typename T> void operator()(const T &) {
    if (!attributes_.contains(attribute_id_)) {
      attributes_[attribute_id_] = std::vector<T>(size_);

      return;
    }

    std::get<std::vector<T>>(attributes_[attribute_id_]).resize(size_);
  }

private:
  AttributeID attribute_id_;
  std::unordered_map<AttributeID, AttributeVector> &attributes_;
  std::size_t size_;
};

template <typename T>
void SetAttribute(
    std::unordered_map<AttributeID, AttributeVector> &attributes,
    const AttributeID attribute_id,
    const std::uint32_t index,
    const T &attribute) {
  auto iter = attributes.find(attribute_id);

  if (attributes.end() == iter) {
    iter = attributes.emplace(attribute_id, std::vector<T>(index + 1)).first;
  }

  auto &buffer = std::get<std::vector<T>>(iter->second);

  if (buffer.size() <= index) {
    buffer.resize(index + 1);
  }

  buffer[index] = attribute;
}

} // namespace

Geometry::Geometry(const Topology topology) : topology_(topology) {}

void Geometry::Set(const AttributeID attribute_id, std::vector<math::vec2f> &&attribute) {
  attributes_[attribute_id] = std::move(attribute);
}

void Geometry::Set(
    const AttributeID attribute_id,
    const std::uint32_t index,
    const math::vec2f &attribute) {
  SetAttribute(attributes_, attribute_id, index, attribute);
}

void Geometry::Set(const AttributeID attribute_id, std::vector<math::vec3f> &&attribute) {
  attributes_[attribute_id] = std::move(attribute);
}

void Geometry::Set(
    const AttributeID attribute_id,
    const std::uint32_t index,
    const math::vec3f &attribute) {
  SetAttribute(attributes_, attribute_id, index, attribute);
}

void Geometry::Set(const AttributeID attribute_id, std::vector<math::vec4f> &&attribute) {
  attributes_[attribute_id] = std::move(attribute);
}

void Geometry::Set(
    const AttributeID attribute_id,
    const std::uint32_t index,
    const math::vec4f &attribute) {
  SetAttribute(attributes_, attribute_id, index, attribute);
}

void Geometry::Reserve(
    const std::unordered_map<AttributeID, Attribute> &attributes,
    const std::size_t size) {
  for (const auto &[attribute_id, attribute] : attributes) {
    std::visit(Reserver(attribute_id, attributes_, size), attribute);
  }
}

void Geometry::Resize(
    const std::unordered_map<AttributeID, Attribute> &attributes,
    const std::size_t size) {
  for (const auto &[attribute_id, attribute] : attributes) {
    std::visit(Resizer(attribute_id, attributes_, size), attribute);
  }
}

void Geometry::SetIndices(std::vector<std::uint16_t> &&indices) {
  indices_ = std::move(indices);
}

void Geometry::SetIndices(const std::vector<std::uint16_t> &indices) {
  indices_ = indices;
}

void Geometry::SetIndices(std::vector<std::uint32_t> &&indices) {
  indices_ = std::move(indices);
}

void Geometry::SetIndices(const std::vector<std::uint32_t> &indices) {
  indices_ = indices;
}

const AttributeVector &Geometry::GetAttribute(const AttributeID attribute_id) const {
  return attributes_.at(attribute_id);
}

std::vector<AttributeID> Geometry::GetAttributeIDs() const {
  std::vector<AttributeID> attribute_ids;
  attribute_ids.reserve(attributes_.size());

  for (const auto &[attribute_id, ignore] : attributes_) {
    attribute_ids.push_back(attribute_id);
  }

  return attribute_ids;
}

std::uint32_t Geometry::GetVertexCount() const {
  if (!attributes_.empty()) {
    return GetSize(attributes_.begin()->second);
  }

  return 0;
}

std::uint32_t Geometry::GetAttributeCount() const {
  return static_cast<std::uint32_t>(attributes_.size());
}

std::uint32_t Geometry::GetPrimitiveCount() const {
  return GetIndexCount() / 3;
}

std::uint32_t Geometry::GetIndexCount() const {
  return GetSize(indices_);
}

void Geometry::Validate() const {
  if (attributes_.empty()) {
    throw Exception("Attributes are missing.");
  }

  if (Topology::UNKNOWN == topology_) {
    throw Exception("Topology unknown.");
  }

  // empty indices could be allowed for non indexed meshes
  if (Topology::TRIANGLE_LIST == topology_ && 0 != GetIndexCount() % 3) {
    throw Exception("Indices size is not a multiple of three.");
  }

  if (Topology::LINE_LIST == topology_ && 0 != GetIndexCount() % 2) {
    throw Exception("Indices size is not a multiple of three.");
  }

  std::visit(IndicesValidator(GetVertexCount(), topology_), indices_);

  // todo: unit length normals/tangents
  // todo: normals/tangents orthogonal

  std::unordered_set<std::uint32_t> sizes;

  for (const auto &[ignore, attribute] : attributes_) {
    sizes.emplace(GetSize(attribute));
  }

  if (1 != sizes.size()) {
    throw Exception("Attribute sizes mismatch, at least one attribute is a different size.");
  }

  if (0 == *sizes.begin()) {
    throw Exception("Attributes are empty.");
  }
}

const Indices &Geometry::indices() const {
  return indices_;
}

void Geometry::VisitTriangleIndices(
    const std::function<void(std::uint32_t, std::uint32_t, std::uint32_t)> &function) const {
  if (Topology::TRIANGLE_LIST != topology_) {
    throw Exception("Not a triangle topology.");
  }

  std::visit(TriangleIndicesVisitor(function), indices_);
}

void Geometry::VisitTriangleIndices(
    const std::function<void(std::uint32_t &, std::uint32_t &, std::uint32_t &)> &function) {
  if (Topology::TRIANGLE_LIST != topology_) {
    throw Exception("Not a triangle topology.");
  }

  std::visit(TriangleIndicesVisitor(function), indices_);
}

void Geometry::VisitAttribute(
    const AttributeID attribute_id,
    const std::function<void(std::uint32_t, const math::vec2f &)> &function) const {
  const auto iter = attributes_.find(attribute_id);

  if (attributes_.end() == iter) {
    return;
  }

  std::visit(AttributeVisitor(function), iter->second);
}

void Geometry::VisitAttribute(
    const AttributeID attribute_id,
    const std::function<void(std::uint32_t, math::vec2f &)> &function) {
  const auto iter = attributes_.find(attribute_id);

  if (attributes_.end() == iter) {
    return;
  }

  std::visit(AttributeVisitor(function), iter->second);
}

void Geometry::VisitAttribute(
    const AttributeID attribute_id,
    const std::function<void(std::uint32_t, const math::vec3f &)> &function) const {
  const auto iter = attributes_.find(attribute_id);

  if (attributes_.end() == iter) {
    return;
  }

  std::visit(AttributeVisitor(function), iter->second);
}

void Geometry::VisitAttribute(
    const AttributeID attribute_id,
    const std::function<void(std::uint32_t, math::vec3f &)> &function) {
  const auto iter = attributes_.find(attribute_id);

  if (attributes_.end() == iter) {
    return;
  }

  std::visit(AttributeVisitor(function), iter->second);
}

void Geometry::VisitAttribute(
    const AttributeID attribute_id,
    const std::function<void(std::uint32_t, const math::vec4f &)> &function) const {
  const auto iter = attributes_.find(attribute_id);

  if (attributes_.end() == iter) {
    return;
  }

  std::visit(AttributeVisitor(function), iter->second);
}

void Geometry::VisitAttribute(
    const AttributeID attribute_id,
    const std::function<void(std::uint32_t, math::vec4f &)> &function) {
  const auto iter = attributes_.find(attribute_id);

  if (attributes_.end() == iter) {
    return;
  }

  std::visit(AttributeVisitor(function), iter->second);
}

bool Geometry::HasAttribute(const AttributeID attribute_id) const {
  return attributes_.contains(attribute_id);
}

bool Geometry::HasIndices() const {
  return !indices_.valueless_by_exception();
}

Topology Geometry::topology() const {
  return topology_;
}

} // namespace rigel::geometry
