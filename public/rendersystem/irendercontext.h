//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A render context: records draw, copy, compute and barrier commands of one thread
// into a command list of the render device.
//
//=============================================================================//

#ifndef IRENDERCONTEXT_H
#define IRENDERCONTEXT_H

#ifdef _WIN32
#pragma once
#endif

#include <climits>
#include <cstdarg>
#include <functional>
#include <memory>

#include "tier0/platform.h"
#include "tier0/basetypes.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"
#include "rendersystem/irenderdevice.h"
#include "materialsystem2/renderattributes.h"

class IRenderDevice;
class IMaterialMode;
class IBarrierHelper;
class IDeviceThreadCallback;
struct RenderViewport_t;
struct RenderOpacityMicromapBuildEntry_t;

FORWARD_DECLARE_HANDLE( DynamicVertexBufferHandle_t );
FORWARD_DECLARE_HANDLE( DynamicIndexBufferHandle_t );
FORWARD_DECLARE_HANDLE( RenderSemaphoreHandle_t );

enum RenderClearFlags_t : int
{
	RENDER_CLEAR_FLAGS_CLEAR_COLOR0 = 0x1,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR1 = 0x2,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR2 = 0x4,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR3 = 0x8,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR4 = 0x10,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR5 = 0x20,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR6 = 0x40,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR7 = 0x80,
	RENDER_CLEAR_FLAGS_CLEAR_COLOR = 0xFF,
	RENDER_CLEAR_FLAGS_CLEAR_DEPTH = 0x100,
	RENDER_CLEAR_FLAGS_CLEAR_STENCIL = 0x200
};

enum RsFilter_t : int;
enum RsTextureAddressMode_t : int;
enum RsComparison_t : uint8;

// Neither the Vulkan nor the Direct3D 11 context acts on the hint
enum RenderTilingModeHint_t : int
{
	RENDER_TILING_MODE_DONT_CARE = 0,
	RENDER_TILING_MODE_CPU_OPTIMIZED = 1,
	RENDER_TILING_MODE_GPU_OPTIMIZED = 2,
	RENDER_TILING_MODE_DIRECT_TO_FRAMEBUFFER = 3
};

enum RenderPrimitiveType_t : int
{
	RENDER_PRIM_POINTS = 0,
	RENDER_PRIM_LINES = 1,
	RENDER_PRIM_LINES_WITH_ADJACENCY = 2,
	RENDER_PRIM_LINE_STRIP = 3,
	RENDER_PRIM_LINE_STRIP_WITH_ADJACENCY = 4,
	RENDER_PRIM_TRIANGLES = 5,
	RENDER_PRIM_TRIANGLES_WITH_ADJACENCY = 6,
	RENDER_PRIM_TRIANGLE_STRIP = 7,
	RENDER_PRIM_TRIANGLE_STRIP_WITH_ADJACENCY = 8,
	RENDER_PRIM_INSTANCED_QUADS = 9,
	RENDER_PRIM_HETEROGENOUS = 10,
	RENDER_PRIM_COMPUTE_SHADER = 11,
	RENDER_PRIM_MESH_SHADER = 12,

	RENDER_PRIM_TYPE_COUNT
};

// Neither the Vulkan nor the Direct3D 11 context reads the flags
enum CopyTextureFlags_t : int
{
	COPY_TEXTURE_FLAGS_FLIP_X = 0x1,
	COPY_TEXTURE_FLAGS_FLIP_Y = 0x2
};

// One texture, UAV or buffer of BindMipLevelOfTextures / BindUnordedAccessViews
struct bind_resource_list_t
{
	HRenderTexture m_texture;
	RenderBufferHandle_t m_buffer;

	union
	{
		struct
		{
			// Streaming request for the texture
			uint16 m_nRequiredTextureSize;
			RenderColorSpace_t m_nColorSpace;
			RenderTextureDimension_t m_nTextureDim;
		} m_textureBindParams;

		struct
		{
			uint32 m_nInitialHiddenCounterValue;
		} m_uavBindParams;
	};

	// -1 binds every mip level
	int8 m_nMipLevelToBind;

	// Binds m_buffer instead of m_texture
	bool m_bBindBuffer;

	// Named in the errors about the binding
	const char *m_szDebugParamName;
};

// One vertex shader input, matched to the layout fields by m_pSemantic
struct VsInputSignatureElement_t
{
	char m_pName[ 64 ];
	char m_pSemantic[ 64 ];
	char m_pD3DSemanticName[ 64 ];
	int m_nD3DSemanticIndex;
};

class CVsInputSignatureVector : public CUtlVector< VsInputSignatureElement_t >
{
};

// Prebuilt rasterizer states
enum RenderCullMode_t : int
{
	RENDER_CULLMODE_CULL_BACKFACING = 0,
	RENDER_CULLMODE_CULL_FRONTFACING = 1,
	RENDER_CULLMODE_CULL_NONE = 2
};

// Prebuilt blend states
enum RenderBlendMode_t : int
{
	RENDER_BLEND_NONE = 0,
	RENDER_BLEND_NOPIXELWRITE = 1,
	RENDER_BLEND_RGBAPIXELWRITE = 2,
	RENDER_BLEND_ALPHABLENDING = 3,
	RENDER_BLEND_ADDITIVE_ON_ALPHA = 4,
	RENDER_BLEND_ADDITIVE = 5,
	RENDER_BLEND_MULTIPLY = 6,

	RENDER_BLEND_NUM_BUILTIN_MODES
};

