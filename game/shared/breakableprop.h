//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The systems that create break pieces.
//
//=============================================================================//

#ifndef BREAKABLEPROP_H
#define BREAKABLEPROP_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

//-----------------------------------------------------------------------------
// A system that creates break pieces in batches (CPropsBreakableSystem, CShatterGlassBreakableSystem).
//-----------------------------------------------------------------------------
abstract_class IBreakableSystem
{
public:
	virtual ~IBreakableSystem() {}

	// The only method: CPropsBreakableSystem creates the queued break pieces ("break_list", "BreakPiece");
	// Named by what it does: creates everything queued for breaking (break pieces from the break list of the model; glass shards in the shatter glass system). Called right after queuing when breaks are not deferred.
	virtual void ProcessQueuedBreaks() = 0;
};

#endif // BREAKABLEPROP_H
