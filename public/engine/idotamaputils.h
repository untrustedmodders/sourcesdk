//========= Copyright © 1996-2005, Valve Corporation, All rights reserved. ============//
//
// Purpose: Host-owned map data of a world: the compiled ground / water height grid
//			("maps/<map>.vhcg") and the tree map ("maps/<map>.trm")
//
//=============================================================================//

#ifndef IDOTAMAPUTILS_H
#define IDOTAMAPUTILS_H
#ifdef _WIN32
#pragma once
#endif

#include <appframework/iappsystem.h>
#include <mathlib/vector.h>
#include <spawngrouptypes.h>

class IVPhysics2World;
class CHeightCellGrid;

// The map data of a world is reference counted and addressed by the handle AcquireMapData returns
// (an index, -1 is invalid). The acquire / release / load / unload methods take the handle as a
// 64-bit value, the queries compare only its low 32 bits.
abstract_class IDotaMapUtils : public IAppSystem
{
public:
	// Named by what it does: finds or creates the map data of the world group and adds a reference
	virtual uint64 AcquireMapData( WorldGroupId_t worldGroupId ) = 0;

	// Named by what it does: drops a reference, the last one frees the map data
	virtual void ReleaseMapData( uint64 hMapData ) = 0;

	// Loads "maps/<pszMapName>.vhcg" and "maps/<pszMapName>.trm" for the spawn group, moved by vecOffset.
	// A spawn group already loaded only gets another reference.
	virtual bool LoadHeightFieldData( uint64 hMapData, SpawnGroupHandle_t hSpawnGroup, const char *pszMapName, const Vector &vecOffset ) = 0;
	virtual void UnloadHeightFieldData( uint64 hMapData, SpawnGroupHandle_t hSpawnGroup ) = 0;

	// Height grid first; traces straight down through the world when the grid has no answer
	virtual float TraceRayVerticalGroundHeight( uint32 hMapData, IVPhysics2World *pWorld, float x, float y, uint64 nInteractionMask ) const = 0;

	// Named by what it does: ground height from the height grid only
	virtual float GetGroundHeight( uint32 hMapData, float x, float y ) const = 0;

	virtual bool IsGroundUnderWater( uint32 hMapData, float x, float y ) const = 0;
	virtual bool IsPointUnderWater( uint32 hMapData, const Vector &vecPoint ) const = 0;
	virtual float GetWaterHeight( uint32 hMapData, float x, float y ) const = 0;
	virtual const CHeightCellGrid *GetHeightmap( uint32 hMapData ) const = 0;

	virtual bool IsTreeMapValid( uint32 hMapData ) const = 0;

	// Returns -1 when no tree of the entity lump stands at the location
	virtual int GetTreeIndex( uint32 hMapData, float x, float y, const char *pszEntityLumpName ) const = 0;
};

#endif // IDOTAMAPUTILS_H
