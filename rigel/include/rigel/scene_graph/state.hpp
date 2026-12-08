#pragma once

#include "rigel/math/mat4x4.hpp"

namespace rigel::scene_graph {

struct State {
  math::mat4x4f matrix;

  // something to hold references to renderables (by id or something), grouped by pipeline, material, etc for drawing later
};

} // namespace rigel::scene_graph
