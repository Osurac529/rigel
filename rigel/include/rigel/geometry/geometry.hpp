#pragma once

#include <cstdint>
#include <unordered_map>
#include <variant>
#include <vector>

#include "rigel/geometry/attribute.hpp"
#include "rigel/geometry/attribute_id.hpp"
#include "rigel/geometry/topology.hpp"
#include "rigel/math/math.hpp"

namespace rigel::geometry {

using Indices =
    std::variant<std::monostate, std::vector<std::uint16_t>, std::vector<std::uint32_t>>;

class Geometry {
public:
  Geometry() = default;

  explicit Geometry(Topology topology);

  void Set(AttributeID attribute_id, std::vector<math::vec2f> &&attribute);

  void Set(AttributeID attribute_id, std::uint32_t index, const math::vec2f &attribute);

  template <typename T>
  [[nodiscard]] const T &Get(const AttributeID attribute_id, const std::uint32_t index) const {
    return std::get<std::vector<T>>(attributes_.find(attribute_id)->second)[index];
  }

  void Set(AttributeID attribute_id, std::vector<math::vec3f> &&attribute);

  void Set(AttributeID attribute_id, std::uint32_t index, const math::vec3f &attribute);

  void Set(AttributeID attribute_id, std::vector<math::vec4f> &&attribute);

  void Set(AttributeID attribute_id, std::uint32_t index, const math::vec4f &attribute);

  [[nodiscard]] const AttributeVector &GetAttribute(AttributeID attribute_id) const;

  void Reserve(const std::unordered_map<AttributeID, Attribute> &attributes, std::size_t size);

  void Resize(const std::unordered_map<AttributeID, Attribute> &attributes, std::size_t size);

  void SetIndices(std::vector<std::uint16_t> &&indices);

  void SetIndices(const std::vector<std::uint16_t> &indices);

  void SetIndices(std::vector<std::uint32_t> &&indices);

  void SetIndices(const std::vector<std::uint32_t> &indices);

  [[nodiscard]] std::vector<AttributeID> GetAttributeIDs() const;

  [[nodiscard]] std::uint32_t GetAttributeCount() const;

  [[nodiscard]] std::uint32_t GetVertexCount() const;

  [[nodiscard]] std::uint32_t GetPrimitiveCount() const;

  [[nodiscard]] std::uint32_t GetIndexCount() const;

  [[nodiscard]] bool HasAttribute(AttributeID atribute_id) const;

  [[nodiscard]] bool HasIndices() const;

  template <typename T> [[nodiscard]] bool IsAttributeType(const AttributeID attribute_id) const {
    const auto iter = attributes_.find(attribute_id);

    if (attributes_.end() == iter) {
      return false;
    }

    return std::holds_alternative<std::vector<T>>(iter->second);
  }

  void VisitTriangleIndices(
      const std::function<void(std::uint32_t, std::uint32_t, std::uint32_t)> &function) const;

  void VisitTriangleIndices(
      const std::function<void(std::uint32_t &, std::uint32_t &, std::uint32_t &)> &function);

  void VisitAttribute(
      AttributeID attribute_id,
      const std::function<void(std::uint32_t, const math::vec2f &)> &function) const;

  void VisitAttribute(
      AttributeID attribute_id,
      const std::function<void(std::uint32_t, math::vec2f &)> &function);

  void VisitAttribute(
      AttributeID attribute_id,
      const std::function<void(std::uint32_t, const math::vec3f &)> &function) const;

  void VisitAttribute(
      AttributeID attribute_id,
      const std::function<void(std::uint32_t, math::vec3f &)> &function);

  void VisitAttribute(
      AttributeID attribute_id,
      const std::function<void(std::uint32_t, const math::vec4f &)> &function) const;

  void VisitAttribute(
      AttributeID attribute_id,
      const std::function<void(std::uint32_t, math::vec4f &)> &function);

  void VisitAttribute(AttributeID attribute_id, const std::function<void(math::vec4f &)> &function);

  void Validate() const;

  [[nodiscard]] bool IsManifold() const;

  [[nodiscard]] const Indices &indices() const;

  [[nodiscard]] Topology topology() const;

private:
  std::unordered_map<AttributeID, AttributeVector> attributes_;
  Indices indices_;
  Topology topology_ = Topology::UNKNOWN;
};

} // namespace rigel::geometry
