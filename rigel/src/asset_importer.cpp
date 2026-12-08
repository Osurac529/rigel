#include "rigel/asset/asset_importer.hpp"

#include "rigel/asset/asset.hpp"
#include "rigel/exception.hpp"
#include "rm_importer.hpp"

namespace rigel::asset {

Asset AssetImporter::Import(const std::filesystem::path &path, const webgpu::Device &device) {
  const std::filesystem::path extension = path.extension();

  if (".rm" == extension) {
    return rm::Import(path, device);
  }

  throw Exception(
      "Unknown asset import extension: " + extension.generic_string() +
      " from path: " + path.generic_string());
}

} // namespace rigel::asset
