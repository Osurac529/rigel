#include "rigel/asset/asset_exporter.hpp"

#include "rigel/geometry/geometry.hpp"
#include "rigel/graphics/material.hpp"
#include "rigel/exception.hpp"
#include "rm_exporter.hpp"

namespace rigel::asset {

void AssetExporter::Export(
    const std::filesystem::path &path,
    const geometry::Geometry &geometry,
    const graphics::CPUMaterial &material) {
  const std::string extension = path.extension().generic_string();

  if (".rm" == extension) {
    rm::ExportRigelMesh(path, geometry, material);
  } else {
    throw Exception(
        "Unknown geometry export extension: " + extension + " from path: " + path.generic_string());
  }
}

} // namespace rigel::asset
