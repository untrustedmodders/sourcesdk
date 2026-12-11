//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Volumetric fog of a view (ISceneUtils::CreateVolumetricFog)
//
//===========================================================================//

#ifndef IVOLUMETRICFOG_H
#define IVOLUMETRICFOG_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <color.h>
#include <mathlib/vector.h>
#include <mathlib/mathlib.h>
#include <tier1/utlvector.h>
#include <resourcesystem/resourcehandle.h>
#include <resourcesystem/resourcehandletypes.h>

class CFrustum;
class ISceneView;
class IProceduralLayerRenderer;
class Vector4D;

// One fog volume (IVolumetricFog::AddFogVolume), filled from an env_volumetric_fog_volume
struct SceneVolumetricFogVolume_t
{
	uint8 m_nFalloffShape;
	// From world space to the volume's local box space, including the entity scale
	matrix3x4_t m_matWorldToVolume;
	// World-space bounds of the transformed box; the fog orders volumes by their size
	Vector m_vWorldMins;
	Vector m_vWorldMaxs;
	// The local box
	Vector m_vBoxMins;
	Vector m_vBoxMaxs;
	float m_flStrength;
	float m_flFalloffExponent;
	float m_flIndirectLightStrength;
	float m_flSunLightStrength;
	float m_flNoiseStrength;
	Color m_TintColor;
	bool m_bOverrideIndirectLightStrength;
	bool m_bOverrideSunLightStrength;
	bool m_bOverrideNoiseStrength;
	bool m_bOverrideTintColor;
	bool m_bIndirectUseLPVs;
	float m_flHeightFogDepth;
	// 1.0 by default; the client leaves the default
	float m_flHeightFogEdgeWidth;
};

// The fog settings (IVolumetricFog::SetParams), filled from the master env_volumetric_fog_controller
struct SceneVolumetricFogParameters_t
{
	bool m_bFogEnabled;
	float m_flAnisotropy;
	float m_flScattering;
	Color m_TintColor;
	float m_flDrawDistance;
	float m_flFadeInStart;
	float m_flFadeInEnd;
	// World-space box of the fog
	Vector m_vBoxMins;
	Vector m_vBoxMaxs;
	bool m_bEnableIndirect;
	float m_flIndirectStrength;
	int m_nIndirectTextureDimX;
	int m_nIndirectTextureDimY;
	int m_nIndirectTextureDimZ;
	CStrongHandle< InfoForResourceTypeCTextureBase > m_hFogIndirectTexture;
	Vector m_vNoiseScale;
	float m_flNoiseStrength;
	float m_flNoiseSpeed;
	Vector m_vWindDirection;
	float m_flWindSpeed;
	// Size of the fog volume texture; 0 takes volume_fog_width / volume_fog_height. Named by what they do
	int m_nVolumeWidth;
	int m_nVolumeHeight;
	int m_nVolumeDepth;
	float m_flFirstVolumeSliceThickness;
	// 0 takes volume_fog_depth_warp. Named by what it does
	float m_flDepthWarp;
	CUtlVector< SceneVolumetricFogVolume_t > m_Volumes;
};

abstract_class IVolumetricFog
{
public:
	virtual ~IVolumetricFog() {}

	virtual void SetParams( const SceneVolumetricFogParameters_t &params ) = 0;
	virtual void FrameUpdate( const CFrustum &frustum, double flTime ) = 0;
	// NULL while the fog is disabled
	virtual IProceduralLayerRenderer *CreateRendererSingleUse() = 0;
	virtual bool IsFoggingEnabled() const = 0;

	// Adds or replaces the volume nId. pUserData is kept with the volume; the fog does not read it
	virtual void AddFogVolume( void *pUserData, uint32 nId, const SceneVolumetricFogVolume_t *pVolume ) = 0;
	virtual void RemoveFogVolume( uint32 nId ) = 0;
	virtual void RemoveAllFogVolumes() = 0;

	// Fills seven rows of shading constants for the view
	virtual void GetShadingConstants( const ISceneView *pView, Vector4D *pConstants ) const = 0;
};

#endif // IVOLUMETRICFOG_H
