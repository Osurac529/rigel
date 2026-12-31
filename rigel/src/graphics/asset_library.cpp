#include "rigel/graphics/asset_library.hpp"

#include <limits>
#include <variant>

#include "rigel/exception.hpp"
#include "rigel/graphics/texture2d.hpp"
#include "rigel/graphics/texture2d_builder.hpp"
#include "rigel/utilities/numeric_cast.hpp"

namespace rigel::graphics {

namespace {

[[nodiscard]] std::uint16_t NextAttributeLibraryId() {
  static std::uint16_t next_asset_library_id = 0;

  if (std::numeric_limits<decltype(next_asset_library_id)>::max() == next_asset_library_id) {
    throw Exception("Out of asset library ids.");
  }

  return next_asset_library_id++;
}

class TextureViewBuilder {
public:
  explicit TextureViewBuilder(const bool use_srgb, const webgpu::Device &device)
      : use_srgb_(use_srgb), device_(&device) {}

  template <typename T> void operator()(const T &image) {
    texture_view_ = Texture2DBuilder()
                        .SetUseSRGB(use_srgb_)
                        .SetUsage(WGPUTextureUsage_TextureBinding)
                        .Build(*device_, image)
                        .View();
  }

  template <> void operator()([[maybe_unused]] const std::monostate &image) {}

  [[nodiscard]] const webgpu::TextureView &texture_view() const { return texture_view_; }

private:
  bool use_srgb_;
  const webgpu::Device *device_;
  webgpu::TextureView texture_view_;
};

enum class ImageDataType : std::uint8_t { UINT8, FLOAT };

void WriteImageDataType(
    [[maybe_unused]] const std::uint8_t ignored,
    marshall::BinaryOutputArchive &archive) {
  archive(ImageDataType::UINT8);
}

void WriteImageDataType(
    [[maybe_unused]] const float ignored,
    marshall::BinaryOutputArchive &archive) {
  archive(ImageDataType::FLOAT);
}

class TextureSaver {
public:
  explicit TextureSaver(marshall::BinaryOutputArchive &archive) : archive_(&archive) {}

  template <typename T> void operator()(const T &image) const {
    WriteImageDataType(typename T::Type(), *archive_);
    (*archive_)(image.width());
    (*archive_)(image.height());
    (*archive_)(image.channels());
    (*archive_)(reinterpret_cast<const std::byte *>(image.data()), image.BytesSize());
  }

