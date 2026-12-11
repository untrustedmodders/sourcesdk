//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Frame listeners and tablet state of the Workshop Tools framework
//
//===========================================================================//

#ifndef ITOOLFRAMELISTENER_H
#define ITOOLFRAMELISTENER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector2d.h"

// Called every tools frame: PreFrame of every listener, RunFrame of every listener, the tools, then
// PostFrame of every listener
abstract_class IToolFrameListener
{
public:
	virtual void RunFrame() = 0;
	virtual void PreFrame() = 0;
	virtual void PostFrame() = 0;
};

// The pen state of the last tablet event of the tools application
abstract_class IToolFrameworkTabletInfo
{
public:
	// 1.0 while no pen is in use
	virtual float GetPressure() = 0;
	virtual bool IsPenActive() = 0;
	// Named by what it does: whether the pen is used as an eraser
	virtual bool IsEraser() = 0;
	// Named by what it does: two more axes of the pen ( zero while no pen is in use )
	virtual Vector2D GetTilt() = 0;
};

#endif // ITOOLFRAMELISTENER_H
