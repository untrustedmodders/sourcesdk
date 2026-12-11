//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Auto exposure of a view (ISceneUtils::CreateTonemapSystem)
//
//===========================================================================//

#ifndef ITONEMAPSYSTEM_H
#define ITONEMAPSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>

// ITonemapSystem::SetTonemapParameters. A negative value keeps the system default (the auto exposure range comes from
// "Engine2/RenderingPipeline" of the game info and the convars)
struct SceneTonemapParameters_t
{
	float m_flAutoExposureMin;
	float m_flAutoExposureMax;
	// Multiplies the target tonemap scale when positive
	float m_flExposureCompensationScalar;
	// Adaptation rate while the scale rises toward the target
	float m_flExposureAdaptationSpeedUp;
	// Adaptation rate while the scale falls toward the target
	float m_flExposureAdaptationSpeedDown;
	// Below this exposure difference the adaptation slows down
	float m_flTonemapEVSmoothingRange;
};

// No virtual destructor: the system lives in a std::shared_ptr
abstract_class ITonemapSystem
{
public:
	virtual void FrameUpdate( double flTime ) = 0;
	virtual float GetCurrentTonemappingScale() const = 0;
	virtual float GetCurrentTonemappingMinLuminance() const = 0;
	virtual float GetCurrentTonemappingMaxLuminance() const = 0;
	// NULL restores the defaults
	virtual void SetTonemapParameters( const SceneTonemapParameters_t *pParams ) = 0;
	// A value not above 0 resets to the middle of the current luminance range
	virtual void ResetTonemappingScale( float flScale ) = 0;
	virtual float GetDefaultTonemappingScale() const = 0;
	virtual void OverrideScaleWithWeight( float flScale, float flWeight ) = 0;
	// Named by what it does: the measured average luminance; the target scale is 0.18 divided by it
	virtual void SetMeasuredLuminance( float flLuminance ) = 0;
};

#endif // ITONEMAPSYSTEM_H
