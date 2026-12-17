#ifndef CSTRIKE15_CS_PLAYER_JUMP_H
#define CSTRIKE15_CS_PLAYER_JUMP_H

#pragma once

#include "tier0/platform.h"
#include "networksystem/networkvar_vtable.h"

//-----------------------------------------------------------------------------
// Virtual tables of the two jump implementations of the player movement,
// CCSPlayerLegacyJump and CCSPlayerModernJump (members of CCSPlayer_MovementServices). The
// classes carry a VTable suffix and declare virtual methods only: the game classes of the
// same names are schema classes, so a module declares its own class with the members it
// needs and derives it from these. Neither has a base with a virtual table; each has three
// slots, the same on both platforms, and no virtual destructor. Every slot is empty in both
// classes and no call through the table was found, so there is nothing to name them after.
//-----------------------------------------------------------------------------
abstract_class CCSPlayerLegacyJumpVTable
{
public:
	// Empty here. The member of CCSPlayer_MovementServices that embeds the class overrides the first and the
	// last: it adds its own offset to a change that has no path index and hands it to the movement services
	DECLARE_EMBEDDED_NETWORKVAR()
};

abstract_class CCSPlayerModernJumpVTable
{
public:
	// Empty here. The member of CCSPlayer_MovementServices that embeds the class overrides the first and the
	// last: it adds its own offset to a change that has no path index and hands it to the movement services
	DECLARE_EMBEDDED_NETWORKVAR()
};

#endif // CSTRIKE15_CS_PLAYER_JUMP_H
