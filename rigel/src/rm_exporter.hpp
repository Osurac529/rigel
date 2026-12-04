#pragma once

#include <filesystem>

#include "rigel/graphics/material.hpp"

namespace rigel::geometry {

class Geometry;

void ExportRigelMesh(
    const std::filesystem::path &path,
    const Geometry &geometry,
    const graphics::CPUMaterial &material);

} // namespace rigel::geometry
