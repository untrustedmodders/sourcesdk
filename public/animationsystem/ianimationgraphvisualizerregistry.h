//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Registry of the debug visualizers of animgraph nodes
//
//===========================================================================//

#ifndef IANIMATIONGRAPHVISUALIZERREGISTRY_H
#define IANIMATIONGRAPHVISUALIZERREGISTRY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlvector.h"

class IAnimationGraphVisualizerInfo;

// IAnimationSystem::GetAnimationGraphVisualizerRegistry returns the static registry
abstract_class IAnimationGraphVisualizerRegistry
{
public:
	virtual ~IAnimationGraphVisualizerRegistry() {}

	virtual void Register( IAnimationGraphVisualizerInfo *pInfo ) = 0;
	// Returns a copy of the registered list
	virtual CUtlVector< IAnimationGraphVisualizerInfo * > GetVisualizers() = 0;
};

#endif // IANIMATIONGRAPHVISUALIZERREGISTRY_H
