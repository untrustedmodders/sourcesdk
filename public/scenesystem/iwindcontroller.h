//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Wind simulation of a view (ISceneUtils::CreateWindController)
//
//===========================================================================//

#ifndef IWINDCONTROLLER_H
#define IWINDCONTROLLER_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>

class CFrustum;
class CRenderAttributes;
class IProceduralLayerRenderer;
class Vector;
class Vector4D;
// Named by what it is: the 36-byte wind settings (32 bytes of values, then the two 16-bit grid sizes)
struct SceneWindParameters_t;
// Named by what it is: one 112-byte wind volume, ending with a vector of 48-byte elements
struct SceneWindVolume_t;

// Methods named by what they do
abstract_class IWindController
{
public:
	virtual ~IWindController() {}

	// Binds the wind textures to the attributes
	virtual void SetShaderAttributes( CRenderAttributes *pAttributes ) = 0;
	// Fills the wind shading constants around vOrigin
	virtual void GetShaderConstants( const Vector &vOrigin, Vector4D *pConstants ) = 0;
	virtual IProceduralLayerRenderer *CreateRendererSingleUse() = 0;
	virtual void SetParams( const SceneWindParameters_t &params ) = 0;
	// Advances the simulation; returns whether the parameters changed since the last update
	virtual bool FrameUpdate( const CFrustum &frustum, double flTime ) = 0;

	// Adds or replaces the volume nId (at most 64)
	virtual void AddWindVolume( int nId, const SceneWindVolume_t *pVolume ) = 0;
	virtual void RemoveWindVolume( int nId ) = 0;
	virtual void RemoveAllWindVolumes() = 0;
};

#endif // IWINDCONTROLLER_H
