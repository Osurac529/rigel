#pragma once

#include <cstdint>
#include <unordered_map>
#include <variant>
#include <vector>

#include "rigel/geometry/attribute.hpp"
#include "rigel/geometry/attribute_id.hpp"
#include "rigel/geometry/topology.hpp"
#include "rigel/math/math.hpp"
#include "rigel/utilities/numeric_cast.hpp"

namespace rigel::geometry {

using Indices =
    std::variant<std::monostate, std::vector<std::uint16_t>, std::vector<std::uint32_t>>;

class Geometry {
public:
  Geometry() = default;

  explicit Geometry(Topology topology);

  template <typename T> void Set(const AttributeID attribute_id, std::vector<T> &&attribute) {
    attributes_[attribute_id] = std::move(attribute);
  }

  template <typename T>
  void Set(const AttributeID attribute_id, const std::uint32_t index, const T &attribute) {
    auto iter = attributes_.find(attribute_id);

    if (attributes_.end() == iter) {
      iter = attributes_.emplace(attribute_id, std::vector<T>(index + 1)).first;
    }

    auto &buffer = std::get<std::vector<T>>(iter->second);

    if (buffer.size() <= index) {
      buffer.resize(index + 1);
    }

    buffer[index] = attribute;
  }

  template <typename T>
  [[nodiscard]] const T &Get(const AttributeID attribute_id, const std::uint32_t index) const {
    return std::get<std::vector<T>>(attributes_.find(attribute_id)->second)[index];
  }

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

  [[nodiscard]] bool HasAttribute(AttributeID attribute_id) const;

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

  template <typename T>
  void VisitAttribute(
      const AttributeID attribute_id,
      const std::function<void(std::uint32_t, const T &)> &function) const {
    const auto iter = attributes_.find(attribute_id);

    if (attributes_.end() == iter || !std::holds_alternative<std::vector<T>>(iter->second)) {
      return;
    }

    const auto &attribute_vector = std::get<std::vector<T>>(iter->second);
    const auto size = utilities::NumericCast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      function(i, attribute_vector[i]);
    }
  }

  template <typename T>
  void VisitAttribute(
      const AttributeID attribute_id,
      const std::function<void(const T &)> &function) const {
    const auto iter = attributes_.find(attribute_id);

    if (attributes_.end() == iter || !std::holds_alternative<std::vector<T>>(iter->second)) {
      return;
    }

    const auto &attribute_vector = std::get<std::vector<T>>(iter->second);

    for (const T &attribute : attribute_vector) {
      function(attribute);
    }
  }

  template <typename T>
  void VisitAttribute(
      const AttributeID attribute_id,
      const std::function<void(std::uint32_t, T &)> &function) {
    const auto iter = attributes_.find(attribute_id);

    if (attributes_.end() == iter || !std::holds_alternative<std::vector<T>>(iter->second)) {
      return;
    }

    auto &attribute_vector = std::get<std::vector<T>>(iter->second);
    const auto size = utilities::NumericCast<std::uint32_t>(attribute_vector.size());

    for (std::uint32_t i = 0; i < size; ++i) {
      function(i, attribute_vector[i]);
    }
  }

  template <typename T>
  void VisitAttribute(const AttributeID attribute_id, const std::function<void(T &)> &function) {
    const auto iter = attributes_.find(attribute_id);

    if (attributes_.end() == iter || !std::holds_alternative<std::vector<T>>(iter->second)) {
      return;
    }

    auto &attribute_vector = std::get<std::vector<T>>(iter->second);

    for (T &attribute : attribute_vector) {
      function(attribute);
    }
  }

  void Validate() const;

  [[nodiscard]] const Indices &indices() const;

  [[nodiscard]] Topology topology() const;

private:
  std::unordered_map<AttributeID, AttributeVector> attributes_;
  Indices indices_;
  Topology topology_ = Topology::UNKNOWN;
};

} // namespace rigel::geometry
