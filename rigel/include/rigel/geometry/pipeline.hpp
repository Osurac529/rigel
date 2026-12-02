#pragma once

#include <memory>
#include <vector>

namespace rigel::geometry {

class Operator;
class Geometry;

class Pipeline {
public:
  Pipeline &Register(std::unique_ptr<Operator> &&pipeline_operator);

  [[nodiscard]] bool Run(Geometry &geometry) const;

private:
  std::vector<std::unique_ptr<Operator>> operators_;
};

} // namespace rigel::geometry
