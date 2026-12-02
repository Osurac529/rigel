#pragma once

namespace rigel::geometry {

class Geometry;

class Operator {
public:
  virtual bool operator()(Geometry &) { return false; }
};

} // namespace rigel::geometry
