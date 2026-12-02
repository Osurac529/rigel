#include "rigel/geometry/pipeline.hpp"

#include "rigel/geometry/operator.hpp"

namespace rigel::geometry {

Pipeline &Pipeline::Register(std::unique_ptr<Operator> &&pipeline_operator) {
  operators_.push_back(std::move(pipeline_operator));

  return *this;
}

bool Pipeline::Run(Geometry &geometry) const {
  for (const auto &pipeline_operator : operators_) {
    if (!pipeline_operator->operator()(geometry)) {
      return false;
    }
  }

  return true;
}

} // namespace rigel::geometry
