#include "rigel/animation/channel.hpp"

#include "rigel/exception.hpp"

namespace rigel::animation {

Channel::Channel(
    std::shared_ptr<scene_graph::Transform> transform,
    const AnimationProperty property,
    const InterpolationMode mode,
    std::vector<AnimationFrame> frames,
    const float min_time_stamp,
    const float max_time_stamp)
    : transform_(std::move(transform)), property_(property), mode_(mode),
      frames_(std::move(frames)), min_time_stamp_(min_time_stamp), max_time_stamp_(max_time_stamp) {
}

void Channel::Interpolate(const float time) {
  if (time < min_time_stamp_ || time > max_time_stamp_) {
    // nothing to do for this channel
    return;
  }

  const std::size_t size = frames_.size();
  float previous_time = -1;
  std::size_t previous_index = 0;
  float next_time = -1;
  std::size_t next_index = 0;

  for (std::size_t i = 0; i < size; ++i) {
    const AnimationFrame &frame = frames_[i];

    if (frame.time_stamp <= time) {
      previous_time = frame.time_stamp;
      previous_index = i;
    } else {
      next_time = frame.time_stamp;
      next_index = i;
      break;
    }
  }

  if (-1 == previous_time || -1 == next_time) {
    throw Exception("could not find frame");
  }

  switch (property_) {
  case AnimationProperty::TRANSLATION: {
    InterpolateTranslation(time, previous_time, previous_index, next_time, next_index);

    break;
  }

  case AnimationProperty::SCALE: {
    InterpolateScale(time, previous_time, previous_index, next_time, next_index);

    break;
  }

  case AnimationProperty::ROTATION: {
    InterpolateRotation(time, previous_time, previous_index, next_time, next_index);

    break;
  }

  default:
    throw rigel::Exception("Unsupported animation property.");
  }
}

float Channel::min_time_stamp() const {
  return min_time_stamp_;
}

float Channel::max_time_stamp() const {
  return max_time_stamp_;
}

void Channel::InterpolateTranslation(
    const float time,
    const float previous_time,
    const std::size_t previous_index,
    const float next_time,
    const std::size_t next_index) {
  switch (mode_) {
  case InterpolationMode::STEP: {
    transform_->translation(std::get<math::vec3f>(frames_[previous_index].property));
    break;
  }

  case InterpolationMode::LINEAR: {
    const float alpha = (time - previous_time) / (next_time - previous_time);
    const math::vec3f &previous = std::get<math::vec3f>(frames_[previous_index].property);

    transform_->translation(
        previous + alpha * (std::get<math::vec3f>(frames_[next_index].property) - previous));

    break;
  }

  case InterpolationMode::CUBIC_SPLINE: {
    throw Exception("translation cubic spline interpolation not supported");
    break;
  }

  default:
    throw Exception("Unknown interpolation mode.");
  }
}

void Channel::InterpolateRotation(
    const float time,
    const float previous_time,
    const std::size_t previous_index,
    const float next_time,
    const std::size_t next_index) {
  switch (mode_) {
  case InterpolationMode::STEP: {
    transform_->rotation(std::get<math::quaternionf>(frames_[previous_index].property));
    break;
  }

  case InterpolationMode::LINEAR: {
    const float alpha = (time - previous_time) / (next_time - previous_time);
    const math::quaternionf &previous =
        std::get<math::quaternionf>(frames_[previous_index].property);

    transform_->rotation(
        previous.Slerp(std::get<math::quaternionf>(frames_[next_index].property), alpha));

    break;
  }

  case InterpolationMode::CUBIC_SPLINE: {
    throw Exception("rotation cubic spline interpolation not supported");
    break;
  }

  default:
    throw Exception("Unknown interpolation mode.");
  }
}

void Channel::InterpolateScale(
    const float time,
    const float previous_time,
    const std::size_t previous_index,
    const float next_time,
    const std::size_t next_index) {
  switch (mode_) {
  case InterpolationMode::STEP: {
    transform_->scale(std::get<math::vec3f>(frames_[previous_index].property));
    break;
  }

  case InterpolationMode::LINEAR: {
    const float alpha = (time - previous_time) / (next_time - previous_time);
    const math::vec3f &previous = std::get<math::vec3f>(frames_[previous_index].property);

    transform_->scale(
        previous + alpha * (std::get<math::vec3f>(frames_[next_index].property) - previous));

    break;
  }

  case InterpolationMode::CUBIC_SPLINE: {
    throw Exception("scale cubic spline interpolation not supported");
    break;
  }

  default:
    throw Exception("Unknown interpolation mode.");
  }
}

} // namespace rigel::animation