// Prebuilt depth-stencil states
enum RenderZBufferMode_t : int
{
	RENDER_ZBUFFER_NONE = 0,
	RENDER_ZBUFFER_ZTEST_AND_WRITE = 1,
	RENDER_ZBUFFER_ZTEST_NO_WRITE = 2,
	RENDER_ZBUFFER_ZTEST_GREATER_AND_WRITE = 3,
	RENDER_ZBUFFER_ZTEST_GREATER_NO_WRITE = 4,
	RENDER_ZBUFFER_ZTEST_EQUAL_NO_WRITE = 5,
	RENDER_ZBUFFER_NONE_STENCIL_TEST_NOTEQUAL = 6,
	RENDER_ZBUFFER_ZTEST_AND_WRITE_STENCIL_SET1 = 7,
	RENDER_ZBUFFER_ZTEST_NO_WRITE_STENCIL_TEST_NOTEQUAL_SET0 = 8,
	RENDER_ZBUFFER_ZTEST_GREATER_NO_WRITE_STENCIL_TEST_NOTEQUAL_SET0 = 9,
	RENDER_ZBUFFER_ZTEST_NO_WRITE_STENCIL_TEST_EQUAL_1_NOSET = 10,
	RENDER_ZBUFFER_ZTEST_GREATER_NO_WRITE_STENCIL_TEST_EQUAL_1_NOSET = 11,
	RENDER_ZBUFFER_ZTEST_NO_WRITE_STENCIL_TEST_NOTEQUAL_0_NOSET = 12,
	RENDER_ZBUFFER_ZTEST_GREATER_NO_WRITE_STENCIL_TEST_NOTEQUAL_0_NOSET = 13,

	RENDER_ZBUFFER_NUM_BUILTIN_MODES
};

enum RenderImageLayout_t : int
{
	RENDER_IMAGE_LAYOUT_UNDEFINED = 0,
	RENDER_IMAGE_LAYOUT_GENERAL = 1,
	RENDER_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL = 2,
	RENDER_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL = 3,
	RENDER_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL = 4,
	RENDER_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL = 5,
	RENDER_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL = 6,
	RENDER_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL = 7,

	// The layout of a swap chain image handed to the presentation engine
	RENDER_IMAGE_LAYOUT_PRESENT_SRC = 8
};

// Pipeline stages a barrier waits for or blocks
enum RenderBarrierPipelineStageFlags_t : int
{
	RENDER_BARRIER_STAGE_DRAW_INDIRECT_BIT = 0x1,
	RENDER_BARRIER_STAGE_INDEX_INPUT_BIT = 0x2,
	RENDER_BARRIER_STAGE_VERTEX_ATTRIBUTE_INPUT_BIT = 0x4,
	RENDER_BARRIER_STAGE_PRE_RASTERIZATION_SHADERS_BIT = 0x8,
	RENDER_BARRIER_STAGE_FRAGMENT_SHADER_BIT = 0x10,
	RENDER_BARRIER_STAGE_EARLY_FRAGMENT_TESTS_BIT = 0x20,
	RENDER_BARRIER_STAGE_LATE_FRAGMENT_TESTS_BIT = 0x40,
	RENDER_BARRIER_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT = 0x80,
	RENDER_BARRIER_STAGE_COMPUTE_SHADER_BIT = 0x100,
	RENDER_BARRIER_STAGE_ALL_GRAPHICS_BIT = 0x200,
	RENDER_BARRIER_STAGE_RAY_TRACING_SHADER_BIT = 0x400,
	RENDER_BARRIER_STAGE_COMMAND_PREPROCESS_BIT = 0x800,
	RENDER_BARRIER_STAGE_COPY_BIT = 0x1000,
	RENDER_BARRIER_STAGE_RESOLVE_BIT = 0x2000,
	RENDER_BARRIER_STAGE_BLIT_BIT = 0x4000,
	RENDER_BARRIER_STAGE_CLEAR_BIT = 0x8000,
	RENDER_BARRIER_STAGE_CONDITIONAL_RENDERING_BIT = 0x10000,
	RENDER_BARRIER_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT = 0x20000,
	RENDER_BARRIER_STAGE_ACCELERATION_STRUCTURE_COPY_BIT = 0x40000,
	RENDER_BARRIER_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT = 0x80000,
	RENDER_BARRIER_STAGE_MESH_SHADER_BIT = 0x100000
};

