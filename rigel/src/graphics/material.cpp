#include "rigel/graphics/material.hpp"

#include <array>

namespace rigel::graphics {

webgpu::BindGroupLayout CPUMaterial::bind_group_layout_;

webgpu::BindGroupLayout CPUMaterial::CreateBindGroupLayout(const webgpu::Device &device) {
  if (!CPUMaterial::bind_group_layout_) {
    webgpu::BindGroupLayoutEntryBuilder texture_binding_builder;
    texture_binding_builder.SetVisibility(WGPUShaderStage_Fragment)
        .SetTextureBindingLayout(WGPUTextureSampleType_Float);

    webgpu::BindGroupLayoutEntryBuilder sampler_binding_builder;
    sampler_binding_builder.SetVisibility(WGPUShaderStage_Fragment)
        .SetSamplerBindingLayout(WGPUSamplerBindingType_Filtering);

    CPUMaterial::bind_group_layout_ =
        webgpu::BindGroupLayoutBuilder()
            .AddLayoutEntry(texture_binding_builder.SetBinding(0).Build())
            .AddLayoutEntry(texture_binding_builder.SetBinding(1).Build())
            .AddLayoutEntry(texture_binding_builder.SetBinding(2).Build())
            .AddLayoutEntry(texture_binding_builder.SetBinding(3).Build())
            .AddLayoutEntry(texture_binding_builder.SetBinding(4).Build())
            .AddLayoutEntry(texture_binding_builder.SetBinding(5).Build())
            .AddLayoutEntry(sampler_binding_builder.SetBinding(6).Build())
            .AddLayoutEntry(sampler_binding_builder.SetBinding(7).Build())
            .AddLayoutEntry(sampler_binding_builder.SetBinding(8).Build())
            .AddLayoutEntry(sampler_binding_builder.SetBinding(9).Build())
            .AddLayoutEntry(sampler_binding_builder.SetBinding(10).Build())
            .AddLayoutEntry(sampler_binding_builder.SetBinding(11).Build())
            .AddLayoutEntry(
                webgpu::BindGroupLayoutEntryBuilder()
                    .SetBinding(12)
                    .SetVisibility(WGPUShaderStage_Fragment)
                    .SetBufferBindingLayout(WGPUBufferBindingType_Uniform)
                    .Build())
            .Build(device);
  }

  return CPUMaterial::bind_group_layout_;
}

void CPUMaterial::SetAlbedo(
    const std::uint32_t texture_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID texture_coordinate_attribute_id) {
  albedo_.texture_index = texture_index;
  albedo_.sampler_index = sampler_index;
  albedo_.texture_coordinate_attribute_id = texture_coordinate_attribute_id;
}

void CPUMaterial::SetNormal(
    const std::uint32_t texture_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID texture_coordinate_attribute_id) {
  normal_.texture_index = texture_index;
  normal_.sampler_index = sampler_index;
  normal_.texture_coordinate_attribute_id = texture_coordinate_attribute_id;
}

void CPUMaterial::SetRoughness(
    const std::uint32_t texture_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID texture_coordinate_attribute_id) {
  roughness_.texture_index = texture_index;
  roughness_.sampler_index = sampler_index;
  roughness_.texture_coordinate_attribute_id = texture_coordinate_attribute_id;
}

void CPUMaterial::SetMetallic(
    const std::uint32_t texture_index,
    const std::uint32_t sampler_index,
    geometry::AttributeID texture_coordinate_attribute_id) {
  metallic_.texture_index = texture_index;
  metallic_.sampler_index = sampler_index;
  metallic_.texture_coordinate_attribute_id = texture_coordinate_attribute_id;
}

void CPUMaterial::SetEmissive(
    const std::uint32_t texture_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID texture_coordinate_attribute_id) {
  emissive_.texture_index = texture_index;
  emissive_.sampler_index = sampler_index;
  emissive_.texture_coordinate_attribute_id = texture_coordinate_attribute_id;
}

void CPUMaterial::SetOcclusion(
    const std::uint32_t texture_index,
    const std::uint32_t sampler_index,
    const geometry::AttributeID texture_coordinate_attribute_id) {
  occlusion_.texture_index = texture_index;
  occlusion_.sampler_index = sampler_index;
  occlusion_.texture_coordinate_attribute_id = texture_coordinate_attribute_id;
}

webgpu::BindGroup CPUMaterial::Build(
    const webgpu::Device &device,
    const std::vector<webgpu::TextureView> &textures,
    const std::vector<webgpu::Sampler> &samplers) const {
  const std::array texture_coordinates_map = {
      albedo_.texture_coordinate_attribute_id - geometry::TEXTURE_ATTRIBUTE_BEGIN,    0U, 0U, 0U,
      normal_.texture_coordinate_attribute_id - geometry::TEXTURE_ATTRIBUTE_BEGIN,    0U, 0U, 0U,
      roughness_.texture_coordinate_attribute_id - geometry::TEXTURE_ATTRIBUTE_BEGIN, 0U, 0U, 0U,
      metallic_.texture_coordinate_attribute_id - geometry::TEXTURE_ATTRIBUTE_BEGIN,  0U, 0U, 0U,
      emissive_.texture_coordinate_attribute_id - geometry::TEXTURE_ATTRIBUTE_BEGIN,  0U, 0U, 0U,
      occlusion_.texture_coordinate_attribute_id - geometry::TEXTURE_ATTRIBUTE_BEGIN, 0U, 0U, 0U};

  webgpu::Buffer texture_coordinates_map_buffer(
      device, WGPUBufferUsage_CopyDst | WGPUBufferUsage_Uniform, sizeof(texture_coordinates_map));
  device.GetQueue().WriteBuffer(texture_coordinates_map_buffer, texture_coordinates_map.data());

  return webgpu::BindGroupBuilder()
      .SetLayout(CreateBindGroupLayout(device))
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(0)
              .SetTextureView(textures[albedo_.texture_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(1)
              .SetTextureView(textures[normal_.texture_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(2)
              .SetTextureView(textures[roughness_.texture_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(3)
              .SetTextureView(textures[metallic_.texture_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(4)
              .SetTextureView(textures[emissive_.texture_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(5)
              .SetTextureView(textures[occlusion_.texture_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(6)
              .SetSampler(samplers[albedo_.sampler_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(7)
              .SetSampler(samplers[normal_.sampler_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(8)
              .SetSampler(samplers[roughness_.sampler_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(9)
              .SetSampler(samplers[metallic_.sampler_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(10)
              .SetSampler(samplers[emissive_.sampler_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder()
              .SetBinding(11)
              .SetSampler(samplers[occlusion_.sampler_index])
              .Build())
      .AddBinding(
          webgpu::BindingBuilder().SetBinding(12).SetBuffer(texture_coordinates_map_buffer).Build())
      .Build(device);
}

void CPUMaterial::Offset(const std::uint32_t texture_offset, const std::uint32_t sampler_offset) {
  albedo_.texture_index += texture_offset;
  albedo_.sampler_index += sampler_offset;
  normal_.texture_index += texture_offset;
  normal_.sampler_index += sampler_offset;
  roughness_.texture_index += texture_offset;
  roughness_.sampler_index += sampler_offset;
  metallic_.texture_index += texture_offset;
  metallic_.sampler_index += sampler_offset;
  emissive_.texture_index += texture_offset;
  emissive_.sampler_index += sampler_offset;
  occlusion_.texture_index += texture_offset;
  occlusion_.sampler_index += sampler_offset;
}

bool CPUMaterial::IsAlbedoEmpty() const {
  return EMPTY_MATERIAL_RESOURCE_INDEX == albedo_.texture_index;
}

bool CPUMaterial::IsNormalEmpty() const {
  return EMPTY_MATERIAL_RESOURCE_INDEX == normal_.texture_index;
}

bool CPUMaterial::IsRoughnessEmpty() const {
  return EMPTY_MATERIAL_RESOURCE_INDEX == roughness_.texture_index;
}

bool CPUMaterial::IsMetallicEmpty() const {
  return EMPTY_MATERIAL_RESOURCE_INDEX == metallic_.texture_index;
}

bool CPUMaterial::IsEmissiveEmpty() const {
  return EMPTY_MATERIAL_RESOURCE_INDEX == emissive_.texture_index;
}

bool CPUMaterial::IsOcclusionEmpty() const {
  return EMPTY_MATERIAL_RESOURCE_INDEX == occlusion_.texture_index;
}

void CPUMaterial::Load(utilities::BinaryInputStream &stream) {
  Load(stream, albedo_);
  Load(stream, normal_);
  Load(stream, roughness_);
  Load(stream, metallic_);
  Load(stream, emissive_);
  Load(stream, occlusion_);
}

void CPUMaterial::Load(utilities::BinaryInputStream &stream, Entry &entry) {
  stream.Read(entry.texture_index);
  stream.Read(entry.sampler_index);
  stream.Read(entry.texture_coordinate_attribute_id);
}

void CPUMaterial::Save(utilities::BinaryOutputStream &stream, const Entry &entry) const {
  stream.Write(entry.texture_index);
  stream.Write(entry.sampler_index);
  stream.Write(entry.texture_coordinate_attribute_id);
}

void CPUMaterial::Save(utilities::BinaryOutputStream &stream) const {
  Save(stream, albedo_);
  Save(stream, normal_);
  Save(stream, roughness_);
  Save(stream, metallic_);
  Save(stream, emissive_);
  Save(stream, occlusion_);
}

} // namespace rigel::graphics
