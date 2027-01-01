#include "rigel/animation/animation.hpp"

#include <algorithm>

#include "rigel/exception.hpp"

namespace rigel::animation {

Animation::Animation(std::vector<Channel> &&channels) : channels_(std::move(channels)) {
  const auto iter = std::ranges::max_element(
      channels_.begin(), channels_.end(), [](const Channel &lhs, const Channel &rhs) {
        return lhs.max_time_stamp() > rhs.max_time_stamp();
      });

  if (channels_.end() == iter) {
    throw Exception("channels must not be empty");
  }

  max_time_stamp_ = iter->max_time_stamp();
}

void Animation::Update(const float delta_time) {
  if (AnimationMode::STOP == mode_) {
    time_ = 0;

    return;
  }

  time_ += delta_time;

  if (time_ >= max_time_stamp_) {
    time_ = 0;

    if (AnimationMode::ONCE == mode_) {
      mode_ = AnimationMode::STOP;

      return;
    }
  }

  for (Channel &channel : channels_) {
    channel.Interpolate(time_);
  }
}

void Animation::mode(const AnimationMode mode) {
  mode_ = mode;
}

AnimationMode Animation::mode() const {
  return mode_;
}

} // namespace rigel::animation
