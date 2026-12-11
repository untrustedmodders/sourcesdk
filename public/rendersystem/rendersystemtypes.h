#ifndef RENDERSYSTEM_RENDERSYSTEMTYPES_H
#define RENDERSYSTEM_RENDERSYSTEMTYPES_H

#ifdef _WIN32
#pragma once
#endif

#include "network_connection.pb.h"
#include "tier0/platform.h"

enum RenderMultisampleType_t : uint8
{
	RENDER_MULTISAMPLE_INVALID = 0xFF,
	RENDER_MULTISAMPLE_NONE = 0,
	RENDER_MULTISAMPLE_2X,
	RENDER_MULTISAMPLE_4X,
	RENDER_MULTISAMPLE_6X,
	RENDER_MULTISAMPLE_8X,
	RENDER_MULTISAMPLE_16X,
	RENDER_MULTISAMPLE_TYPE_COUNT
};

struct RenderViewport_t
{
	int m_nVersion;
	int m_nTopLeftX;
	int m_nTopLeftY;
	int m_nWidth;
	int m_nHeight;
	float m_flMinZ;
	float m_flMaxZ;
};

struct RenderDisplayMode_t
{
	int m_nVersion;
	int m_nWidth;
	int m_nHeight;
	int m_Format;
	int m_nRefreshRateNumerator;
	int m_nRefreshRateDenominator;
	uint32 m_nFlags;
};

// The mode of a swap chain
struct RenderDeviceInfo_t
{
	int m_nVersion;
	RenderDisplayMode_t m_DisplayMode;
	int m_nBackBufferCount;
	RenderMultisampleType_t m_nMultisampleType;

	// 1 exclusive fullscreen, 2 desktop-friendly (cooperative) fullscreen, 4 borderless window,
	// otherwise a bordered window
	uint8 m_nModeUsage;

	bool m_bUseStencil : 1;
	bool m_bWaitForVSync : 1;
	bool m_bScaleToOutputResolution : 1;
	bool m_bProgressive : 1;
	bool m_bUsingMultipleWindows : 1;
	bool m_bIsMainWindow : 1;
};

enum RsFillMode_t : uint8
{
	RS_FILL_SOLID = 0,
	RS_FILL_WIREFRAME = 1
};

enum RsCullMode_t : uint8
{
	RS_CULL_NONE = 0,
	RS_CULL_BACK = 1,
	RS_CULL_FRONT = 2
};

enum RsComparison_t : uint8
{
	RS_CMP_NEVER = 0,
	RS_CMP_LESS = 1,
	RS_CMP_EQUAL = 2,
	RS_CMP_LESS_EQUAL = 3,
	RS_CMP_GREATER = 4,
	RS_CMP_NOT_EQUAL = 5,
	RS_CMP_GREATER_EQUAL = 6,
	RS_CMP_ALWAYS = 7,

	RS_CMP_FUNC_MASK = 7,

	// Depth comparisons that the device mirrors when it renders with reversed depth
	RS_CMP_CLOSER_FARTHER_FLAG = 8,
	RS_CMP_CLOSER = 9,
	RS_CMP_CLOSER_EQUAL = 11,
	RS_CMP_FARTHER = 12,
	RS_CMP_FARTHER_EQUAL = 14
};

