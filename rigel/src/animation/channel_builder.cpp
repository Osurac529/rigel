#include "rigel/animation/channel_builder.hpp"

#include "rigel/exception.hpp"

namespace rigel::animation {

ChannelBuilder &ChannelBuilder::SetTransform(std::shared_ptr<scene_graph::Transform> transform) {
  transform_ = std::move(transform);

  return *this;
}

ChannelBuilder &ChannelBuilder::SetAnimationProperty(const AnimationProperty property) {
  property_ = property;
  property_set_ = true;

  return *this;
}

ChannelBuilder &ChannelBuilder::SetInterpolationMode(const InterpolationMode mode) {
  mode_ = mode;
  mode_set_ = true;

  return *this;
}

ChannelBuilder &ChannelBuilder::SetMinTimeStamp(const float min_time_stamp) {
  min_time_stamp_ = min_time_stamp;
  min_time_stamp_set_ = true;

  return *this;
}

ChannelBuilder &ChannelBuilder::SetMaxTimeStamp(const float max_time_stamp) {
  max_time_stamp_ = max_time_stamp;
  max_time_stamp_set_ = true;

  return *this;
}

ChannelBuilder &ChannelBuilder::SetTimeStamps(const std::vector<float> &time_stamps) {
  frames_.resize(time_stamps.size());
  const std::size_t size = time_stamps.size();

  for (std::size_t i = 0; i < size; ++i) {
    frames_[i].time_stamp = time_stamps[i];
  }

  return *this;
}

ChannelBuilder &
ChannelBuilder::SetAnimationFrame(const std::vector<math::vec3f> &translations_or_scales) {
  frames_.resize(translations_or_scales.size());

  const std::size_t size = translations_or_scales.size();

  for (std::size_t i = 0; i < size; ++i) {
    frames_[i].property = translations_or_scales[i];
  }

  return *this;
}

ChannelBuilder &ChannelBuilder::SetAnimationFrame(const std::vector<math::quaternionf> &rotations) {
  frames_.resize(rotations.size());

  const std::size_t size = rotations.size();

  for (std::size_t i = 0; i < size; ++i) {
    frames_[i].property = rotations[i];
  }

  return *this;
}

ChannelBuilder &
ChannelBuilder::AddAnimationFrame(const float time_stamp, const math::vec3f &translation_or_scale) {
  frames_.emplace_back(time_stamp, translation_or_scale);

  return *this;
}

ChannelBuilder &
ChannelBuilder ::AddAnimationFrame(const float time_stamp, const math::quaternionf &rotation) {
  frames_.emplace_back(time_stamp, rotation);

  return *this;
}

Channel ChannelBuilder::Build() {
  if (!transform_) {
    throw Exception("transform not set");
  }

  if (frames_.empty()) {
    throw Exception("frames should not be empty");
  }

  if (!min_time_stamp_set_) {
    throw Exception("min time stamp not set");
  }

  if (!max_time_stamp_set_) {
    throw Exception("max time stamp not set");
  }

  if (!mode_set_) {
    throw Exception("mode not set");
  }

  if (!property_set_) {
    throw Exception("property not set");
  }

  if (min_time_stamp_ >= max_time_stamp_) {
    throw Exception("min_time_stamp must be less than max_time_stamp");
  }

  return Channel{std::move(transform_), property_,       mode_,
                 std::move(frames_),    min_time_stamp_, max_time_stamp_};
}

} // namespace rigel::animation
