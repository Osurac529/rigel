#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

#include "rigel/math/math.hpp"

namespace rigel::ply {

enum class Topology : std::uint8_t { TRIANGLE, LINE, POINT };

class PlyStream {
public:
  explicit PlyStream(Topology topology);

  PlyStream &operator<<(const math::vec3f &vec);

  PlyStream &operator<<(std::uint32_t index);

  void Save(const std::filesystem::path &path) const;

  [[nodiscard]] std::uint32_t current_index() const {
    return static_cast<std::uint32_t>(positions_.size());
  }

private:
  Topology topology_;
  std::vector<math::vec3f> positions_;
  std::vector<std::uint32_t> indices_;
};

} // namespace rigel::ply