// Memory accesses a barrier makes available or visible
enum RenderBarrierAccessFlags_t : int
{
	RENDER_BARRIER_ACCESS_INDIRECT_COMMAND_READ_BIT = 0x1,
	RENDER_BARRIER_ACCESS_INDEX_READ_BIT = 0x2,
	RENDER_BARRIER_ACCESS_VERTEX_ATTRIBUTE_READ_BIT = 0x4,
	RENDER_BARRIER_ACCESS_UNIFORM_READ_BIT = 0x8,
	RENDER_BARRIER_ACCESS_SHADER_SAMPLED_READ_BIT = 0x10,
	RENDER_BARRIER_ACCESS_SHADER_STORAGE_READ_BIT = 0x20,
	RENDER_BARRIER_ACCESS_INPUT_ATTACHMENT_READ_BIT = 0x40,
	RENDER_BARRIER_ACCESS_SHADER_WRITE_BIT = 0x80,
	RENDER_BARRIER_ACCESS_COLOR_ATTACHMENT_READ_BIT = 0x100,
	RENDER_BARRIER_ACCESS_COLOR_ATTACHMENT_WRITE_BIT = 0x200,
	RENDER_BARRIER_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT = 0x400,
	RENDER_BARRIER_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT = 0x800,
	RENDER_BARRIER_ACCESS_TRANSFER_READ_BIT = 0x1000,
	RENDER_BARRIER_ACCESS_TRANSFER_WRITE_BIT = 0x2000,
	RENDER_BARRIER_ACCESS_COMMAND_PREPROCESS_READ_BIT = 0x4000,
	RENDER_BARRIER_ACCESS_COMMAND_PREPROCESS_WRITE_BIT = 0x8000,
	RENDER_BARRIER_ACCESS_CONDITIONAL_RENDERING_READ_BIT = 0x10000,
	RENDER_BARRIER_ACCESS_ACCELERATION_STRUCTURE_READ_BIT = 0x20000,
	RENDER_BARRIER_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT = 0x40000,
	RENDER_BARRIER_ACCESS_MEMORY_WRITE_BIT = 0x80000,
	RENDER_BARRIER_ACCESS_MEMORY_READ_BIT = 0x100000,
	RENDER_BARRIER_ACCESS_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT = 0x200000
};

struct RenderClearInfo_t
{
	const Vector4D *m_pClearColorArray;
	int m_nNumColors;

	// RenderClearFlags_t
	int m_nFlags;

	int m_nStencilBitToCheck;
	int m_nStencilComparisonValue;
};

struct LockDesc_t
{
	void *m_pMemory;
};

struct DynamicLockDesc_t : public LockDesc_t
{
	int m_nStartOffsetInBytes;
};

// An array of equally sized elements in dynamic constant memory. The stride follows the base in its
// tail padding where the ABI allows it (12 on Linux, 16 on Windows).
struct DynamicConstantBufferElementsLockDesc_t : public DynamicLockDesc_t
{
	uint32 m_nElementStride;
};

struct RenderMultiDrawIndexedInfo_t
{
	uint32 m_nFirstIndex;
	uint32 m_nIndexCount;
	int32 m_nVertexOffset;
};

// Global memory barrier
struct RenderMemoryBarrier_t
{
	RenderBarrierPipelineStageFlags_t m_nSrcStage;
	RenderBarrierPipelineStageFlags_t m_nDstStage;
	RenderBarrierAccessFlags_t m_nSrcFlags;
	RenderBarrierAccessFlags_t m_nDstFlags;
};

struct RenderUAVBarrier_t
{
	HRenderTexture m_hUAV;
	RenderBarrierPipelineStageFlags_t m_nSrcStage;
	RenderBarrierPipelineStageFlags_t m_nDstStage;
	RenderBarrierAccessFlags_t m_nSrcFlags;
	RenderBarrierAccessFlags_t m_nDstFlags;
	int32 m_nBaseMipLevel;
	int32 m_nNumMipLevel;
	RenderImageLayout_t m_nImageLayout;
};

struct RenderBufferBarrier_t
{
	RenderBufferHandle_t m_hBuffer;
	RenderBarrierPipelineStageFlags_t m_nSrcStage;
	RenderBarrierPipelineStageFlags_t m_nDstStage;
	RenderBarrierAccessFlags_t m_nSrcFlags;
	RenderBarrierAccessFlags_t m_nDstFlags;
};

// Moves a texture into a layout
struct RenderTextureBarrier_t
{
	HRenderTexture m_hTexture;
	RenderImageLayout_t m_nLayout;
};

// Every kind of barrier in one call; the textures of the last list only flush the work still pending on them
struct RenderResourceBarrierDesc_t
{
	int m_nTextureBarrierCount;
	const RenderTextureBarrier_t *m_pTextureBarriers;
	int m_nUAVBarrierCount;
	const RenderUAVBarrier_t *m_pUAVBarriers;
	int m_nBufferBarrierCount;
	const RenderBufferBarrier_t *m_pBufferBarriers;
	int m_nMemoryBarrierCount;
	const RenderMemoryBarrier_t *m_pMemoryBarriers;
	int m_nFlushTextureCount;
	const HRenderTexture *m_pFlushTextures;
};

enum RaytraceGeometryFlags_t : uint8
{
	RAYTRACE_GEOMETRY_FLAGS_NONE = 0,
	RAYTRACE_GEOMETRY_FLAGS_OPAQUE = 0x1,
	RAYTRACE_GEOMETRY_FLAGS_NO_DUPLICATE_ANY_HIT = 0x2
};

// Triangle geometry of a bottom level acceleration structure build
struct RenderBLASGeometry_t
{
	RenderBufferHandle_t m_hVertexBuffer;
	RenderBufferHandle_t m_hIndexBuffer;
	uint32 m_nVertexStrideInBytes;
	uint32 m_nVertexCount;
	uint32 m_nPrimitiveCount;

	// 2 for 16-bit indices, otherwise 32-bit
	uint32 m_nIndexSizeInBytes;
	uint32 m_nVertexBufferOffsetInBytes;
	uint32 m_nIndexBufferOffsetInBytes;
	RaytraceGeometryFlags_t m_nFlags;
	char m_szGeometryName[ 64 ];

	// Optional opacity micromap of the triangles
	RenderOpacityMicromapHandle_t m_hOpacityMicromap;
	int32 m_nOpacityMicromapBaseTriangle;

	// 4 for 32-bit micromap indices, 2 for 16-bit, anything else uses no index buffer
	uint8 m_nOpacityMicromapIndexSizeInBytes;
	uint32 m_nOpacityMicromapIndexStrideInBytes;
	RenderBufferHandle_t m_hOpacityMicromapIndexBuffer;
};

