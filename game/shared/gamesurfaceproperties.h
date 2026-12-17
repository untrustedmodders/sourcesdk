#ifndef GAMESURFACEPROPERTIES_H
#define GAMESURFACEPROPERTIES_H

#pragma once

#include "tier0/platform.h"
#include "tier0/utlstringtoken.h"
#include "vphysics2/surfacepropdatatable.h"

class KeyValues3;
class IPhysSurfacePropertyController;

//-----------------------------------------------------------------------------
// The game side of a physics surface property: one 32-byte entry of the game's surface property list per
// CPhysSurfaceProperties, read from the surface property block of "scripts/surfaceproperties_game.txt". Every
// member is filled from the key of the same name; an entry without a key keeps its default (shown per member).
//-----------------------------------------------------------------------------
struct CGameSurfaceProperties
{
	// "maxspeedfactor", default 1
	float m_flMaxSpeedFactor;
	// "jumpfactor", default 1
	float m_flJumpFactor;
	// "bulletPenetrationDistanceModifier", default 1. The bullet penetration step stops a bullet that enters a
	// surface below 0.1, takes the smallest value of all surfaces between the entry and the exit point and scales the
	// lost damage by its inverse
	float m_flBulletPenetrationDistanceModifier;
	// "bulletPenetrationDamageModifier", default 0.5
	float m_flBulletPenetrationDamageModifier;
	// "legacymaterialtag" as a string token (lower case), 0 when absent
	CUtlStringToken m_LegacyMaterialTag;
	// "gamematerial": a number from 1 to 15 is stored as is, anything else as its first character ('C' by default;
	// the bullet penetration step tests 'F', 'G', 'L', 'U', 'W' and 'Y')
	uint16 m_nGameMaterial;
	// "soundstackmaterial" as an index of the sound system, -1 when absent
	uint16 m_nSoundStackMaterial;
	// "climbable"
	bool m_bClimbable;
	// "isstairs"
	bool m_bIsStairs;
	// "isslippery"
	bool m_bIsSlippery;
	// "allowsmokethrough"
	bool m_bAllowSmokeThrough;
	// "reflectbullets"
	bool m_bReflectBullets;
	// "reduceweaponimpact"
	bool m_bReduceWeaponImpact;
	// "bulletspenetrate"
	bool m_bBulletsPenetrate;
};

//-----------------------------------------------------------------------------
// The game's surface property list: one CGameSurfaceProperties per surface property of the physics system, indexed
// by the 32-bit index that each CPhysSurfaceProperties keeps after m_baseNameHash. Created when the physics game
// system starts a game.
//-----------------------------------------------------------------------------
class CGameSurfacePropertiesList : public CSurfacePropReloadableDataTable< CGameSurfaceProperties >
{
public:
	virtual void ParseEntry( int nIndex, const KeyValues3 *pKeyValues ) override;
	virtual void LoadFromFile( IPhysSurfacePropertyController *pController ) override;
};

#endif // GAMESURFACEPROPERTIES_H
