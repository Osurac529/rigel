#include "rigel/graphics/asset_library.hpp"

#include <limits>
#include <variant>

#include "rigel/exception.hpp"
#include "rigel/graphics/texture2d.hpp"
#include "rigel/graphics/texture2d_builder.hpp"

namespace rigel::graphics {

namespace {

std::uint16_t next_asseter_library_id = 0;
const std::uint32_t ASSET_LIBRARY_VERSION = 1;

[[nodiscard]] std::uint16_t NextAttributeLibraryId() {
  if (std::numeric_limits<decltype(next_asseter_library_id)>::max() == next_asseter_library_id) {
    throw Exception("Out of asset library ids.");
  }

  return next_asseter_library_id++;
}

class TextureViewBuilder {
public:
  explicit TextureViewBuilder(const bool use_srgb, const webgpu::Device &device)
      : use_srgb_(use_srgb), device_(device) {}

  template <typename T> void operator()(const T &image) {
    texture_view_ = Texture2DBuilder()
                        .SetUseSRGB(use_srgb_)
                        .SetUsage(WGPUTextureUsage_TextureBinding)
                        .Build(device_, image)
                        .View();
  }

  template <> void operator()(const std::monostate &) {}

  const webgpu::TextureView &texture_view() const { return texture_view_; }

private:
  bool use_srgb_;
  const webgpu::Device &device_;
  webgpu::TextureView texture_view_;
};

enum class ImageDataType { UINT8, FLOAT };

void Load(utilities::BinaryInputStream &stream, WGPUSamplerDescriptor &sampler) {
  stream.Read(sampler.addressModeU);
  stream.Read(sampler.addressModeV);
  stream.Read(sampler.addressModeW);
  stream.Read(sampler.compare);
  stream.Read(sampler.magFilter);
  stream.Read(sampler.minFilter);
  stream.Read(sampler.mipmapFilter);
  stream.Read(sampler.lodMinClamp);
  stream.Read(sampler.lodMaxClamp);
  stream.Read(sampler.maxAnisotropy);
}

void Load(utilities::BinaryInputStream &stream, std::vector<WGPUSamplerDescriptor> &samplers) {
  std::size_t size;
  stream.Read(size);

  samplers.clear();
  samplers.reserve(size);

  for (std::size_t i = 0; i < size; ++i) {
    WGPUSamplerDescriptor sampler = WGPU_SAMPLER_DESCRIPTOR_INIT;
    Load(stream, sampler);
    samplers.push_back(std::move(sampler));
  }
}

void Load(utilities::BinaryInputStream &stream, image::AnyImage &any_image) {
  ImageDataType image_data_type;
  stream.Read(image_data_type);

  std::uint32_t width;
  stream.Read(width);

  std::uint32_t height;
  stream.Read(height);

  std::uint32_t channels;
  stream.Read(channels);

  switch (image_data_type) {
  case ImageDataType::UINT8: {
    switch (channels) {
    case 1: {
      image::Image2DR8 image(width, height);
      stream.Read(reinterpret_cast<std::byte *>(image.data()), image.BytesSize());
      any_image = std::move(image);
      break;
    }
    case 2: {
      image::Image2DRG8 image(width, height);
      stream.Read(reinterpret_cast<std::byte *>(image.data()), image.BytesSize());
      any_image = std::move(image);
      break;
    }
    case 3: {
      image::Image2DRGB8 image(width, height);
      stream.Read(reinterpret_cast<std::byte *>(image.data()), image.BytesSize());
      any_image = std::move(image);
      break;
    }

    case 4: {
      image::Image2DRGBA8 image(width, height);
      stream.Read(reinterpret_cast<std::byte *>(image.data()), image.BytesSize());
      any_image = std::move(image);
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
      image::Image2DR32F image(width, height);
      stream.Read(reinterpret_cast<std::byte *>(image.data()), image.BytesSize());
      any_image = std::move(image);
      break;
    }
    default:
      throw Exception("Unsupported number of channels.");
    }
  }
  default:
    throw Exception("Unsupported image data type.");
  }
}

void Load(utilities::BinaryInputStream &stream, std::vector<CPUTexture> &textures) {
  std::size_t size;
  stream.Read(size);

  textures.clear();
  textures.reserve(size);

  for (std::size_t i = 0; i < size; ++i) {
    CPUTexture texture;
    texture.Load(stream);
    textures.push_back(std::move(texture));
  }
}

void Load(utilities::BinaryInputStream &stream, std::vector<CPUMaterial> &materials) {
  std::size_t size;
  stream.Read(size);

  materials.clear();
  materials.reserve(size);

  for (std::size_t i = 0; i < size; ++i) {
    CPUMaterial material;
    material.Load(stream);
    materials.push_back(std::move(material));
  }
}

void Load(
    utilities::BinaryInputStream &stream,
    std::vector<CPUVertexIndexBuffers> &vertex_index_buffers) {
  std::size_t size;
  stream.Read(size);

  vertex_index_buffers.clear();
  vertex_index_buffers.reserve(size);

  for (std::size_t i = 0; i < size; ++i) {
    CPUVertexIndexBuffers vertex_index_buffer;
    vertex_index_buffer.Load(stream);
    vertex_index_buffers.push_back(std::move(vertex_index_buffer));
  }
}

void Load(utilities::BinaryInputStream &stream, std::vector<Asset> &assets) {
  std::size_t size;
  stream.Read(size);

  assets.clear();
  assets.reserve(size);

  for (std::size_t i = 0; i < size; ++i) {
    Asset asset;
    asset.Load(stream);
    assets.push_back(std::move(asset));
  }
}

void Save(utilities::BinaryOutputStream &stream, const WGPUSamplerDescriptor &sampler) {
  stream.Write(sampler.addressModeU);
  stream.Write(sampler.addressModeV);
  stream.Write(sampler.addressModeW);
  stream.Write(sampler.compare);
  stream.Write(sampler.magFilter);
  stream.Write(sampler.minFilter);
  stream.Write(sampler.mipmapFilter);
  stream.Write(sampler.lodMinClamp);
  stream.Write(sampler.lodMaxClamp);
  stream.Write(sampler.maxAnisotropy);
}

void Save(
    utilities::BinaryOutputStream &stream,
    const std::vector<WGPUSamplerDescriptor> &samplers) {
  stream.Write(samplers.size());

  for (const WGPUSamplerDescriptor &sampler : samplers) {
    Save(stream, sampler);
  }
}

void WriteImageDataType(std::uint8_t, utilities::BinaryOutputStream &stream) {
  stream.Write(ImageDataType::UINT8);
}

void WriteImageDataType(float, utilities::BinaryOutputStream &stream) {
  stream.Write(ImageDataType::FLOAT);
}

class TextureSaver {
public:
  explicit TextureSaver(utilities::BinaryOutputStream &stream) : stream_(stream) {}

