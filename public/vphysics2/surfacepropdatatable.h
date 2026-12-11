#ifndef SURFACEPROPDATATABLE_H
#define SURFACEPROPDATATABLE_H

#pragma once

#include "tier0/platform.h"
#include "tier0/utlvector.h"
#include "tier0/utlstring.h"

class IPhysSurfacePropertyController;
class KeyValues3;

//-----------------------------------------------------------------------------
// The base of the surface property tables. It has no virtual table and no data members (an empty
// base at offset 0 of the reloadable table).
//-----------------------------------------------------------------------------
class CSurfacePropDataTableBase
{
};

//-----------------------------------------------------------------------------
// A table of surface properties that is loaded from its file and loaded again when the surface
// property controller of the physics system changes: the constructor links every table into a
// list of the module, and on a change of the controller every table whose recorded change number
// differs is loaded again. CSurfacePropReloadableDataTable< CGameSurfaceProperties > derives from
// it and CGameSurfacePropertiesList, the list of the game, from that. Four slots on both
// platforms, no virtual destructor.
//
// The first three are pure here and are named by what CGameSurfacePropertiesList does in them.
//-----------------------------------------------------------------------------
abstract_class CSurfacePropReloadableDataTableBase : public CSurfacePropDataTableBase
{
public:
	// Sets the number of entries, giving every entry its default values (none for 0)
	virtual void SetEntryCount( int nCount ) = 0;
	// Copies the 32-byte entry nFrom over the entry nTo
	virtual void CopyEntry( int nTo, int nFrom ) = 0;
	// Parses the surface property block pKeyValues ("maxspeedfactor", "jumpfactor", "isstairs",
	// ...) into the entry nIndex
	virtual void ParseEntry( int nIndex, const KeyValues3 *pKeyValues ) = 0;
	// Named by what it does: parses the file m_FileName (a "Parse error on %s" message on
	// failure) and records the change number of pController
	virtual void LoadFromFile( IPhysSurfacePropertyController *pController ) = 0;

public:
	// Named by what it holds: the table constructed before this one (the head of the list is a
	// static of the module).
	CSurfacePropReloadableDataTableBase *m_pNext;
	// "scripts/surfaceproperties_game.txt" for the list of the game.
	CUtlString m_FileName;
	// Named by what it holds: the change number of the controller the table was last loaded
	// from.
	int32 m_nLoadedChangeNumber;
};

//-----------------------------------------------------------------------------
// A reloadable table of T entries. The game implements the overrides.
//-----------------------------------------------------------------------------
template < class T >
abstract_class CSurfacePropReloadableDataTable : public CSurfacePropReloadableDataTableBase
{
public:
	virtual void SetEntryCount( int nCount ) override;
	virtual void CopyEntry( int nTo, int nFrom ) override;

public:
	// Named by what it holds.
	CUtlVector< T > m_Entries;
};

#endif // SURFACEPROPDATATABLE_H
