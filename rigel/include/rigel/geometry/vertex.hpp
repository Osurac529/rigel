#pragma once

#include <functional>
#include <unordered_map>
#include <variant>

#include "rigel/geometry/attribute.hpp"
#include "rigel/geometry/attribute_id.hpp"
#include "rigel/math/math.hpp"

namespace rigel::geometry {

class Vertex {
public:
  void Set(AttributeID attribute_id, const math::vec2f &attribute);

  void Set(AttributeID attribute_id, const math::vec3f &attribute);

  void Set(AttributeID attribute_id, const math::vec4f &attribute);

  template <typename T> [[nodiscard]] T Get(const AttributeID attribute_id) const {
    return std::get<T>(attributes_.find(attribute_id)->second);
  }

  [[nodiscard]] std::vector<AttributeID> GetAttributeIDs() const;

  [[nodiscard]] std::size_t hash() const;

  [[nodiscard]] const std::unordered_map<AttributeID, Attribute> &attributes() const;

  [[nodiscard]] bool operator==(const Vertex &vertex) const;

private:
  mutable std::size_t hash_ = 0;
  std::unordered_map<AttributeID, Attribute> attributes_;
};

} // namespace rigel::geometry

namespace std {

template <> struct hash<rigel::geometry::Vertex> {
  [[nodiscard]] inline size_t operator()(const rigel::geometry::Vertex &vertex) const noexcept {
    return vertex.hash();
  }
};

} // namespace std
