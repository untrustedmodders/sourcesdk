#ifndef POSTPROCESSINGRESOURCE_H
#define POSTPROCESSINGRESOURCE_H

#ifdef _WIN32
	#pragma once
#endif

#include <mathlib/vector.h>
#include <mathlib/vector2d.h>
#include <tier0/platform.h>
#include <tier0/utlbinaryblock.h>

#include "schemacompiler/schemaon.h"

schema enum BloomBlendMode_t : uint32
{
	BLOOM_BLEND_ADD = 0,
	BLOOM_BLEND_SCREEN = 1,
	BLOOM_BLEND_BLUR = 2,
};

schema struct PostProcessingTonemapParameters_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_flExposureBias;
	float32 m_flShoulderStrength;
	float32 m_flLinearStrength;
	float32 m_flLinearAngle;
	float32 m_flToeStrength;
	float32 m_flToeNum;
	float32 m_flToeDenom;
	float32 m_flWhitePoint;
	float32 m_flLuminanceSource;
	float32 m_flExposureBiasShadows;
	float32 m_flExposureBiasHighlights;
	float32 m_flMinShadowLum;
	float32 m_flMaxShadowLum;
	float32 m_flMinHighlightLum;
	float32 m_flMaxHighlightLum;
};

schema struct PostProcessingBloomParameters_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	BloomBlendMode_t m_blendMode;
	float32 m_flBloomStrength;
	float32 m_flScreenBloomStrength;
	float32 m_flBlurBloomStrength;
	float32 m_flBloomThreshold;
	float32 m_flBloomThresholdWidth;
	float32 m_flSkyboxBloomStrength;
	float32 m_flBloomStartValue;
	float32 m_flComputeBloomStrength;
	float32 m_flComputeBloomThreshold;
	float32 m_flComputeBloomRadius;
	float32 m_flComputeBloomEffectsScale;
	float32 m_flComputeBloomLensDirtStrength;
	float32 m_flComputeBloomLensDirtBlackLevel;
	float32 m_flBlurWeight[ 5 ];
	Vector m_vBlurTint[ 5 ];
};

schema struct PostProcessingVignetteParameters_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_flVignetteStrength;
	Vector2D m_vCenter;
	float32 m_flRadius;
	float32 m_flRoundness;
	float32 m_flFeather;
	Vector m_vColorTint;
};

schema struct PostProcessingLocalContrastParameters_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_flLocalContrastStrength;
	float32 m_flLocalContrastEdgeStrength;
	float32 m_flLocalContrastVignetteStart;
	float32 m_flLocalContrastVignetteEnd;
	float32 m_flLocalContrastVignetteBlur;
};

schema struct PostProcessingFogScatteringParameters_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_fRadius;
	float32 m_fScale;
	float32 m_fCubemapScale;
	float32 m_fVolumetricScale;
	float32 m_fGradientScale;
	float32 m_fWaterScale;
	float32 m_fWaterDensity;
	float32 m_fWaterDepthBlurRadius;
};

schema struct PostProcessingLocalExposureParameters_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_fShadowOffsetEV;
	float32 m_fHighlightOffsetEV;
	float32 m_fSigma;
	float32 m_fBoostLocalContrast;
};

//-----------------------------------------------------------------------------
// Post processing settings ( .vpost resource data ). Each parameter block is
// used only when its m_bHas flag is set.
//-----------------------------------------------------------------------------
schema struct PostProcessingResource_t
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	bool m_bHasTonemapParams;
	PostProcessingTonemapParameters_t m_toneMapParams;
	bool m_bHasBloomParams;
	PostProcessingBloomParameters_t m_bloomParams;
	bool m_bHasVignetteParams;
	PostProcessingVignetteParameters_t m_vignetteParams;
	bool m_bHasLocalContrastParams;
	PostProcessingLocalContrastParameters_t m_localConstrastParams;
	int32 m_nColorCorrectionVolumeDim;
	CUtlBinaryBlock m_colorCorrectionVolumeData;
	bool m_bHasColorCorrection;
	bool m_bHasFogScatteringParams;
	PostProcessingFogScatteringParameters_t m_fogScatteringParams;
	bool m_bHasLocalExposureParams;
	PostProcessingLocalExposureParameters_t m_localExposureParams;
};

#include "schemacompiler/schemaoff.h"

#endif // POSTPROCESSINGRESOURCE_H
