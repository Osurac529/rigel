#pragma once

#include <string_view>
#include <iosfwd>
#include <stdexcept>

#include <webgpu/wgpu.h>
namespace webgpu {

std::string_view ToString(WGPUAdapterType value);

std::string_view ToString(WGPUAddressMode value);

std::string_view ToString(WGPUBackendType value);

std::string_view ToString(WGPUBlendFactor value);

std::string_view ToString(WGPUBlendOperation value);

std::string_view ToString(WGPUBufferBindingType value);

std::string_view ToString(WGPUBufferMapState value);

std::string_view ToString(WGPUCallbackMode value);

std::string_view ToString(WGPUCompareFunction value);

std::string_view ToString(WGPUCompilationInfoRequestStatus value);

std::string_view ToString(WGPUCompilationMessageType value);

std::string_view ToString(WGPUComponentSwizzle value);

std::string_view ToString(WGPUCompositeAlphaMode value);

std::string_view ToString(WGPUCreatePipelineAsyncStatus value);

std::string_view ToString(WGPUCullMode value);

std::string_view ToString(WGPUDeviceLostReason value);

std::string_view ToString(WGPUErrorFilter value);

std::string_view ToString(WGPUErrorType value);

std::string_view ToString(WGPUFeatureLevel value);

std::string_view ToString(WGPUFeatureName value);

std::string_view ToString(WGPUFilterMode value);

std::string_view ToString(WGPUFrontFace value);

std::string_view ToString(WGPUIndexFormat value);

std::string_view ToString(WGPUInstanceFeatureName value);

std::string_view ToString(WGPULoadOp value);

std::string_view ToString(WGPUMapAsyncStatus value);

std::string_view ToString(WGPUMipmapFilterMode value);

std::string_view ToString(WGPUOptionalBool value);

std::string_view ToString(WGPUPopErrorScopeStatus value);

std::string_view ToString(WGPUPowerPreference value);

std::string_view ToString(WGPUPredefinedColorSpace value);

std::string_view ToString(WGPUPresentMode value);

std::string_view ToString(WGPUPrimitiveTopology value);

std::string_view ToString(WGPUQueryType value);

std::string_view ToString(WGPUQueueWorkDoneStatus value);

std::string_view ToString(WGPURequestAdapterStatus value);

std::string_view ToString(WGPURequestDeviceStatus value);

std::string_view ToString(WGPUSamplerBindingType value);

std::string_view ToString(WGPUStatus value);

std::string_view ToString(WGPUStencilOperation value);

std::string_view ToString(WGPUStorageTextureAccess value);

std::string_view ToString(WGPUStoreOp value);

std::string_view ToString(WGPUSType value);

std::string_view ToString(WGPUSurfaceGetCurrentTextureStatus value);

std::string_view ToString(WGPUTextureAspect value);

std::string_view ToString(WGPUTextureDimension value);

std::string_view ToString(WGPUTextureFormat value);

std::string_view ToString(WGPUTextureSampleType value);

std::string_view ToString(WGPUTextureViewDimension value);

std::string_view ToString(WGPUToneMappingMode value);

std::string_view ToString(WGPUVertexFormat value);

std::string_view ToString(WGPUVertexStepMode value);

std::string_view ToString(WGPUWaitStatus value);

std::string_view ToString(WGPUWGSLLanguageFeatureName value);
} // namespace webgpu
std::ostream& operator<<(std::ostream& out, WGPUAdapterType value);
std::ostream& operator<<(std::ostream& out, WGPUAddressMode value);
std::ostream& operator<<(std::ostream& out, WGPUBackendType value);
std::ostream& operator<<(std::ostream& out, WGPUBlendFactor value);
std::ostream& operator<<(std::ostream& out, WGPUBlendOperation value);
std::ostream& operator<<(std::ostream& out, WGPUBufferBindingType value);
std::ostream& operator<<(std::ostream& out, WGPUBufferMapState value);
std::ostream& operator<<(std::ostream& out, WGPUCallbackMode value);
std::ostream& operator<<(std::ostream& out, WGPUCompareFunction value);
std::ostream& operator<<(std::ostream& out, WGPUCompilationInfoRequestStatus value);
std::ostream& operator<<(std::ostream& out, WGPUCompilationMessageType value);
std::ostream& operator<<(std::ostream& out, WGPUComponentSwizzle value);
std::ostream& operator<<(std::ostream& out, WGPUCompositeAlphaMode value);
std::ostream& operator<<(std::ostream& out, WGPUCreatePipelineAsyncStatus value);
std::ostream& operator<<(std::ostream& out, WGPUCullMode value);
std::ostream& operator<<(std::ostream& out, WGPUDeviceLostReason value);
std::ostream& operator<<(std::ostream& out, WGPUErrorFilter value);
std::ostream& operator<<(std::ostream& out, WGPUErrorType value);
std::ostream& operator<<(std::ostream& out, WGPUFeatureLevel value);
std::ostream& operator<<(std::ostream& out, WGPUFeatureName value);
std::ostream& operator<<(std::ostream& out, WGPUFilterMode value);
std::ostream& operator<<(std::ostream& out, WGPUFrontFace value);
std::ostream& operator<<(std::ostream& out, WGPUIndexFormat value);
std::ostream& operator<<(std::ostream& out, WGPUInstanceFeatureName value);
std::ostream& operator<<(std::ostream& out, WGPULoadOp value);
std::ostream& operator<<(std::ostream& out, WGPUMapAsyncStatus value);
std::ostream& operator<<(std::ostream& out, WGPUMipmapFilterMode value);
std::ostream& operator<<(std::ostream& out, WGPUOptionalBool value);
std::ostream& operator<<(std::ostream& out, WGPUPopErrorScopeStatus value);
std::ostream& operator<<(std::ostream& out, WGPUPowerPreference value);
std::ostream& operator<<(std::ostream& out, WGPUPredefinedColorSpace value);
std::ostream& operator<<(std::ostream& out, WGPUPresentMode value);
std::ostream& operator<<(std::ostream& out, WGPUPrimitiveTopology value);
std::ostream& operator<<(std::ostream& out, WGPUQueryType value);
std::ostream& operator<<(std::ostream& out, WGPUQueueWorkDoneStatus value);
std::ostream& operator<<(std::ostream& out, WGPURequestAdapterStatus value);
std::ostream& operator<<(std::ostream& out, WGPURequestDeviceStatus value);
std::ostream& operator<<(std::ostream& out, WGPUSamplerBindingType value);
std::ostream& operator<<(std::ostream& out, WGPUStatus value);
std::ostream& operator<<(std::ostream& out, WGPUStencilOperation value);
std::ostream& operator<<(std::ostream& out, WGPUStorageTextureAccess value);
std::ostream& operator<<(std::ostream& out, WGPUStoreOp value);
std::ostream& operator<<(std::ostream& out, WGPUSType value);
std::ostream& operator<<(std::ostream& out, WGPUSurfaceGetCurrentTextureStatus value);
std::ostream& operator<<(std::ostream& out, WGPUTextureAspect value);
std::ostream& operator<<(std::ostream& out, WGPUTextureDimension value);
std::ostream& operator<<(std::ostream& out, WGPUTextureFormat value);
std::ostream& operator<<(std::ostream& out, WGPUTextureSampleType value);
std::ostream& operator<<(std::ostream& out, WGPUTextureViewDimension value);
std::ostream& operator<<(std::ostream& out, WGPUToneMappingMode value);
std::ostream& operator<<(std::ostream& out, WGPUVertexFormat value);
std::ostream& operator<<(std::ostream& out, WGPUVertexStepMode value);
std::ostream& operator<<(std::ostream& out, WGPUWaitStatus value);
std::ostream& operator<<(std::ostream& out, WGPUWGSLLanguageFeatureName value);
