#pragma once

#include <vector>

#include "rigel/animation/animation_mode.hpp"
#include "rigel/animation/channel.hpp"

namespace rigel::animation {

class Animation {
public:
  explicit Animation(std::vector<Channel> &&channels);

  void Update(float delta_time);

  void mode(AnimationMode mode);

  [[nodiscard]] AnimationMode mode() const;

private:
  std::vector<Channel> channels_;
  AnimationMode mode_ = AnimationMode::STOP;
  float time_ = 0;
  float max_time_stamp_ = 0;
};

} // namespace rigel::animation
