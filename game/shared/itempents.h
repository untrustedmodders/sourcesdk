//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The temporary entity system.
//
//=============================================================================//

#ifndef ITEMPENTS_H
#define ITEMPENTS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

class IRecipientFilter;

//-----------------------------------------------------------------------------
// The temporary entity system (CTempEntsSystem). No virtual destructor.
//-----------------------------------------------------------------------------
abstract_class ITempEntsSystem
{
public:
	virtual bool SuppressTE( IRecipientFilter &filter ) = 0;

	// Empty on the server
	virtual void SuppressEffectsSounds( bool bSuppress ) = 0;

	// False on the server
	virtual bool IsSuppressingEffectsSounds() const = 0;
};

#endif // ITEMPENTS_H