// One entry of BuildBLASBatch
struct RenderBLASBuildEntry_t
{
	RenderBLASHandle_t m_hBLAS;
	const RenderBLASGeometry_t *m_pGeometries;
	int m_nGeometryCount;

	// Refits the existing structure instead of a full build
	bool m_bUpdate;

	// Allocated by the context when null
	RenderBufferHandle_t m_hScratchBuffer;
	uint32 m_nScratchBufferOffset;
};

enum RenderDebugAnnotationType_t : int8
{
	RENDER_DEBUG_ANNOTATION_BOOL = 0,
	RENDER_DEBUG_ANNOTATION_FLOAT = 1,
	RENDER_DEBUG_ANNOTATION_INT32 = 2,
	RENDER_DEBUG_ANNOTATION_UINT64 = 3,
	RENDER_DEBUG_ANNOTATION_STRING = 4,
	RENDER_DEBUG_ANNOTATION_FLOAT4 = 5,
	RENDER_DEBUG_ANNOTATION_API_OBJECT = 6,
	RENDER_DEBUG_ANNOTATION_EMPTY = 7
};

// A named value attached to recorded commands or to a graphics API object for frame debuggers
struct RenderDebugAnnotation_t
{
	CUtlString m_key;

	union
	{
		bool m_bValue;
		float m_flValue;
		int32 m_nValue;
		uint64 m_nUInt64Value;

		// The string buffer of a CUtlString, owned by the annotation
		char *m_pszValue;

		float m_flValues[ 4 ];
		void *m_pAPIObject;
	};

	RenderDebugAnnotationType_t m_nType;
};

using RenderDebugAnnotationsFunc_t = std::function< CUtlVector< RenderDebugAnnotation_t >() >;

