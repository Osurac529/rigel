#include "glb_importer.hpp"

#include <iostream>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "rigel/exception.hpp"
#include "rigel/geometry/center_operator.hpp"
#include "rigel/geometry/compute_tangents_operator.hpp"
#include "rigel/geometry/geometry.hpp"
#include "rigel/geometry/invert_handedness_operator.hpp"
#include "rigel/geometry/pipeline.hpp"
#include "rigel/geometry/texture_coordinate_vertical_flip_operator.hpp"
#include "rigel/math/math.hpp"
#include "rigel/scene_graph/group.hpp"
#include "rigel/scene_graph/renderable.hpp"
#include "rigel/scene_graph/transform.hpp"
#include "rigel/utilities/binary_input_stream.hpp"
#include "rigel/utilities/numeric_cast.hpp"
#include "rigel/utilities/string.hpp"

#include <nlohmann/json.hpp>

namespace rigel::glb {

namespace {

constexpr std::string_view MATRIX("matrix");
constexpr std::string_view TRANSLATION("translation");
constexpr std::string_view ROTATION("rotation");
constexpr std::string_view SCALE("scale");
constexpr std::string_view NODES("nodes");
constexpr std::string_view CHILDREN("children");
constexpr std::string_view SKIN("skin");
constexpr std::string_view MESH("mesh");

enum class ComponentType : std::uint8_t {
  BYTE,
  UNSIGNED_BYTE,
  SHORT,
  UNSIGNED_SHORT,
  UNSIGNED_INT,
  FLOAT
};

struct AccessInformation {
  const std::byte *data_ptr = nullptr;
  std::uint32_t count = 0;
  ComponentType component_type = ComponentType::BYTE;
  std::uint32_t byte_stride = 0;
  std::string type;
};

struct Scenes {
  std::vector<std::shared_ptr<scene_graph::Group>> scenes;
  std::vector<std::shared_ptr<scene_graph::Node>> nodes;
  std::vector<std::uint32_t> skins_asset_index;
};

[[nodiscard]] ComponentType ToComponentType(const std::int32_t component_type) {
  switch (component_type) {
  case 5120:
    return ComponentType::BYTE;

  case 5121:
    return ComponentType::UNSIGNED_BYTE;

  case 5122:
    return ComponentType::SHORT;

  case 5123:
    return ComponentType::UNSIGNED_SHORT;

  case 5125:
    return ComponentType::UNSIGNED_INT;

  case 5126:
    return ComponentType::FLOAT;
  default:
    throw Exception("Unknown component type: " + std::to_string(component_type));
  }
}

[[nodiscard]] geometry::Topology ToTopology(const std::uint32_t mode) {
  switch (mode) {
  case 0:
    return geometry::Topology::POINT_LIST;
  case 1:
    return geometry::Topology::LINE_LIST;
    // line loop not supported
  case 3:
    return geometry::Topology::LINE_STRIP;
  case 4:
    return geometry::Topology::TRIANGLE_LIST;
  case 5:
    return geometry::Topology::TRIANGLE_STRIP;
  default:
    throw Exception("Unknown primitive mode type: " + std::to_string(mode));
  }
}

[[nodiscard]] WGPUAddressMode ToAddressMode(const std::uint32_t address_mode) {
  switch (address_mode) {
  case 33071:
    return WGPUAddressMode_ClampToEdge;
  case 33648:
    return WGPUAddressMode_MirrorRepeat;
  case 10497:
    return WGPUAddressMode_Repeat;
  default:
    throw Exception("Unknown address mode: " + std::to_string(address_mode));
  }
}

[[nodiscard]] void ToMagFilter(WGPUSamplerDescriptor &sampler, const std::uint32_t filter_mode) {
  switch (filter_mode) {
  case 9728:
    sampler.magFilter = WGPUFilterMode_Nearest;
    break;
  case 9729:
    sampler.magFilter = WGPUFilterMode_Linear;
    break;
  default:
    throw Exception("Unknown magfilter mode: " + std::to_string(filter_mode));
  }
}

[[nodiscard]] void ToMinFilter(WGPUSamplerDescriptor &sampler, const std::uint32_t filter_mode) {
  switch (filter_mode) {
  case 9728:
    sampler.minFilter = WGPUFilterMode_Nearest;
    break;
  case 9729:
    sampler.minFilter = WGPUFilterMode_Linear;
    break;
  case 9984:
    sampler.minFilter = WGPUFilterMode_Nearest;
    sampler.mipmapFilter = WGPUMipmapFilterMode_Nearest;
    break;
  case 9985:
    sampler.minFilter = WGPUFilterMode_Linear;
    sampler.mipmapFilter = WGPUMipmapFilterMode_Nearest;
    break;
  case 9986:
    sampler.minFilter = WGPUFilterMode_Nearest;
    sampler.mipmapFilter = WGPUMipmapFilterMode_Linear;
    break;
  case 9987:
    sampler.minFilter = WGPUFilterMode_Linear;
    sampler.mipmapFilter = WGPUMipmapFilterMode_Linear;
    break;
  default:
    throw Exception("Unknown minfilter mode: " + std::to_string(filter_mode));
  }
}

[[nodiscard]] AccessInformation ReadAccessInformation(
    const std::size_t accessor_index,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers) {
  AccessInformation access_information;

  const nlohmann::json &accessor_json = json["accessors"][accessor_index];
  const std::size_t buffer_view_index = accessor_json["bufferView"];
  const nlohmann::json buffer_view_json = json["bufferViews"][buffer_view_index];
  const std::size_t buffer_index = buffer_view_json["buffer"];

  access_information.data_ptr = buffers[buffer_index].data() +
                                buffer_view_json.value("byteOffset", 0) +
                                accessor_json.value("byteOffset", 0);
  access_information.count = accessor_json["count"];
  access_information.component_type = ToComponentType(accessor_json["componentType"]);
  access_information.byte_stride = buffer_view_json.value("byteStride", 0);
  access_information.type = accessor_json["type"];

  return access_information;
}

void ReadIndices(
    geometry::Geometry &mesh,
    const std::uint32_t accessor_index,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers) {
  const AccessInformation access_information = ReadAccessInformation(accessor_index, json, buffers);
  const std::byte *source_ptr = access_information.data_ptr;

  if ("SCALAR" == access_information.type) {
    switch (access_information.component_type) {
    case ComponentType::UNSIGNED_SHORT: {
      std::vector<std::uint16_t> indices(access_information.count);
      std::uint16_t *destination_ptr = indices.data();

      if (0 == access_information.byte_stride) {
        std::memcpy(destination_ptr, source_ptr, access_information.count * sizeof(std::uint16_t));
      } else {
        for (std::uint32_t i = 0; i < access_information.count; ++i) {
          std::memcpy(destination_ptr + i, source_ptr, sizeof(std::uint16_t));
          source_ptr += access_information.byte_stride;
        }
      }

      mesh.SetIndices(std::move(indices));
      break;
    }

    case ComponentType::UNSIGNED_INT: {
      std::vector<std::uint32_t> indices(access_information.count);
      std::uint32_t *destination_ptr = indices.data();

      if (0 == access_information.byte_stride) {
        std::memcpy(destination_ptr, source_ptr, access_information.count * sizeof(std::uint32_t));
      } else {
        for (std::uint32_t i = 0; i < access_information.count; ++i) {
          std::memcpy(destination_ptr + i, source_ptr, sizeof(std::uint32_t));
          source_ptr += access_information.byte_stride;
        }
      }

      mesh.SetIndices(std::move(indices));
      break;
    }

    default:
      throw Exception("Unsupported type: " + access_information.type);
    }
  }
}

template <template <typename...> typename vec, typename T>
void ReadVecIntegralAttribute(
    geometry::Geometry &geometry,
    const geometry::AttributeID attribute_id,
    const AccessInformation &access_information,
    const std::size_t stride) {
  // Geometry only supports uint32 types for integral types
  std::vector<vec<std::uint32_t>> attribute_data(access_information.count);
  const std::byte *source_ptr = access_information.data_ptr;

  for (std::uint32_t i = 0; i < access_information.count; ++i) {
    for (std::uint32_t j = 0; j < vec<std::uint32_t>::num_components; ++j) {
      // Done this way to avoid reinterpret_cast.
      T value{};
      std::memcpy(&value, source_ptr + sizeof(T) * j, sizeof(T));
      attribute_data[i][j] = value;
    }

    source_ptr += stride;
  }

  geometry.Set(attribute_id, std::move(attribute_data));
}

template <template <typename...> typename vec>
void ReadVecAttribute(
    geometry::Geometry &geometry,
    const geometry::AttributeID attribute_id,
    const AccessInformation &access_information) {
  switch (access_information.component_type) {
  case ComponentType::FLOAT: {
    std::vector<vec<float>> attribute_data(access_information.count);
    vec<float> *destination_ptr = attribute_data.data();
    const std::byte *source_ptr = access_information.data_ptr;

    if (0 == access_information.byte_stride) {
      std::memcpy(destination_ptr, source_ptr, access_information.count * sizeof(vec<float>));
    } else {
      for (std::uint32_t i = 0; i < access_information.count; ++i) {
        std::memcpy(destination_ptr + i, source_ptr, sizeof(vec<float>));
        source_ptr += access_information.byte_stride;
      }
    }

    geometry.Set(attribute_id, std::move(attribute_data));

    break;
  }

  case ComponentType::UNSIGNED_BYTE: {
    ReadVecIntegralAttribute<vec, std::uint8_t>(
        geometry, attribute_id, access_information,
        0 != access_information.byte_stride ? access_information.byte_stride
                                            : sizeof(std::uint8_t));

    break;
  }

  case ComponentType::UNSIGNED_SHORT: {
    ReadVecIntegralAttribute<vec, std::uint16_t>(
        geometry, attribute_id, access_information,
        0 != access_information.byte_stride ? access_information.byte_stride
                                            : sizeof(std::uint16_t));

    break;
  }

  case ComponentType::UNSIGNED_INT: {
    ReadVecIntegralAttribute<vec, std::uint32_t>(
        geometry, attribute_id, access_information,
        0 != access_information.byte_stride ? access_information.byte_stride
                                            : sizeof(std::uint32_t));

    break;
  }

  default:
    throw Exception("Unknown component type for vec4.");
  }
}

void ReadAttribute(
    geometry::Geometry &geometry,
    const geometry::AttributeID attribute_id,
    const std::uint32_t accessor_index,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers) {
  const AccessInformation access_information = ReadAccessInformation(accessor_index, json, buffers);

  if ("VEC4" == access_information.type) {
    ReadVecAttribute<math::vec4>(geometry, attribute_id, access_information);
  } else if ("VEC3" == access_information.type) {
    ReadVecAttribute<math::vec3>(geometry, attribute_id, access_information);
  } else if ("VEC2" == access_information.type) {
    ReadVecAttribute<math::vec2>(geometry, attribute_id, access_information);
  } else {
    throw Exception("Unsupported type: " + access_information.type);
  }
}

void SplitRoughnessMetallic(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    std::vector<std::uint32_t> &image_indices) {
  const auto &image = asset_library_builder.Get<image::Image2DRGB8>(image_indices.front());
  image::Image2DR8 roughness(image.width(), image.height());
  image::Image2DR8 metallic(image.width(), image.height());

  image.Visit(
      [&roughness, &metallic](
          const std::uint32_t x, const std::uint32_t y, const image::Image2DRGB8::Pixel &pixel) {
        roughness.Set(x, y, pixel.g());
        metallic.Set(x, y, pixel.b());
        return false;
      });

  asset_library_builder.Set(image_indices[0], std::move(roughness), false);
  image_indices.push_back(asset_library_builder.Add(std::move(metallic)));
}

[[nodiscard]] graphics::CPUMaterial::Entry ParseMaterialEntry(
    const nlohmann::json &material_texture_json,
    const nlohmann::json &json,
    const std::unordered_map<std::size_t, std::vector<std::uint32_t>> &image_index_map,
    const std::unordered_map<std::size_t, std::uint32_t> &sampler_index_map) {
  const nlohmann::json &texture_json =
      json["textures"][material_texture_json["index"].get<std::size_t>()];

  return graphics::CPUMaterial::Entry{
      image_index_map.at(texture_json["source"].get<std::size_t>()).front(),
      texture_json.contains("sampler") ? sampler_index_map.at(texture_json["sampler"])
                                       : graphics::EMPTY_MATERIAL_RESOURCE_INDEX,
      geometry::TEXTURE_ATTRIBUTE_BEGIN + material_texture_json.value("texcoord", 0)};
}

void ReadPBRMaterial(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    graphics::CPUMaterialBuilder &material_builder,
    const nlohmann::json &material_json,
    const nlohmann::json &json,
    std::unordered_map<std::size_t, std::vector<std::uint32_t>> &image_index_map,
    const std::unordered_map<std::size_t, std::uint32_t> &sampler_index_map) {
  if (!material_json.contains("pbrMetallicRoughness")) {
    return;
  }

  const nlohmann::json &pbr_metallic_roughness_json = material_json["pbrMetallicRoughness"];

  if (pbr_metallic_roughness_json.contains("baseColorTexture")) {
    const graphics::CPUMaterial::Entry &entry = ParseMaterialEntry(
        pbr_metallic_roughness_json["baseColorTexture"], json, image_index_map, sampler_index_map);

    material_builder.SetAlbedo(
        entry.texture_index, entry.sampler_index, entry.texture_coordinate_attribute_id);
  } else if (pbr_metallic_roughness_json.contains("baseColorFactor")) {
    const nlohmann::json &factor_json = pbr_metallic_roughness_json["baseColorFactor"];
    material_builder.SetAlbedo(
        math::vec4f{factor_json[0], factor_json[1], factor_json[2], factor_json[3]});
  }

  if (pbr_metallic_roughness_json.contains("metallicRoughnessTexture")) {
    const nlohmann::json &metallic_roughness_texture_json =
        pbr_metallic_roughness_json["metallicRoughnessTexture"];
    const nlohmann::json &texture_json =
        json["textures"][metallic_roughness_texture_json["index"].get<std::size_t>()];

    // need to split roughness/metallic into two
    std::vector<std::uint32_t> &image_indices =
        image_index_map.at(texture_json["source"].get<std::size_t>());

    if (1 == image_indices.size()) {
      SplitRoughnessMetallic(asset_library_builder, image_indices);
    }

    const std::uint32_t sampler_index = texture_json.contains("sampler")
                                            ? sampler_index_map.at(texture_json["sampler"])
                                            : graphics::EMPTY_MATERIAL_RESOURCE_INDEX;

    const geometry::AttributeID texture_coordinate_attribute =
        geometry::TEXTURE_ATTRIBUTE_BEGIN + metallic_roughness_texture_json.value("texcoord", 0);

    material_builder.SetRoughness(image_indices[0], sampler_index, texture_coordinate_attribute);
    material_builder.SetMetallic(image_indices[1], sampler_index, texture_coordinate_attribute);
  } else {
    if (pbr_metallic_roughness_json.contains("metallicFactor")) {
      material_builder.SetMetallic(pbr_metallic_roughness_json["metallicFactor"].get<float>());
    }

    if (pbr_metallic_roughness_json.contains("roughnessFactor")) {
      material_builder.SetRoughness(pbr_metallic_roughness_json["roughnessFactor"].get<float>());
    }
  }
}

[[nodiscard]] std::uint16_t ReadMaterial(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &material_json,
    const nlohmann::json &json,
    std::unordered_map<std::size_t, std::vector<std::uint32_t>> &image_index_map,
    const std::unordered_map<std::size_t, std::uint32_t> &sampler_index_map) {
  graphics::CPUMaterialBuilder material_builder = asset_library_builder.CreateMaterialBuilder();

  ReadPBRMaterial(
      asset_library_builder, material_builder, material_json, json, image_index_map,
      sampler_index_map);

  if (material_json.contains("normalTexture")) {
    // todo: scale
    const graphics::CPUMaterial::Entry &entry = ParseMaterialEntry(
        material_json["normalTexture"], json, image_index_map, sampler_index_map);

    material_builder.SetNormal(
        entry.texture_index, entry.sampler_index, entry.texture_coordinate_attribute_id);
  }

  if (material_json.contains("emissiveTexture")) {
    const graphics::CPUMaterial::Entry &entry = ParseMaterialEntry(
        material_json["emissiveTexture"], json, image_index_map, sampler_index_map);

    material_builder.SetEmissive(
        entry.texture_index, entry.sampler_index, entry.texture_coordinate_attribute_id);
    // todo: emissiveFactor
  } else if (material_json.contains("emissiveFactor")) {
    const nlohmann::json &factor_json = material_json["emissiveFactor"];
    material_builder.SetEmissive(math::vec3f{factor_json[0], factor_json[1], factor_json[2]});
  }

  if (material_json.contains("occlusionTexture")) {
    // todo: strength
    const nlohmann::json &occlusion_texture_json = material_json["occlusionTexture"];
    const graphics::CPUMaterial::Entry &entry =
        ParseMaterialEntry(occlusion_texture_json, json, image_index_map, sampler_index_map);

    material_builder.SetOcclusion(
        entry.texture_index, entry.sampler_index, entry.texture_coordinate_attribute_id);
  }

  return asset_library_builder.Add(material_builder.Build());
}

[[nodiscard]] std::uint32_t ReadImage(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &image_json,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers) {
  const nlohmann::json &buffer_view_json =
      json["bufferViews"][image_json["bufferView"].get<std::size_t>()];
  const std::size_t byte_offset = buffer_view_json["byteOffset"];
  const std::size_t byte_length = buffer_view_json["byteLength"];
  const std::byte *data_ptr =
      buffers[buffer_view_json["buffer"].get<std::size_t>()].data() + byte_offset;

  const image::Header header = image::ImageImporter::ReadHeader(data_ptr, byte_length);

  switch (header.channels) {
  case 1:
    return asset_library_builder.Add(image::Image2DR8{data_ptr, byte_length});

  case 2:
    return asset_library_builder.Add(image::Image2DRG8{data_ptr, byte_length});

  case 3:
    return asset_library_builder.Add(image::Image2DRGB8{data_ptr, byte_length});

  case 4:
    return asset_library_builder.Add(image::Image2DRGBA8{data_ptr, byte_length});

  default:
    throw Exception("Unsupported number of image channels.");
  }
}

[[nodiscard]] math::vec3f ReadTranslation(const nlohmann::json &node_json) {
  const nlohmann::json &translation_json = node_json[TRANSLATION];

  return math::vec3f{translation_json[0], translation_json[1], translation_json[2]};
}

[[nodiscard]] math::quaternionf ReadRotation(const nlohmann::json &node_json) {
  const nlohmann::json &rotation_json = node_json[ROTATION];

  return math::quaternionf{rotation_json[0], rotation_json[1], rotation_json[2], rotation_json[3]};
}

[[nodiscard]] math::vec3f ReadScale(const nlohmann::json &node_json) {
  const nlohmann::json &scale_json = node_json[SCALE];

  return math::vec3f{scale_json[0], scale_json[1], scale_json[2]};
}

[[nodiscard]] std::shared_ptr<scene_graph::Node> ReadTransform(const nlohmann::json &node_json) {
  // TRS
  if (node_json.contains(TRANSLATION) && node_json.contains(ROTATION) &&
      node_json.contains(SCALE)) {
    return scene_graph::Transform::CreateTranslationRotationScale(
        ReadTranslation(node_json), ReadRotation(node_json), ReadScale(node_json));
  }

  // TR
  if (node_json.contains(TRANSLATION) && node_json.contains(ROTATION)) {
    return scene_graph::Transform::CreateTranslationRotation(
        ReadTranslation(node_json), ReadRotation(node_json));
  }

  // TS
  if (node_json.contains(TRANSLATION) && node_json.contains(SCALE)) {
    return scene_graph::Transform::CreateTranslationScale(
        ReadTranslation(node_json), ReadScale(node_json));
  }

  // RS
  if (node_json.contains(ROTATION) && node_json.contains(SCALE)) {
    return scene_graph::Transform::CreateRotationScale(
        ReadRotation(node_json), ReadScale(node_json));
  }

  // T
  if (node_json.contains(TRANSLATION)) {
    return scene_graph::Transform::CreateTranslation(ReadTranslation(node_json));
  }

  // R
  if (node_json.contains(ROTATION)) {
    return scene_graph::Transform::CreateRotation(ReadRotation(node_json));
  }

  // S
  if (node_json.contains(SCALE)) {
    return scene_graph::Transform::CreateScale(ReadScale(node_json));
  }

  throw Exception("Bad TRS state.");
}

[[nodiscard]] Scenes ReadScenes(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &json,
    const std::unordered_map<std::size_t, std::vector<std::uint32_t>> &mesh_index_map) {
  if (!json.contains(NODES)) {
    return {};
  }

  const auto &nodes_json = json[NODES];
  std::vector<std::shared_ptr<scene_graph::Node>> nodes(nodes_json.size());
  Scenes scenes;

  // build nodes first
  for (std::size_t i = 0; i < nodes_json.size(); ++i) {
    const nlohmann::json &node_json = nodes_json[i];
    std::shared_ptr<scene_graph::Node> node;

    if (node_json.contains(MATRIX)) {
      math::mat4x4f matrix(node_json[MATRIX].get<std::array<float, 16>>());
      matrix.HandednessChange();
      node = scene_graph::Transform::CreateMatrix(matrix);
    } else if (
        node_json.contains(TRANSLATION) || node_json.contains(ROTATION) ||
        node_json.contains(SCALE)) {
      node = ReadTransform(node_json);
    } else if (node_json.contains(CHILDREN)) {
      node = scene_graph::Group::Create();
    }

    if (node_json.contains(MESH)) {
      const std::vector<std::uint32_t> assets =
          mesh_index_map.at(node_json[MESH].get<std::size_t>());

      if (!node) {
        if (1 == assets.size()) {
          if (node_json.contains("skin")) {
            scenes.skins_asset_index.push_back(assets.front());
          }

          nodes[i] = scene_graph::Renderable::Create(assets.front());
          continue;
        }

        if (node_json.contains("skin")) {
          std::cout << "warning: skin with multiple assets not supported.\n";
        }

        node = scene_graph::Group::Create();
      }

      auto group = std::dynamic_pointer_cast<scene_graph::Group>(node);

      for (const std::uint32_t &asset_index : assets) {
        group->AddChild(scene_graph::Renderable::Create(asset_index));
      }
    }

    nodes[i] = std::move(node);
  }

  // connect child nodes
  for (std::size_t i = 0; i < nodes_json.size(); ++i) {
    const nlohmann::json &node_json = nodes_json[i];

    if (node_json.contains(CHILDREN)) {
      const auto &group = std::dynamic_pointer_cast<scene_graph::Group>(nodes[i]);

      for (const std::uint32_t child_index : node_json[CHILDREN]) {
        group->AddChild(nodes[child_index]);
      }
    }
  }

  if (json.contains("scenes")) {
    const nlohmann::json &scenes_json = json["scenes"];

    for (const nlohmann::json &scene_json : scenes_json) {
      std::shared_ptr<scene_graph::Group> scene = scene_graph::Group::Create();

      for (const std::uint32_t node_index : scene_json[NODES]) {
        scene->AddChild(nodes[node_index]);
      }

      scenes.scenes.push_back(scene);

      asset_library_builder.Add(scene);
    }
  }

  scenes.nodes = std::move(nodes);

  return scenes;
}

[[nodiscard]] std::vector<math::mat4x4f> ReadJointMatrices(
    const nlohmann::json &json,
    const nlohmann::json &skin_json,
    const std::vector<std::vector<std::byte>> &buffers) {
  if (!skin_json.contains("inverseBindMatrices")) {
    // use identity matrix for all when inverse bind matrices not present
    return std::vector<math::mat4x4f>{skin_json["joints"].size()};
  }

  const AccessInformation access_information =
      ReadAccessInformation(skin_json["inverseBindMatrices"], json, buffers);

  if ("MAT4" != access_information.type) {
    throw Exception("Inverse bind matrices must have MAT4 type.");
  }

  if (ComponentType::FLOAT != access_information.component_type) {
    throw Exception("Inverse bind matrices must have FLOAT component type.");
  }

  std::vector<math::mat4x4f> joint_matrices(access_information.count);

  if (0 == access_information.byte_stride) {
    std::memcpy(
        joint_matrices.data(), access_information.data_ptr,
        access_information.count * sizeof(math::mat4x4f));
  } else {
    const std::byte *source_ptr = access_information.data_ptr;
    math::mat4x4f *destination_ptr = joint_matrices.data();

    for (std::uint32_t i = 0; i < access_information.count; ++i) {
      std::memcpy(destination_ptr + i, source_ptr, sizeof(math::mat4x4f));
      source_ptr += access_information.byte_stride;
    }
  }

  for (math::mat4x4f &joint_matrix : joint_matrices) {
    joint_matrix.HandednessChange();
  }

  return joint_matrices;
}

[[nodiscard]]
std::vector<std::uint32_t> ReadJoints(const nlohmann::json &skin_json) {
  const nlohmann::json &joints_json = skin_json["joints"];
  std::vector<std::uint32_t> joints;
  joints.reserve(joints_json.size());

  for (const std::uint32_t joint : joints_json) {
    joints.push_back(joint);
  }

  return joints;
}

void MarkJoints(
    const std::vector<std::uint32_t> &joints,
    const std::vector<std::shared_ptr<scene_graph::Node>> &nodes) {
  for (std::size_t i = 0; i < joints.size(); ++i) {
    nodes[joints[i]]->joint_index(utilities::NumericCast<std::uint32_t>(i));
  }
}

void ReadSkin(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &json,
    const nlohmann::json &skin_json,
    const std::vector<std::vector<std::byte>> &buffers,
    const std::size_t skin_index,
    const Scenes &scenes) {
  graphics::Skin skin;

  skin.inverse_bind_matrices = ReadJointMatrices(json, skin_json, buffers);
  skin.asset_index = scenes.skins_asset_index[skin_index];

  if (skin_json.contains("skeleton")) {
    skin.root = std::dynamic_pointer_cast<scene_graph::Group>(
        scenes.nodes[skin_json["skeleton"].get<std::size_t>()]);
  } else {
    skin.root = scenes.scenes.front();
  }

  MarkJoints(ReadJoints(skin_json), scenes.nodes);

  asset_library_builder.Add(std::move(skin));
}

void ReadSkins(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers,
    const Scenes &scenes) {
  if (!json.contains("skins")) {
    return;
  }

  const nlohmann::json &skins_json = json["skins"];

  for (std::size_t i = 0; i < skins_json.size(); ++i) {
    ReadSkin(asset_library_builder, json, skins_json[i], buffers, i, scenes);
  }
}

[[nodiscard]] std::uint32_t ReadSampler(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &sampler_json) {
  WGPUSamplerDescriptor sampler = WGPU_SAMPLER_DESCRIPTOR_INIT;

  sampler.addressModeU = ToAddressMode(sampler_json.value("wrapS", 10497));
  sampler.addressModeV = ToAddressMode(sampler_json.value("wrapT", 10497));
  ToMagFilter(sampler, sampler_json.value("magFilter", 9729));
  ToMinFilter(sampler, sampler_json.value("minFilter", 9729));

  return asset_library_builder.Add(sampler);
}

[[nodiscard]] std::unordered_map<std::size_t, std::uint32_t>
ReadSamplers(graphics::CPUAssetLibraryBuilder &asset_library_builder, const nlohmann::json &json) {
  std::unordered_map<std::size_t, std::uint32_t> samplers;

  if (!json.contains("samplers")) {
    return samplers;
  }

  const nlohmann::json &samplers_json = json["samplers"];

  for (std::size_t i = 0; i < samplers_json.size(); ++i) {
    samplers[i] = ReadSampler(asset_library_builder, samplers_json[i]);
  }

  return samplers;
}

[[nodiscard]] std::unordered_map<std::size_t, std::uint16_t> ReadMaterials(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &json,
    std::unordered_map<std::size_t, std::vector<std::uint32_t>> &image_index_map,
    const std::unordered_map<std::size_t, std::uint32_t> &sampler_index_map) {
  std::unordered_map<std::size_t, std::uint16_t> material_index_map;
  const nlohmann::json &materials_json = json["materials"];

  for (std::size_t i = 0; i < materials_json.size(); ++i) {
    material_index_map[i] = ReadMaterial(
        asset_library_builder, materials_json[i], json, image_index_map, sampler_index_map);
  }

  return material_index_map;
}

[[nodiscard]] std::unordered_map<std::size_t, std::vector<std::uint32_t>> ReadImages(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers) {
  std::unordered_map<std::size_t, std::vector<std::uint32_t>> image_index_map;

  if (!json.contains("images")) {
    return image_index_map;
  }

  const nlohmann::json &images_json = json["images"];

  for (std::size_t i = 0; i < images_json.size(); ++i) {
    image_index_map[i].push_back(ReadImage(asset_library_builder, images_json[i], json, buffers));
  }

  return image_index_map;
}

[[nodiscard]] std::uint32_t ReadAttributeOffset(const std::string &attribute_name) {
  return utilities::FromString<std::uint32_t>(attribute_name.substr(attribute_name.find('_') + 1));
}

void ReadGeometry(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    std::unordered_map<std::size_t, std::vector<std::uint32_t>> &mesh_index_map,
    geometry::Pipeline &pipeline,
    const graphics::CPUAssetLibraryBuilderOptions &options,
    const nlohmann::json &primitive_json,
    const nlohmann::json &json,
    const std::size_t mesh_index,
    const std::unordered_map<std::size_t, graphics::MaterialIndex> &material_index_map,
    const std::vector<std::vector<std::byte>> &buffers) {
  geometry::Geometry geometry(ToTopology(primitive_json.value("mode", 4)));

  for (const auto &[attribute_name, accessor_index] : primitive_json["attributes"].items()) {
    if ("POSITION" == attribute_name) {
      ReadAttribute(geometry, geometry::POSITION_ATTRIBUTE, accessor_index, json, buffers);
    } else if ("NORMAL" == attribute_name) {
      ReadAttribute(geometry, geometry::NORMAL_ATTRIBUTE, accessor_index, json, buffers);
    } else if ("TANGENT" == attribute_name) {
      ReadAttribute(geometry, geometry::TANGENT_ATTRIBUTE, accessor_index, json, buffers);
    } else if (attribute_name.starts_with("TEXCOORD_")) {
      ReadAttribute(
          geometry, geometry::TEXTURE_ATTRIBUTE_BEGIN + ReadAttributeOffset(attribute_name),
          accessor_index, json, buffers);
    } else if (attribute_name.starts_with("COLOR_")) {
      ReadAttribute(
          geometry, geometry::COLOR_ATTRIBUTE_BEGIN + ReadAttributeOffset(attribute_name),
          accessor_index, json, buffers);
    } else if (attribute_name.starts_with("JOINTS_")) {
      ReadAttribute(
          geometry, geometry::JOINTS_ATTRIBUTE_BEGIN + ReadAttributeOffset(attribute_name),
          accessor_index, json, buffers);
    } else if (attribute_name.starts_with("WEIGHTS_")) {
      ReadAttribute(
          geometry, geometry::WEIGHTS_ATTRIBUTE_BEGIN + ReadAttributeOffset(attribute_name),
          accessor_index, json, buffers);
    } else {
      std::cout << "skipping attribute " << attribute_name << '\n';
    }
  }

  if (primitive_json.contains("indices")) {
    ReadIndices(geometry, primitive_json["indices"], json, buffers);
  }

  if (!pipeline.Run(geometry)) {
    throw Exception("Pipeline failed to run.");
  }

  if (primitive_json.contains("material")) {
    mesh_index_map[mesh_index].push_back(asset_library_builder.Add(
        geometry, graphics::EMPTY_MATERIAL_INDEX == options.forced_material_index
                      ? material_index_map.at(primitive_json["material"])
                      : options.forced_material_index));
  } else {
    mesh_index_map[mesh_index].push_back(asset_library_builder.Add(geometry));
  }
}

[[nodiscard]] std::unordered_map<std::size_t, std::vector<std::uint32_t>> ReadMeshes(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const graphics::CPUAssetLibraryBuilderOptions &options,
    const nlohmann::json &json,
    const std::vector<std::vector<std::byte>> &buffers,
    const std::unordered_map<std::size_t, graphics::MaterialIndex> &material_index_map) {
  std::unordered_map<std::size_t, std::vector<std::uint32_t>> mesh_index_map;
  geometry::Pipeline pipeline;

  pipeline.Register(std::make_unique<geometry::ComputeTangentsOperator>());
  pipeline.Register(std::make_unique<geometry::InvertHandednessOperator>());

  if (options.center) {
    pipeline.Register(std::make_unique<geometry::CenterOperator>());
  }

  const nlohmann::json &meshes_json = json["meshes"];

  for (std::size_t mesh_index = 0; mesh_index < meshes_json.size(); ++mesh_index) {
    const nlohmann::json &mesh_json = meshes_json[mesh_index];

    for (const nlohmann::json &primitive_json : mesh_json["primitives"]) {
      ReadGeometry(
          asset_library_builder, mesh_index_map, pipeline, options, primitive_json, json,
          mesh_index, material_index_map, buffers);
    }
  }

  return mesh_index_map;
}

[[nodiscard]] nlohmann::json
ReadJSON(utilities::BinaryInputStream &stream, const std::uint32_t chunk_length) {
  std::string json_string(chunk_length, '\0');

  stream.Read(json_string.data(), chunk_length);

  nlohmann::json json = nlohmann::json::parse(json_string);

  if (!json.contains("asset")) {
    throw Exception("asset missing.");
  }

  const nlohmann::json &asset_json = json["asset"];

  if (!asset_json.contains("version")) {
    throw Exception("version missing.");
  }

  if ("2.0" != asset_json["version"]) {
    throw Exception("glb asset version not supported: " + asset_json["version"]);
  }

  return json;
}

} // namespace

void Import(
    graphics::CPUAssetLibraryBuilder &asset_library_builder,
    const std::filesystem::path &path,
    const graphics::CPUAssetLibraryBuilderOptions &options) {
  try {
    utilities::BinaryInputStream stream(path);

    std::uint32_t magic = 0;
    stream.Read(magic);

    if (0x46546C67U != magic) {
      throw Exception("Not a glb file: " + path.string());
    }

    std::uint32_t version = 0;
    stream.Read(version);

    if (2 != version) {
      throw Exception("GLB version not supported: " + std::to_string(version));
    }

    std::uint32_t file_size = 0;
    stream.Read(file_size);

    nlohmann::json json;
    std::vector<std::vector<std::byte>> buffers;

    while (utilities::NumericCast<std::uint32_t>(stream.stream().tellg()) < file_size) {
      std::uint32_t chunk_length = 0;
      stream.Read(chunk_length);

      std::uint32_t chunk_type = 0;
      stream.Read(chunk_type);

      switch (chunk_type) {
      case 0x4E4F534AU: {
        json = ReadJSON(stream, chunk_length);
        break;
      }

      case 0x004E4942: {
        std::vector<std::byte> buffer;
        buffer.resize(chunk_length);

        stream.Read(buffer.data(), chunk_length);
        buffers.push_back(std::move(buffer));
        break;
      }

      default:
        stream.stream().seekg(chunk_length, std::ios_base::cur);
        break;
      }
    }

    std::unordered_map<std::size_t, std::vector<std::uint32_t>> image_index_map =
        ReadImages(asset_library_builder, json, buffers);

    const std::unordered_map<std::size_t, std::uint32_t> sampler_index_map =
        ReadSamplers(asset_library_builder, json);

    const std::unordered_map<std::size_t, graphics::MaterialIndex> material_index_map =
        ReadMaterials(asset_library_builder, json, image_index_map, sampler_index_map);

    const std::unordered_map<std::size_t, std::vector<std::uint32_t>> mesh_index_map =
        ReadMeshes(asset_library_builder, options, json, buffers, material_index_map);

    const Scenes scenes = ReadScenes(asset_library_builder, json, mesh_index_map);

    ReadSkins(asset_library_builder, json, buffers, scenes);
  } catch (const std::ofstream::failure &failure) {
    throw Exception("Failed to read: " + path.string() + " :" + failure.what());
  }
}

} // namespace rigel::glb