  template <typename T> void operator()(const T &image) const {
    WriteImageDataType(typename T::Type(), stream_);
    stream_.Write(image.width());
    stream_.Write(image.height());
    stream_.Write(image.channels());
    stream_.Write(reinterpret_cast<const std::byte *>(image.data()), image.BytesSize());
  }

  template <> void operator()(const std::monostate &) const {}

private:
  utilities::BinaryOutputStream &stream_;
};

void Save(utilities::BinaryOutputStream &stream, const std::vector<CPUTexture> &textures) {
  stream.Write(textures.size());

  for (const CPUTexture &texture : textures) {
    texture.Save(stream);
  }
}

void Save(utilities::BinaryOutputStream &stream, const std::vector<CPUMaterial> &materials) {
  stream.Write(materials.size());

  for (const CPUMaterial &material : materials) {
    material.Save(stream);
  }
}

void Save(
    utilities::BinaryOutputStream &stream,
    const std::vector<CPUVertexIndexBuffers> &vertex_index_buffers) {
  stream.Write(vertex_index_buffers.size());

  for (const CPUVertexIndexBuffers &vertex_index_buffer : vertex_index_buffers) {
    vertex_index_buffer.Save(stream);
  }
}

void Save(utilities::BinaryOutputStream &stream, const std::vector<Asset> &assets) {
  stream.Write(assets.size());

  for (const Asset &asset : assets) {
    asset.Save(stream);
  }
}

} // namespace

void CPUAssetLibrary::Append(CPUAssetLibrary &&asset_library) {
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
    materials.push_back(std::move(material));
  }

