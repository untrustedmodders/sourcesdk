//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: One shader mode of a material
//
//===========================================================================//

#ifndef IMATERIALMODE_H
#define IMATERIALMODE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlvector.h"

class CRenderAttributes;
class IRenderContext;
struct MaterialRenderablePass_t;
struct RenderShaderHandle_t__;

// The mode of a material for one shader mode name (see IMaterial2::GetMode). No destructor slots
abstract_class IMaterialMode
{
public:
	// Fills the renderable passes of the mode for the attributes and returns how many there are; bForce is or-ed
	// with a global setting before the passes are looked up
	virtual int ComputeRenderablePassesForContext( const CRenderAttributes *pAttributes, const CRenderAttributes *pContextAttributes, MaterialRenderablePass_t *pPasses, bool bForce ) const = 0;

	// Same with the attributes of the render context
	virtual int ComputeRenderablePassesForContext( const CRenderAttributes *pAttributes, IRenderContext *pRenderContext, MaterialRenderablePass_t *pPasses, bool bForce ) const = 0;

	// The ray trace shader of the mode and its constant data; false when the mode has none.
	// pnConstantWriterArg is handed to the writer of the constant data
	virtual bool GetRayTraceShader( RenderShaderHandle_t__ *&hShader, CUtlVector< uint8 > &constantData, uint32 *pnConstantWriterArg, const CRenderAttributes *pAttributes, IRenderContext *pRenderContext ) const = 0;

	// True when the material of the mode is drawn with the error shader
	// Named by what it does
	virtual bool UsesErrorShader() const = 0;

	// Key of the per-thread cache of computed passes
	// Named by what it does
	virtual uint64 GetPassCacheKey() const = 0;
};

#endif // IMATERIALMODE_H
