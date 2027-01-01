#pragma once

#include <memory>
#include <vector>

#include "rigel/animation/animation_frame.hpp"
#include "rigel/animation/animation_property.hpp"
#include "rigel/animation/interpolation_mode.hpp"
#include "rigel/scene_graph/transform.hpp"

namespace rigel::animation {

class Channel {
public:
  explicit Channel(
      std::shared_ptr<scene_graph::Transform> transform,
      AnimationProperty property,
      InterpolationMode mode,
      std::vector<AnimationFrame> frames,
      float min_time_stamp,
      float max_time_stamp);

  void Interpolate(float time);

  [[nodiscard]] float min_time_stamp() const;

  [[nodiscard]] float max_time_stamp() const;

private:
  void InterpolateTranslation(
      float time,
      float previous_time,
      std::size_t previous_index,
      float next_time,
      std::size_t next_index);

  void InterpolateRotation(
      float time,
      float previous_time,
      std::size_t previous_index,
      float next_time,
      std::size_t next_index);

  void InterpolateScale(
      float time,
      float previous_time,
      std::size_t previous_index,
      float next_time,
      std::size_t next_index);

  std::shared_ptr<scene_graph::Transform> transform_;
  AnimationProperty property_;
  InterpolationMode mode_;
  std::vector<AnimationFrame> frames_;
  float min_time_stamp_;
  float max_time_stamp_;
};

} // namespace rigel::animation
