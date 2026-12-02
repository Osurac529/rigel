#pragma once

#include "rigel/geometry/operator.hpp"

namespace rigel::geometry {

class Geometry;

class ComputeTangentsOperator : public Operator {
public:
  bool operator()(Geometry &geometry) override;
};

} // namespace rigel::geometry
