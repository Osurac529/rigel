#pragma once

#include <filesystem>

#include <webgpu/webgpu.hpp>

namespace rigel {

namespace asset {

class Asset;

class AssetImporter {
public:
  AssetImporter() = delete;

  static Asset Import(const std::filesystem::path &path, const webgpu::Device &device);
};

} // namespace asset

} // namespace rigel
