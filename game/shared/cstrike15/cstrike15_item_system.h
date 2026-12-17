//====== Copyright (c), Valve Corporation, All rights reserved. =======
//
// Purpose: The item system of the game
//
//=============================================================================

#ifndef CSTRIKE15_ITEM_SYSTEM_H
#define CSTRIKE15_ITEM_SYSTEM_H

#ifdef _WIN32
#pragma once
#endif

#include "econ/econ_item_system.h"

//-----------------------------------------------------------------------------
// The one item system ItemSystem() creates on first use. No data of its own: it is allocated
// with the size of CEconItemSystem (16 bytes) and only replaces the destructor; GenerateBaseItem
// stays the one of CEconItemSystem.
//-----------------------------------------------------------------------------
class CCStrike15ItemSystem : public CEconItemSystem
{
public:
	// Deletes m_pItemSchema
	virtual ~CCStrike15ItemSystem();
};

#endif // CSTRIKE15_ITEM_SYSTEM_H
