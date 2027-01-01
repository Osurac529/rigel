#pragma once

#include "rigel/animation/channel.hpp"

namespace rigel::animation {

class ChannelBuilder {
public:
  ChannelBuilder &SetTransform(std::shared_ptr<scene_graph::Transform> transform);

  ChannelBuilder &SetAnimationProperty(AnimationProperty property);

  ChannelBuilder &SetInterpolationMode(InterpolationMode mode);

  ChannelBuilder &SetMinTimeStamp(float min_time_stamp);

  ChannelBuilder &SetMaxTimeStamp(float max_time_stamp);

  ChannelBuilder &SetTimeStamps(const std::vector<float> &time_stamps);

  ChannelBuilder &SetAnimationFrame(const std::vector<math::vec3f> &translations_or_scales);

  ChannelBuilder &SetAnimationFrame(const std::vector<math::quaternionf> &rotations);

  ChannelBuilder &AddAnimationFrame(float time_stamp, const math::vec3f &translation_or_scale);

  ChannelBuilder &AddAnimationFrame(float time_stamp, const math::quaternionf &rotation);

  [[nodiscard]] Channel Build();

private:
  std::shared_ptr<scene_graph::Transform> transform_;
  AnimationProperty property_;
  InterpolationMode mode_;
  std::vector<AnimationFrame> frames_;
  float min_time_stamp_;
  float max_time_stamp_;
  bool mode_set_ = false;
  bool property_set_ = false;
  bool min_time_stamp_set_ = false;
  bool max_time_stamp_set_ = false;
};

} // namespace rigel::animation
