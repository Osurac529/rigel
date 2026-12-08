#pragma once

#include <filesystem>

#include "rigel/asset/asset.hpp"

namespace rigel::rm {

[[nodiscard]] asset::Asset Import(const std::filesystem::path &path, const webgpu::Device &device);

} // namespace rigel::rm
