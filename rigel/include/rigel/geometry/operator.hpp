#pragma once

namespace rigel::geometry {

class Geometry;

class Operator {
public:
  Operator() = default;
  Operator(const Operator &) = default;
  Operator(Operator &&) = default;
  Operator &operator=(const Operator &) = default;
  Operator &operator=(Operator &&) = default;

  virtual ~Operator() = default;

  virtual bool operator()([[maybe_unused]] Geometry &geometry) { return false; }
};

} // namespace rigel::geometry
