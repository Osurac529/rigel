#include "rigel/asset/asset_importer.hpp"

#include "rigel/asset/asset.hpp"
#include "rigel/exception.hpp"
#include "rm_importer.hpp"

namespace rigel::asset {

Asset AssetImporter::Import(const std::filesystem::path &path, const webgpu::Device& device) {
  const std::string extension = path.extension().generic_string();

  if (".rm" == extension) {
    return rm::ImportRigelMesh(path, device);
  }

  throw Exception(
      "Unknown asset import extension: " + extension + " from path: " + path.generic_string());
}

} // namespace rigel::asset