// Bit 7 compares, bit 6 anisotropic, bit 4 linear minification, bit 2 linear magnification, bit 0 linear
// mip filtering
enum RsFilter_t : int
{
	RS_FILTER_MIN_MAG_MIP_POINT = 0,
	RS_FILTER_MIN_MAG_POINT_MIP_LINEAR = 1,
	RS_FILTER_MIN_POINT_MAG_LINEAR_MIP_POINT = 4,
	RS_FILTER_MIN_POINT_MAG_MIP_LINEAR = 5,
	RS_FILTER_MIN_LINEAR_MAG_MIP_POINT = 16,
	RS_FILTER_MIN_LINEAR_MAG_POINT_MIP_LINEAR = 17,
	RS_FILTER_MIN_MAG_LINEAR_MIP_POINT = 20,
	RS_FILTER_MIN_MAG_MIP_LINEAR = 21,
	RS_FILTER_ANISOTROPIC = 85,
	RS_FILTER_COMPARISON_MIN_MAG_MIP_POINT = 128,
	RS_FILTER_COMPARISON_MIN_MAG_POINT_MIP_LINEAR = 129,
	RS_FILTER_COMPARISON_MIN_POINT_MAG_LINEAR_MIP_POINT = 132,
	RS_FILTER_COMPARISON_MIN_POINT_MAG_MIP_LINEAR = 133,
	RS_FILTER_COMPARISON_MIN_LINEAR_MAG_MIP_POINT = 144,
	RS_FILTER_COMPARISON_MIN_LINEAR_MAG_POINT_MIP_LINEAR = 145,
	RS_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT = 148,
	RS_FILTER_COMPARISON_MIN_MAG_MIP_LINEAR = 149,
	RS_FILTER_COMPARISON_ANISOTROPIC = 213
};

enum RsTextureAddressMode_t : int
{
	RS_TEXTURE_ADDRESS_WRAP = 0,
	RS_TEXTURE_ADDRESS_MIRROR = 1,
	RS_TEXTURE_ADDRESS_CLAMP = 2,
	RS_TEXTURE_ADDRESS_BORDER = 3,
	RS_TEXTURE_ADDRESS_MIRROR_ONCE = 4
};

// A sampler state, packed: the device hashes and compares all 12 bytes, so callers zero the unused bits
class CSamplerStateDescBase
{
public:
	// RsFilter_t; 255 takes the filter of the current texture filtering quality
	uint8 m_nFilterMode;

	// Mip LOD bias in 1/16 steps, its sign in m_nMipLodBiasSign
	uint8 m_nMipLodBias;

	// RsTextureAddressMode_t values
	uint16 m_nAddressU : 3;
	uint16 m_nAddressV : 3;
	uint16 m_nAddressW : 3;

	// Maximum anisotropy is 1 << m_nAnisoExp
	uint16 m_nAnisoExp : 3;

	// RsComparison_t, the 4 bit form; used by the comparison filters only
	uint16 m_nComparisonFunc : 4;

	// 0 transparent black, 0xFF000000 opaque black, anything else opaque white on Vulkan
	uint32 m_nBorderColor8Bit;

	uint16 m_nMinLod : 6;
	uint16 m_nMaxLod : 6;

	// Adds the global texture mip LOD bias
	uint16 m_nAllowGlobalMipBiasOverride : 1;

	// Takes the anisotropy of the current texture filtering quality instead of m_nAnisoExp
	uint16 m_nUseGlobalAnisotropy : 1;

	// Negates m_nMipLodBias
	uint16 m_nMipLodBiasSign : 1;
};

class CSamplerStateDesc : public CSamplerStateDescBase
{
};

enum RsStencilOp_t : uint8
{
	RS_STENCIL_OP_KEEP = 0,
	RS_STENCIL_OP_ZERO = 1,
	RS_STENCIL_OP_REPLACE = 2,
	RS_STENCIL_OP_INCR_SAT = 3,
	RS_STENCIL_OP_DECR_SAT = 4,
	RS_STENCIL_OP_INVERT = 5,
	RS_STENCIL_OP_INCR = 6,
	RS_STENCIL_OP_DECR = 7
};

enum RsBlendMode_t : int
{
	RS_BLEND_MODE_ZERO = 0,
	RS_BLEND_MODE_ONE = 1,
	RS_BLEND_MODE_SRC_COLOR = 2,
	RS_BLEND_MODE_INV_SRC_COLOR = 3,
	RS_BLEND_MODE_SRC_ALPHA = 4,
	RS_BLEND_MODE_INV_SRC_ALPHA = 5,
	RS_BLEND_MODE_DEST_ALPHA = 6,
	RS_BLEND_MODE_INV_DEST_ALPHA = 7,
	RS_BLEND_MODE_DEST_COLOR = 8,
	RS_BLEND_MODE_INV_DEST_COLOR = 9,
	RS_BLEND_MODE_SRC_ALPHA_SAT = 10,
	RS_BLEND_MODE_BLEND_FACTOR = 11,
	RS_BLEND_MODE_SRC1_COLOR = 12,
	RS_BLEND_MODE_INV_SRC1_COLOR = 13,
	RS_BLEND_MODE_SRC1_ALPHA = 14,
	RS_BLEND_MODE_INV_SRC1_ALPHA = 15
};

