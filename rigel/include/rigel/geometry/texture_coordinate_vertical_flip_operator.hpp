#pragma once

#include "rigel/geometry/operator.hpp"

namespace rigel::geometry {

class Geometry;

class TextureCoordinateVerticalFlipOperator : public Operator {
public:
  bool operator()(Geometry &geometry) override;
};

} // namespace rigel::geometry
