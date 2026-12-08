#pragma once

#include <filesystem>

namespace rigel {

namespace scene_graph {
class Group;
}

namespace glb {

[[nodiscard]] std::shared_ptr<scene_graph::Group> Import(const std::filesystem::path &path);

} // namespace glb

} // namespace rigel