enum RsBlendOp_t : int
{
	RS_BLEND_OP_ADD = 0,
	RS_BLEND_OP_SUBTRACT = 1,
	RS_BLEND_OP_REV_SUBTRACT = 2,
	RS_BLEND_OP_MIN = 3,
	RS_BLEND_OP_MAX = 4
};

// Comparison fields of the depth-stencil state are 4 bits wide: the low 3 bits hold an RsComparison_t,
// bit 3 asks the device to mirror the comparison when it renders with reversed depth
struct RsStencilStateDesc_t
{
	uint16 m_frontStencilFunc : 4;
	uint16 m_backStencilFunc : 4;
	uint16 m_bStencilEnable : 1;

	// RsStencilOp_t values
	uint16 m_frontStencilFailOp : 3;
	uint16 m_frontStencilDepthFailOp : 3;
	uint16 m_frontStencilPassOp : 3;
	uint16 m_backStencilFailOp : 3;
	uint16 m_backStencilDepthFailOp : 3;
	uint16 m_backStencilPassOp : 3;

	uint8 m_nStencilReadMask;
	uint8 m_nStencilWriteMask;
};

struct RsDepthStencilStateDesc_t
{
	uint8 m_bDepthTestEnable : 1;
	uint8 m_bDepthWriteEnable : 1;

	// See RsStencilStateDesc_t for the meaning of the 4 bits
	uint8 m_depthFunc : 4;

	RsStencilStateDesc_t m_stencilState;
};

struct RsRasterizerStateDesc_t
{
	RsFillMode_t m_nFillMode;
	RsCullMode_t m_nCullMode;
	bool m_bDepthClipEnable;
	bool m_bMultisampleEnable;
	int32 m_nDepthBias;
	float m_flDepthBiasClamp;
	float m_flSlopeScaledDepthBias;
};

// Per render target values packed in bit groups: 4 bits of RsBlendMode_t per target for the blend factors,
// 4 bits of channel mask per target, 3 bits of RsBlendOp_t per target, one bit per target for the flags
struct RsBlendStateDesc_t
{
	uint32 m_srcBlendBits;
	uint32 m_destBlendBits;
	uint32 m_srcBlendAlphaBits;
	uint32 m_destBlendAlphaBits;
	uint32 m_renderTargetWriteMaskBits;
	uint32 m_blendOpBits : 30;
	uint32 m_bAlphaToCoverageEnable : 1;

	// Otherwise the state of render target 0 applies to every target
	uint32 m_bIndependentBlendEnable : 1;

	uint32 m_blendOpAlphaBits;
	uint8 m_blendEnableBits;
	uint8 m_srgbWriteEnableBits;
};

enum RenderSlotType_t : int8
{
	RENDER_SLOT_INVALID = -1,
	RENDER_SLOT_PER_VERTEX = 0,
	RENDER_SLOT_PER_INSTANCE = 1
};

// One attribute of a vertex input layout
struct RenderInputLayoutField_t
{
	char m_pSemanticName[ 32 ];
	int8 m_nSemanticIndex;

	// ImageFormat of the attribute
	uint32 m_Format;

	// Byte offset in the vertex of its slot
	int16 m_nOffset;
	int8 m_nSlot;
	RenderSlotType_t m_nSlotType;
	char m_szShaderSemantic[ 32 ];
};

struct BufferDesc_t
{
	uint64 m_nElementCount;
	int m_nElementSizeInBytes;
	const char *m_pDebugName;
	const char *m_pBudgetGroupName;
};

struct RenderShaderStats_t
{
	// Binary size of the compiled shader when the driver reports it
	int32 m_nInstructionCount;
	int32 m_nRegisterCount;
};

#endif // RENDERSYSTEM_RENDERSYSTEMTYPES_H
