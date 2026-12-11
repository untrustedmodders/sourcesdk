//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The game system that breaks the queued func_shatterglass panes a few per frame.
//
//=============================================================================//

#ifndef FUNC_SHATTERGLASS_H
#define FUNC_SHATTERGLASS_H
#ifdef _WIN32
#pragma once
#endif

#include "igamesystem.h"

#include <entity2/entityidentity.h>
#include <tier0/utlvector.h>
#include <schemasystem/schematypes.h>

class CBaseEntity;
class KeyValues3;

//-----------------------------------------------------------------------------
// Registered as "CShatterGlassGameSystem" (static factory). 64 bytes on both platforms. No source
// has the class; the names are named by what the code does.
//-----------------------------------------------------------------------------
class CShatterGlassGameSystem : public CAutoGameSystem
{
public:
	DECLARE_GAME_SYSTEM();

	virtual ~CShatterGlassGameSystem();

	// Destroys m_pKeyValues
	GS_EVENT( GameShutdown );
	// Passes every pane of m_QueuedPanes to one entity function, empties it and clears m_bGlassSpawned
	GS_EVENT( GamePreShutdown );
	// Zeroes m_nPanesBrokenThisFrame
	GS_EVENT( ServerPreEntityThink );
	// Breaks queued panes while m_bEnabled and m_bGlassSpawned are set, fewer than 150 are queued
	// and fewer than 5 broke this frame
	GS_EVENT( ServerPostEntityThink );
	// Warns once when the global shard count passes 2048 ("Global func_shatterglass shard count has
	// exceeded global max!")
	GS_EVENT( ServerPostSimulate );

	// Forward to the game system factory
	virtual void SetGameSystemGlobalPtrs( void *pValue ) override;
	virtual bool DoesGameSystemReallocate() override;

public:
	// A KeyValues3 (16 bytes) that GameShutdown frees; no writer of it is left in this build
	KeyValues3 *m_pKeyValues;
	// The panes that wait to break; a pane marks itself queued when it is added
	CUtlVector< CEntityHandle > m_QueuedPanes;
	int m_nPanesBrokenThisFrame;
	// Set by the static instance's constructor
	bool m_bEnabled;
	// Set when a func_shatterglass spawns, cleared by GamePreShutdown
	bool m_bGlassSpawned;
};

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

//-----------------------------------------------------------------------------
// Virtual table of CShatterGlassShard, one shard of a broken pane. The class carries a VTable
// suffix and declares virtual methods only: the game class of the same name is a schema
// class, so a module declares its own class with the members it needs and derives it from
// this one. Four slots on both platforms, no virtual destructor.
//-----------------------------------------------------------------------------
abstract_class CShatterGlassShardVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const = 0;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) = 0;
	// "CShatterGlassShard"
	virtual const char *GetKV3TransferClassName() const = 0;
};

//-----------------------------------------------------------------------------
// The shard manager seen by the shard physics. CShatterGlassShardMgr implements it as its
// second base (after CDefSaveRestoreBlockHandler, eight bytes in): on Linux its overrides
// also take slots of the main table, on Windows they stay in this table. Five slots on both
// platforms, no virtual destructor. The game reaches the manager through one global pointer to
// this interface; the names are named by what the code does. Shards are kept in a map by their
// handle (m_hShardHandle of the shard), looked up under the manager lock.
//-----------------------------------------------------------------------------
abstract_class IShatterGlassShardMgr
{
public:
	// Creates a shard of the pane (m_hParentPanel) split from the shard hParentShard (0 for none),
	// gives it the next handle and adds it to the map; returns the handle
	virtual uint32 CreateShard( CBaseEntity *pParentPanel, uint32 hParentShard ) = 0;
	// Removes the shard of the handle from the map and deletes it; nothing for handle 0
	virtual void RemoveShard( uint32 hShard ) = 0;
	// The shard of the handle, null for handle 0 or an unknown handle. The const overload calls
	// the other one; the pair takes Linux slots 2 and 3 in this order, MSVC puts them the other
	// way round
	virtual CShatterGlassShardVTable *GetShard( uint32 hShard ) = 0;
	virtual const CShatterGlassShardVTable *GetShard( uint32 hShard ) const = 0;
	// The number of shards in the map; ServerPostSimulate warns when it passes 2048
	virtual int GetShardCount() = 0;
};

#endif // FUNC_SHATTERGLASS_H