  template <> void operator()([[maybe_unused]] const std::monostate &image) const {}

private:
  marshall::BinaryOutputArchive *archive_;
};

} // namespace

void CPUAssetLibrary::Append(CPUAssetLibrary &asset_library) {
  const auto samplers_offset = static_cast<std::uint32_t>(samplers.size());
  samplers.reserve(samplers.size() + asset_library.samplers.size());
  samplers.insert(samplers.end(), asset_library.samplers.begin(), asset_library.samplers.end());

  const auto textures_offset = static_cast<std::uint32_t>(textures.size());
  textures.reserve(textures.size() + asset_library.textures.size());

  for (CPUTexture &texture : asset_library.textures) {
    textures.push_back(std::move(texture));
  }

  const auto materials_offset = static_cast<std::uint16_t>(materials.size());
  materials.reserve(materials.size() + asset_library.materials.size());
  for (CPUMaterial &material : asset_library.materials) {
    material.Offset(textures_offset, samplers_offset);
    materials.push_back(material);
  }

  std::vector<std::uint16_t> buffer_index_remap(asset_library.vertex_index_buffers.size());
  std::vector<std::int32_t> base_vertex_offset(asset_library.vertex_index_buffers.size(), 0);
  std::vector<std::uint32_t> first_index_offset(asset_library.vertex_index_buffers.size(), 0);

  for (std::size_t i = 0; i < asset_library.vertex_index_buffers.size(); ++i) {
    CPUVertexIndexBuffers &vertex_index_buffer = asset_library.vertex_index_buffers[i];

    const auto iter = std::ranges::find_if(
        vertex_index_buffers.begin(), vertex_index_buffers.end(),
        [&vertex_index_buffer](CPUVertexIndexBuffers &other) {
          return vertex_index_buffer.vertex_buffer.layout == other.vertex_buffer.layout &&
                 vertex_index_buffer.index_buffer.format == other.index_buffer.format;
        });

    if (asset_library.vertex_index_buffers.end() == iter) {
      // this changes assets vertex_index_buffer
      buffer_index_remap[i] = static_cast<std::uint16_t>(asset_library.vertex_index_buffers.size());
      asset_library.vertex_index_buffers.push_back(std::move(vertex_index_buffer));
    } else {
      // this changes assets base_vertex and vertex_buffer index
      buffer_index_remap[i] = static_cast<std::uint16_t>(
          std::distance(asset_library.vertex_index_buffers.begin(), iter));

      const CPUVertexBuffer &source_vertex_buffer = vertex_index_buffer.vertex_buffer;
      CPUVertexBuffer &destination_vertex_buffer = iter->vertex_buffer;
      base_vertex_offset[i] = destination_vertex_buffer.Append(source_vertex_buffer);

      const CPUIndexBuffer &source_index_buffer = vertex_index_buffer.index_buffer;
      CPUIndexBuffer &destination_index_buffer = iter->index_buffer;
      first_index_offset[i] = destination_index_buffer.Append(source_index_buffer);
    }
  }

  for (Asset &asset : asset_library.assets) {
    asset.base_vertex += base_vertex_offset[asset.vertex_index_buffer];
    asset.first_index += first_index_offset[asset.vertex_index_buffer];
    asset.vertex_index_buffer = buffer_index_remap[asset.vertex_index_buffer];

    asset.material += materials_offset;

    assets.push_back(asset);
  }
}

AssetLibrary CPUAssetLibrary::Build(const webgpu::Device &device) const {
  AssetLibrary asset_library;
  asset_library.id = NextAttributeLibraryId();

  asset_library.samplers.reserve(samplers.size());

  for (const WGPUSamplerDescriptor &sampler_descriptor : samplers) {
    asset_library.samplers.emplace_back(
        wgpuDeviceCreateSampler(device.handle(), &sampler_descriptor));
  }

  asset_library.textures.reserve(textures.size());

  for (const CPUTexture &texture : textures) {
    TextureViewBuilder texture_view_builder(texture.use_srgb, device);

    std::visit(texture_view_builder, texture.image);

    asset_library.textures.push_back(texture_view_builder.texture_view());
  }

  asset_library.materials.reserve(materials.size());

  for (const CPUMaterial &material : materials) {
    asset_library.materials.push_back(
        material.Build(device, asset_library.textures, asset_library.samplers));
  }

  asset_library.vertex_index_buffers.reserve(vertex_index_buffers.size());

  for (const CPUVertexIndexBuffers &vertex_index_buffer : vertex_index_buffers) {
    asset_library.vertex_index_buffers.emplace_back(
        vertex_index_buffer.vertex_buffer.Build(device),
        vertex_index_buffer.index_buffer.Build(device));
  }

  asset_library.skins.reserve(skins.size());

  for (const Skin &skin : skins) {
    asset_library.skins.emplace_back(std::make_shared<Skin>(skin));
  }

  asset_library.assets = assets;
  asset_library.scenes = scenes;

  return asset_library;
}

void CPUAssetLibrary::Load(const std::filesystem::path &path) {
  marshall::BinaryInputArchive archive(path);

  (*this)(archive);
}

void CPUAssetLibrary::Save(const std::filesystem::path &path) const {
  marshall::BinaryOutputArchive archive(path);

  (*const_cast<CPUAssetLibrary *>(this))(archive); // NOLINT(cppcoreguidelines-pro-type-const-cast)
}

void CPUTexture::operator()(marshall::BinaryOutputArchive &archive) {
  std::visit(TextureSaver(archive), image);
  archive(use_srgb);
}

void CPUTexture::operator()(marshall::BinaryInputArchive &archive) {
  ImageDataType image_data_type = ImageDataType::FLOAT;
  archive(image_data_type);

  std::uint32_t width = 0;
  archive(width);

  std::uint32_t height = 0;
  archive(height);

  std::uint32_t channels = 0;
  archive(channels);

  switch (image_data_type) {
  case ImageDataType::UINT8: {
    switch (channels) {
    case 1: {
      image::Image2DR8 archive_image(width, height);
      archive(
          archive_image.data(), utilities::NumericCast<std::streamsize>(archive_image.BytesSize()));
      image = std::move(archive_image);
      break;
    }
    case 2: {
      image::Image2DRG8 archive_image(width, height);
      archive(
          archive_image.data(), utilities::NumericCast<std::streamsize>(archive_image.BytesSize()));
      image = std::move(archive_image);
      break;
    }
    case 3: {
      image::Image2DRGB8 archive_image(width, height);
      archive(
          archive_image.data(), utilities::NumericCast<std::streamsize>(archive_image.BytesSize()));
      image = std::move(archive_image);
      break;
    }

    case 4: {
      image::Image2DRGBA8 archive_image(width, height);
      archive(
          archive_image.data(), utilities::NumericCast<std::streamsize>(archive_image.BytesSize()));
      image = std::move(archive_image);
      break;
    }
    default:
      throw Exception("Unsupported number of channels.");
    }

    break;
  }
  case ImageDataType::FLOAT: {
    switch (channels) {
    case 1: {
      image::Image2DR32F archive_image(width, height);
      archive(
          archive_image.data(), utilities::NumericCast<std::streamsize>(archive_image.BytesSize()));
      image = std::move(archive_image);
      break;
    }
    default:
      throw Exception("Unsupported number of channels.");
    }
  }
  default:
    throw Exception("Unsupported image data type.");
  }

  archive(use_srgb);
}

void AssetLibrary::Load(const std::filesystem::path &path, const webgpu::Device &device) {
  CPUAssetLibrary asset_library;
  asset_library.Load(path);
  *this = asset_library.Build(device);
}

} // namespace rigel::graphics
