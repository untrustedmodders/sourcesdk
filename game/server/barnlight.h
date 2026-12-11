#ifndef BARNLIGHT_H
#define BARNLIGHT_H

#pragma once

#include "../shared/basemodelentity.h"

//-----------------------------------------------------------------------------
// CBarnLight adds 6 methods to CBaseModelEntity: Linux slots 272-277, Windows 271-276.
//-----------------------------------------------------------------------------
template < class TBase = CBaseModelEntityVTable<> >
abstract_class CBarnLightVTable : public TBase
{
public:
	// Pi divided by the area of the luminaire (m_nLuminaireShape, m_flLuminaireSize, m_vSizeParams, m_flRange, m_vShear; CRectLight by m_flShape, COmniLight its own). Think_ApplyLightStylesToTargets multiplies the linear color intensity by 100 and by this for the $light_emissive of the light style targets. Named by what it does
	virtual float GetLuminaireEmissiveScale() = 0;
	// Returns false in every class
	virtual bool Stub_272() = 0;
	// Fills the light descriptions (a count and 300-byte entries, one here) from the fields of the light; with bWorldSpace it moves them by the absolute origin and angles. ComputeWorldSpaceSurroundingBox calls it with true and takes the bounds of the result. Overridden by COmniLight and CRectLight. Named by what it does
	virtual void BuildLightDescs( void *pLightDescs, bool bWorldSpace ) = 0;
	// Empty in every class
	virtual void Stub_274() = 0;
	// Releases the scene objects of the list unless bEnable is set, m_nDirectLight is 1 and m_nBakeSpecularToCubemaps is on; otherwise builds or updates them from the light descriptions, sized by m_vBakeSpecularToCubemapsSize and scaled by m_flBakeSpecularToCubemapsScale. Overridden by COmniLight and CRectLight. Named by what it does
	virtual void UpdateBakeSpecularToCubemapsObjects( void *pSceneObjects, const void *pLightDescs, bool bEnable ) = 0;
	// Returns m_Color (or the colour of m_flColorTemperature) times exp2(m_flBrightness) * m_flBrightnessScale, modulated by the light style since m_flLightStyleStartTime; 0 when !m_bEnabled. Named by what it does
	virtual Vector GetLinearColorIntensity() = 0;
};

#endif // BARNLIGHT_H