  std::vector<std::uint16_t> buffer_index_remap(asset_library.vertex_index_buffers.size());
  std::vector<std::uint32_t> base_vertex_offset(asset_library.vertex_index_buffers.size(), 0);
  std::vector<std::uint32_t> first_index_offset(asset_library.vertex_index_buffers.size(), 0);

  for (std::size_t i = 0; i < asset_library.vertex_index_buffers.size(); ++i) {
    CPUVertexIndexBuffers &vertex_index_buffer = asset_library.vertex_index_buffers[i];

    const auto iter = std::find_if(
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

    assets.push_back(std::move(asset));
  }
}

AssetLibrary CPUAssetLibrary::Build(const webgpu::Device &device) const {
  AssetLibrary asset_library;
  asset_library.id = NextAttributeLibraryId();

  for (const WGPUSamplerDescriptor &sampler_descriptor : samplers) {
    asset_library.samplers.emplace_back(
        wgpuDeviceCreateSampler(device.handle(), &sampler_descriptor));
  }

  for (const CPUTexture &texture : textures) {
    TextureViewBuilder texture_view_builder(texture.use_srgb, device);

    std::visit(texture_view_builder, texture.image);

    asset_library.textures.push_back(texture_view_builder.texture_view());
  }

  for (const CPUMaterial &material : materials) {
    asset_library.materials.push_back(
        material.Build(device, asset_library.textures, asset_library.samplers));
  }

  for (const CPUVertexIndexBuffers &vertex_index_buffer : vertex_index_buffers) {
    asset_library.vertex_index_buffers.emplace_back(
        vertex_index_buffer.vertex_buffer.Build(device),
        vertex_index_buffer.index_buffer.Build(device));
  }

  asset_library.assets = assets;

  return asset_library;
}

void CPUAssetLibrary::Load(const std::filesystem::path &path) {
  utilities::BinaryInputStream stream(path);

  std::uint32_t version;
  stream.Read(version);

  if (ASSET_LIBRARY_VERSION != version) {
    throw Exception("Asset library version not supported.");
  }

  rigel::graphics::Load(stream, samplers);
  rigel::graphics::Load(stream, textures);
  rigel::graphics::Load(stream, materials);
  rigel::graphics::Load(stream, vertex_index_buffers);
  rigel::graphics::Load(stream, assets);
}

void CPUAssetLibrary::Save(const std::filesystem::path &path) const {
  utilities::BinaryOutputStream stream(path);

  stream.Write(ASSET_LIBRARY_VERSION);

  rigel::graphics::Save(stream, samplers);
  rigel::graphics::Save(stream, textures);
  rigel::graphics::Save(stream, materials);
  rigel::graphics::Save(stream, vertex_index_buffers);
  rigel::graphics::Save(stream, assets);
}

void CPUVertexIndexBuffers::Load(utilities::BinaryInputStream &stream) {
  vertex_buffer.Load(stream);
  index_buffer.Load(stream);
}

void CPUVertexIndexBuffers::Save(utilities::BinaryOutputStream &stream) const {
  vertex_buffer.Save(stream);
  index_buffer.Save(stream);
}

void CPUTexture::Load(utilities::BinaryInputStream &stream) {
  rigel::graphics::Load(stream, image);
  stream.Read(use_srgb);
}

void CPUTexture::Save(utilities::BinaryOutputStream &stream) const {
  std::visit(TextureSaver(stream), image);
  stream.Write(use_srgb);
}

void AssetLibrary::Load(const std::filesystem::path &path, const webgpu::Device &device) {
  CPUAssetLibrary asset_library;
  asset_library.Load(path);
  *this = asset_library.Build(device);
}

} // namespace rigel::graphics
