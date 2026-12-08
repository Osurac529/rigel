#pragma once

#include <filesystem>
#include <memory>

namespace rigel::scene_graph {

class Group;

class Importer {
public:
  Importer() = delete;

  [[nodiscard]] static std::shared_ptr<Group> Import(const std::filesystem::path &path);
};

} // namespace rigel::scene_graph