//-----------------------------------------------------------------------------
// 1008 bytes on both platforms, 16-byte aligned. Slots 120 and 121 have empty default bodies; the
// destructor follows SetFragmentShadingRate and BindIndexBufferWithIndexSize comes after it. On Linux
// derived classes start their own members at 1000, in the tail of this class.
//-----------------------------------------------------------------------------
abstract_class IRenderContext
{
public:
	// The low bits say what was cleared, the high bits what render state the clear changed
	enum ClearSubrectResult_t : int
	{
		k_EClearedError = 0,
		k_EClearedNone = 1,
		k_EClearedSubrect = 2,
		k_EClearedTarget = 3,
		k_EClearedChangedRenderState = INT_MIN,
		k_EClearedSetTargetViewport = 0x40000000,
		k_EClearedSetSubrectViewport = 0x20000000
	};

	virtual void SetStatesToDefault( uint32 nFlags, uint32 nStateMask ) = 0;
	virtual void BindRenderTargets( const RenderTargetDesc_t &desc ) = 0;
	virtual void ResolveDepthStencilTarget( Rect_t *pSrcRect, int nDstX, int nDstY, HRenderTexture hDst ) = 0;
	virtual void ResolveRenderTarget( int nColorTarget, Rect_t *pSrcRect, int nDstX, int nDstY, HRenderTexture hDst ) = 0;
	virtual void Clear( const RenderClearInfo_t &info ) = 0;
	virtual void ClearUnorderedAccessViewUint( HRenderTexture hTexture, int nMipLevel, const uint32 *pValues ) = 0;
	virtual void ClearUnorderedAccessViewFloat( HRenderTexture hTexture, int nMipLevel, const float *pValues ) = 0;
	virtual void DiscardRenderTarget( RenderClearFlags_t nFlags, uint nColorTargetMask ) = 0;
	virtual void SetTilingModeHint( RenderTilingModeHint_t nHint ) = 0;

	// bForceSubrect clears the subrect even when it covers the whole target
	virtual ClearSubrectResult_t ClearSubrect( const RenderClearInfo_t &info, int nX, int nY, int nWidth, int nHeight, bool bForceSubrect ) = 0;

	virtual void Submit() = 0;
	virtual CDisplayList *DetachCommandList() = 0;
	virtual void DependsOn( CDependencyDescriptor *pDependency ) = 0;
	virtual void Satisfies( CDependencyDescriptor *pDependency ) = 0;
	virtual void GetViewport( RenderViewport_t *pViewport, int nIndex ) = 0;
	virtual void SetViewports( int nCount, const RenderViewport_t *pViewports ) = 0;
	virtual void SetScissorRects( int nCount, const Rect_t *pRects ) = 0;
	virtual void BindVertexShader( RenderShaderHandle_t hShader, RenderInputLayout_t hLayout, const CVsInputSignatureVector *pInputSignature ) = 0;
	virtual void BindShader( RenderShaderType_t nType, RenderShaderHandle_t hShader ) = 0;
	virtual void BindTexture( int nSlot, HRenderTexture hTexture, RenderTextureDimension_t nDimension, RenderShaderType_t nShaderType, RenderColorSpace_t nColorSpace, int nArraySlice ) = 0;
	virtual void BindMipLevelOfTexture( int nSlot, HRenderTexture hTexture, int nMipLevel, RenderTextureDimension_t nDimension, RenderShaderType_t nShaderType, RenderColorSpace_t nColorSpace, int nArraySlice ) = 0;
	virtual void BindMipLevelOfTextures( int nFirstSlot, int nCount, bind_resource_list_t *pResources, RenderShaderType_t nShaderType ) = 0;
	virtual void BindUnordedAccessViews( int nFirstSlot, int nCount, bind_resource_list_t *pResources, RenderShaderType_t nShaderType ) = 0;
	virtual void PrepareTextureForUse( HRenderTexture hTexture, RenderColorSpace_t nColorSpace, int nMipLevel, int nArraySlice ) = 0;
	virtual void SetSamplerStatePS( int nSlot, RsFilter_t nFilter, RsTextureAddressMode_t nAddressU, RsTextureAddressMode_t nAddressV, RsTextureAddressMode_t nAddressW, RsComparison_t nComparison ) = 0;
	virtual void SetSamplerStateVS( int nSlot, RsFilter_t nFilter, RsTextureAddressMode_t nAddressU, RsTextureAddressMode_t nAddressV, RsTextureAddressMode_t nAddressW, RsComparison_t nComparison ) = 0;
	virtual void SetSamplerState( int32 nSlot, const CSamplerStateDesc *pDesc, RenderShaderType_t nShaderType ) = 0;
	virtual void SetSamplerStates( int nFirstSlot, int nCount, const CSamplerStateDesc *pDescs, RenderShaderType_t nShaderType ) = 0;
	virtual void BindDescriptorSets( int32 nFirstSet, int32 nCount, const RenderDescriptorSetHandle_t *pSets, const int32 *pDynamicOffsetCounts, const uint32 **ppDynamicOffsets ) = 0;
	virtual RenderDescriptorSetHandle_t FillDynamicDescriptorSet( RenderDescriptorSetHandle_t hLayoutSet, int32 nBindingCount, const RenderDescriptorBinding_t *pBindings, bool bCompute ) = 0;
	virtual void SetConstantBufferData( ConstantBufferHandle_t hBuffer, const void *pData, uint32 nSize ) = 0;
	virtual void SetConstantBufferViewsData( ConstantBufferHandle_t hBuffer, uint32 nFirstView, uint32 nViewCount, const void *const *ppData, uint32 nViewSize ) = 0;
	virtual ConstantBufferHandle_t LockDynamicConstantBuffer( uint32 nSize, DynamicLockDesc_t *pDesc ) = 0;
	virtual void UnlockDynamicConstantBuffer( ConstantBufferHandle_t hBuffer, uint32 nSize ) = 0;

	// Allocates nElementCount zeroed elements of nElementSize bytes from the dynamic constant memory, one
	// constant buffer per element
	virtual ConstantBufferHandle_t LockDynamicConstantBufferElements( uint32 nElementSize, int nElementCount, DynamicConstantBufferElementsLockDesc_t *pDesc ) = 0;

	// Uploads the first nCount elements
	virtual void UnlockDynamicConstantBufferElements( ConstantBufferHandle_t hBuffer, int nCount ) = 0;

	virtual void BindConstantBuffer( RenderShaderType_t nShaderType, ConstantBufferHandle_t hBuffer, int nSlot ) = 0;
	virtual void BindConstantBufferView( RenderShaderType_t nShaderType, ConstantBufferHandle_t hBuffer, uint32 nView, int nSlot ) = 0;
	virtual void PushConstants( const void *pData, uint32 nSize ) = 0;
	virtual RsRasterizerStateHandle_t FindOrCreateRasterizerState( const RsRasterizerStateDesc_t *pDesc ) = 0;
	virtual void SetRasterizerState( RsRasterizerStateHandle_t hState ) = 0;
	virtual void SetOverrideRasterizerState( RsRasterizerStateHandle_t hState ) = 0;
	virtual RsDepthStencilStateHandle_t FindOrCreateDepthStencilState( const RsDepthStencilStateDesc_t *pDesc ) = 0;
	virtual void SetDepthStencilState( RsDepthStencilStateHandle_t hState, uint32 nStencilRef ) = 0;
	virtual void SetOverrideDepthStencilState( RsDepthStencilStateHandle_t hState, uint32 nStencilRef ) = 0;
	virtual RsBlendStateHandle_t FindOrCreateBlendState( const RsBlendStateDesc_t *pDesc ) = 0;
	virtual void SetBlendState( RsBlendStateHandle_t hState, const float *pBlendFactor, uint32 nSampleMask ) = 0;
	virtual void SetOverrideBlendState( RsBlendStateHandle_t hState, const float *pBlendFactor, uint32 nSampleMask ) = 0;
	virtual void SetCullMode( RenderCullMode_t nMode ) = 0;
	virtual void FlipHandedness( bool bFlip ) = 0;
	virtual void SetBlendMode( RenderBlendMode_t nMode, const float *pBlendFactor ) = 0;
	virtual void SetZBufferMode( RenderZBufferMode_t nMode ) = 0;
	virtual void GetMaxToRender( int nVertexSize, int nIndexSize, int *pMaxVerts, int *pMaxIndices ) = 0;
	virtual RenderInputLayout_t GetInputLayoutForVertexBuffer( VertexBufferHandle_t hBuffer ) = 0;
	virtual DynamicVertexBufferHandle_t LockDynamicVertexBuffer( const BufferDesc_t &desc, DynamicLockDesc_t *pDesc ) = 0;
	virtual void UnlockDynamicVertexBuffer( DynamicVertexBufferHandle_t hBuffer, int nCount ) = 0;
	virtual DynamicIndexBufferHandle_t LockDynamicIndexBuffer( const BufferDesc_t &desc, DynamicLockDesc_t *pDesc ) = 0;
	virtual void UnlockDynamicIndexBuffer( DynamicIndexBufferHandle_t hBuffer, int nCount ) = 0;
	virtual RenderBufferHandle_t LockDynamicGPUBuffer( const BufferDesc_t &desc, RenderBufferFlags_t nFlags, ImageFormat nFormat, DynamicLockDesc_t *pDesc ) = 0;
	virtual void UnlockDynamicGPUBuffer( RenderBufferHandle_t hBuffer, int nCount ) = 0;
	virtual bool LockIndexBuffer( IndexBufferHandle_t hBuffer, int nSize, LockDesc_t *pDesc ) = 0;
	virtual void UnlockIndexBuffer( IndexBufferHandle_t hBuffer, int nSize, LockDesc_t *pDesc ) = 0;
	virtual bool LockVertexBuffer( VertexBufferHandle_t hBuffer, int nSize, LockDesc_t *pDesc ) = 0;
	virtual void UnlockVertexBuffer( VertexBufferHandle_t hBuffer, int nSize, LockDesc_t *pDesc ) = 0;
	virtual bool LockVertexBufferRegion( VertexBufferHandle_t hBuffer, int32 nOffset, int32 nSize, LockDesc_t *pDesc ) = 0;
	virtual void UnlockVertexBufferRegion( VertexBufferHandle_t hBuffer, int32 nOffset, int32 nSize, LockDesc_t *pDesc ) = 0;
	virtual bool LockIndexBufferRegion( IndexBufferHandle_t hBuffer, int32 nOffset, int32 nSize, LockDesc_t *pDesc ) = 0;
	virtual void UnlockIndexBufferRegion( IndexBufferHandle_t hBuffer, int32 nOffset, int32 nSize, LockDesc_t *pDesc ) = 0;
	virtual void SetVertexData( VertexBufferHandle_t hBuffer, const void *pData, int nOffset, int nSize ) = 0;
	virtual void SetIndexData( IndexBufferHandle_t hBuffer, const void *pData, int nOffset, int nSize ) = 0;
	virtual bool BindIndexBuffer( IndexBufferHandle_t hBuffer, int nOffset ) = 0;
	virtual bool BindIndexBuffer( DynamicIndexBufferHandle_t hBuffer, int nOffset ) = 0;
	virtual bool BindIndexBuffer( RenderBufferHandle_t hBuffer, int nIndexSize, int nOffset ) = 0;
	virtual bool BindVertexBuffer( int nSlot, VertexBufferHandle_t hBuffer, int nOffset, int nStride ) = 0;
	virtual bool BindVertexBuffer( int nSlot, DynamicVertexBufferHandle_t hBuffer, int nOffset, int nStride ) = 0;
	virtual bool BindVertexBuffer( int nSlot, RenderBufferHandle_t hBuffer, int nOffset, int nStride ) = 0;
	virtual void SetTextureData( HRenderTexture hTexture, const CTextureDesc *pDesc, const void *pData, int nDataSize, int nMipLevel, const Rect3D_t *pRect, uint32 nFlags, const DataRecycleDelegate_t *pRecycle ) = 0;
	// A negative nMipLevel reads the top level
	virtual void ReadTexturePixels( HRenderTexture hTexture, std::shared_ptr< IReadTexturePixelsCallback > pCallback, uint32 nArraySlice, int nMipLevel, const Rect_t *pSrcRect ) = 0;

	// Hands finished readbacks to their callbacks
	virtual void ProcessAsyncReadbacks() = 0;

	virtual void ReadBuffer( RenderBufferHandle_t hBuffer, std::shared_ptr< IReadBufferCallback > pCallback, uint32 nOffset, uint32 nSize ) = 0;

	// Poll the request through the device
	virtual RenderReadRequest_t *QueuePolledBufferReadback( RenderBufferHandle_t hBuffer, uint32 nOffset, uint32 nSize ) = 0;

	// The size to read is taken from hSizeBuffer at nSizeOffset on the GPU
	virtual void ReadBufferIndirect( RenderBufferHandle_t hBuffer, uint32 nOffset, RenderBufferHandle_t hSizeBuffer, uint32 nSizeOffset, std::shared_ptr< IReadBufferCallback > pCallback ) = 0;
	virtual void GenerateMipMaps( HRenderTexture hTexture ) = 0;
	virtual void CopyTexture( HRenderTexture hDst, HRenderTexture hSrc, Rect_t *pSrcRect, int nDstX, int nDstY, uint nSrcMip, uint nSrcSlice, uint nDstMip, uint nDstSlice, CopyTextureFlags_t nFlags ) = 0;
	virtual void CopyFromVolumeTexture( HRenderTexture hDst, HRenderTexture hSrc, Rect3D_t *pSrcRect, int nDstX, int nDstY, int nDstZ, uint nSrcMip, uint nSrcSlice, uint nDstMip, uint nDstSlice, CopyTextureFlags_t nFlags ) = 0;

	// The two shorter forms copy the whole source buffer
	virtual void CopyBuffer( VertexBufferHandle_t hDst, uint32 nDstOffset, VertexBufferHandle_t hSrc ) = 0;
	virtual void CopyBuffer( RenderBufferHandle_t hDst, uint32 nDstOffset, RenderBufferHandle_t hSrc ) = 0;
	virtual void CopyBuffer( RenderBufferHandle_t hDst, uint32 nDstOffset, RenderBufferHandle_t hSrc, uint32 nSrcOffset, uint64 nSize ) = 0;

	virtual void CopyFallbackTextureData() = 0;
	virtual void Draw( RenderPrimitiveType_t nPrimitive, int nFirstVertex, int nVertexCount ) = 0;
	virtual void DrawInstanced( RenderPrimitiveType_t nPrimitive, int nFirstVertex, int nVertexCount, int nInstanceCount ) = 0;
	virtual void DrawIndexed( RenderPrimitiveType_t nPrimitive, int nFirstIndex, int nIndexCount, int nMaxVertexCount, int nBaseVertex ) = 0;
	virtual void DrawIndexedInstanced( RenderPrimitiveType_t nPrimitive, int nFirstIndex, int nIndexCount, int nMaxVertexCount, int nBaseVertex, int nInstanceCount, uint nFirstInstance ) = 0;
	virtual void MultiDrawIndexed( RenderPrimitiveType_t nPrimitive, int nCount, const RenderMultiDrawIndexedInfo_t *pInfos, uint32 nStride, uint32 nFirstInstance, int nMaxVertexCount ) = 0;
	virtual void DrawInstancedIndirect( RenderPrimitiveType_t nPrimitive, RenderBufferHandle_t hArgs, uint32 nOffset ) = 0;
	virtual void DrawIndexedInstancedIndirect( RenderPrimitiveType_t nPrimitive, RenderBufferHandle_t hArgs, uint32 nOffset ) = 0;
	virtual void MultiDrawIndexedInstancedIndirect( RenderPrimitiveType_t nPrimitive, uint32 nDrawCount, RenderBufferHandle_t hArgs, uint32 nOffset ) = 0;
	virtual void MultiDrawIndexedInstancedIndirectCount( RenderPrimitiveType_t nPrimitive, RenderBufferHandle_t hArgs, uint32 nOffset, uint32 nMaxDrawCount, RenderBufferHandle_t hCount, uint32 nCountOffset ) = 0;
	virtual void DispatchComputeShader( uint32 nX, uint32 nY, uint32 nZ ) = 0;
	virtual void DispatchComputeShaderIndirect( RenderBufferHandle_t hArgs, uint32 nOffset ) = 0;

	virtual void BuildBLASBatch( int nCount, const RenderBLASBuildEntry_t *pEntries ) = 0;

	virtual void BuildBLAS( RenderBLASHandle_t hBLAS ) = 0;

	// Builds the compacted copy of the structure
	virtual void CompactBLAS( RenderBLASHandle_t hBLAS ) = 0;

	// The instances go to hInstanceBuffer at nInstanceBufferOffset, or to a buffer of the structure when it is null
	virtual void BuildTLAS( RenderTLASHandle_t hTLAS, const TLASInstance_t *pInstances, int nInstanceCount, RenderBufferHandle_t hInstanceBuffer, uint32 nInstanceBufferOffset ) = 0;
	virtual void BindRayTracingPipeline( RenderRayTracePipelineHandle_t hPipeline ) = 0;
	virtual void UpdateRayTraceShaderBindingTable( IRaytraceShaderBindingTable *pTable ) = 0;
	virtual void TraceRays( IRaytraceShaderBindingTable *pTable, uint32 nWidth, uint32 nHeight, uint32 nDepth ) = 0;
	virtual void TraceRaysIndirect( IRaytraceShaderBindingTable *pTable, RenderBufferHandle_t hArgs, uint32 nOffset ) = 0;

	// Builds several opacity micromaps at once
	virtual void BuildOpacityMicromapBatch( int nCount, const RenderOpacityMicromapBuildEntry_t *pEntries ) = 0;

	// Fills the buffer with nValue between two barriers: the first pair orders the fill after earlier use,
	// the second orders later use after the fill
	virtual void FillGPUBuffer( RenderBufferHandle_t hBuffer, uint32 nValue, RenderBarrierAccessFlags_t nSrcFlags, RenderBarrierPipelineStageFlags_t nSrcStage, RenderBarrierAccessFlags_t nDstFlags, RenderBarrierPipelineStageFlags_t nDstStage ) = 0;
	virtual void SetGPUBufferData( RenderBufferHandle_t hBuffer, const void *pData, uint32 nSize, uint32 nOffset ) = 0;
	virtual void Flush() = 0;
	virtual void ForceFlushGPU() = 0;
	virtual void ForceDeviceLost() = 0;
	virtual IRenderDevice *GetDevice() = 0;
	virtual void BeginPixEvent( Color color, const char *pszName ) = 0;
	virtual void BeginPixEvent( const char *pszName ) = 0;
	virtual void EndPixEvent() = 0;
	virtual void PixSetMarker( Color color, const char *pszName ) = 0;
	virtual void PixSetMarker( const char *pszName ) = 0;

	// Annotations for frame debuggers: on the recorded commands (bClear drops the earlier ones), or on a
	// graphics API object. Only built when a frame debugger is attached.
	virtual void SetDebugAnnotations( const RenderDebugAnnotationsFunc_t &fnAnnotations, bool bClear ) {}
	virtual void SetDebugAnnotations( void *pAPIObject, const RenderDebugAnnotationsFunc_t &fnAnnotations ) {}

	virtual void BeginQuery( RenderQueryHandle_t hQuery ) = 0;
	virtual void EndQuery( RenderQueryHandle_t hQuery ) = 0;
	virtual void SetDepthBoundsTestEnabled( bool bEnabled ) = 0;
	virtual void SetDepthBounds( float flMin, float flMax ) = 0;
	virtual std::unique_ptr< IBarrierHelper > GetBarrierHelper() = 0;
	virtual void TextureBarrier( int32 nCount, const HRenderTexture *pTextures, const RenderImageLayout_t *pLayouts, bool bDiscard ) = 0;
	virtual void UAVBarrier( int32 nCount, const RenderUAVBarrier_t *pBarriers ) = 0;
	virtual void BufferBarrier( int32 nCount, const RenderBufferBarrier_t *pBarriers ) = 0;

	virtual void GlobalMemoryBarrier( int nCount, const RenderMemoryBarrier_t *pBarriers ) = 0;

	// Moves the textures from an undefined layout, dropping their contents
	virtual void DiscardTexturesToLayouts( int nCount, const HRenderTexture *pTextures, const RenderImageLayout_t *pLayouts ) = 0;

	// Flushes the work still pending on the textures
	virtual void FlushPendingTextureWork( int nCount, const HRenderTexture *pTextures ) = 0;

	virtual void ResourceBarriers( const RenderResourceBarrierDesc_t *pDesc ) = 0;

	// A stack of boolean state; the top is handed to the buffer fills and uploads recorded meanwhile
	virtual void PushStateFlag( bool bValue ) = 0;
	virtual void PopStateFlag() = 0;

	virtual void SetDebugFlag( RenderDebugFlag_t nFlag, bool bEnabled ) = 0;
	virtual void SetDebugString( const char *pszFormat, ... ) = 0;
	virtual void VaSetDebugString( const char *pszFormat, va_list args ) = 0;
	virtual const char *GetDebugString() = 0;
	virtual void QueueDeviceThreadCallback( IDeviceThreadCallback *pCallback ) = 0;
	virtual RenderSemaphoreHandle_t SemaphoreSignalAtEnd() = 0;
	virtual void SemaphoreWaitAtBegin( RenderSemaphoreHandle_t hSemaphore ) = 0;

	// Multi-GPU rendering: the GPUs that run the following commands. 0x5AFE restores the previous mask.
	virtual void SetGPUMask( uint32 nMask ) = 0;

	// Multi-GPU rendering: copies a subresource from one GPU to another. bSynchronize makes the
	// destination GPU wait for the source GPU.
	virtual void CopyTextureBetweenGPUs( HRenderTexture hSrc, HRenderTexture hDst, uint32 nSrcGPU, uint32 nDstGPU, int nSrcSubresource, int nDstSubresource, const Rect_t *pSrcRect, const Rect_t *pDstRect, bool bCopy, bool bSynchronize ) = 0;
	virtual CRenderAttributes &GetAttributesForModify() = 0;
	virtual bool BindIndexBuffer( PooledIndexBufferHandle_t hBuffer ) = 0;
	virtual bool BindVertexBuffer( int nSlot, PooledVertexBufferHandle_t hBuffer ) = 0;
	virtual void ExecuteGeneratedCommands( RenderIndirectCommandsLayoutHandle_t hLayout, RenderIndirectExecutionSetHandle_t hExecutionSet, RenderBufferHandle_t hCommands, bool bPreprocessed, RenderBufferHandle_t hPreprocess, uint32 nMaxSequenceCount, RenderBufferHandle_t hSequenceCount, uint32 nSequenceCountOffset ) = 0;
	virtual void PreprocessGeneratedCommands( RenderIndirectCommandsLayoutHandle_t hLayout, RenderIndirectExecutionSetHandle_t hExecutionSet, RenderBufferHandle_t hCommands, RenderBufferHandle_t hPreprocess, uint32 nMaxSequenceCount, RenderBufferHandle_t hSequenceCount, uint32 nSequenceCountOffset ) = 0;
	virtual void DrawMeshTasks( uint32 nX, uint32 nY, uint32 nZ ) = 0;
	virtual void DrawMeshTasksIndirect( RenderBufferHandle_t hArgs, uint32 nOffset, uint32 nDrawCount, uint32 nStride ) = 0;
	virtual void DrawMeshTasksIndirectCount( RenderBufferHandle_t hArgs, uint32 nOffset, RenderBufferHandle_t hCount, uint64 nCountOffset, uint32 nMaxDrawCount ) = 0;
	virtual void BeginConditionalRendering( RenderBufferHandle_t hPredicate, uint32 nOffset ) = 0;
	virtual void EndConditionalRendering() = 0;

	// Empty in the Vulkan context
	virtual void UnusedByVulkan() = 0;

	// Fragment size in pixels for the following draws
	virtual void SetFragmentShadingRate( uint32 nWidth, uint32 nHeight ) = 0;

	virtual ~IRenderContext() {}

	// nIndexSize 2 binds 16-bit indices, otherwise 32-bit
	virtual bool BindIndexBufferWithIndexSize( IndexBufferHandle_t hBuffer, int nOffset, int nIndexSize ) = 0;

public:
	CRenderAttributes m_attributes;

	// What the last SetMaterialMode/SetTexturedMaterial of the material system bound; cleared by
	// ResetMaterialCache
	const IMaterialMode *m_pMaterialStateHintMode;
	HRenderTexture m_hMaterialStateHintTexture;
	uint64 m_nMaterialStateHintKey;

	// The last material pass the material system bound, compared before binding the next one
	const void *m_pLastBoundPassLayout;
	uint64 m_nLastBoundPassVariant;
	const void *m_pLastBoundPass;

	// Starts at 1
	int m_nLastBoundPassMode;
};

#endif // IRENDERCONTEXT_H
