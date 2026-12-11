//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A working set: a named list of assets, either made by the user or procedural ( all assets,
//          loaded resources, most recently used )
//
//===========================================================================//

#ifndef IWORKINGSET_H
#define IWORKINGSET_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"

class IAsset;
class KeyValues3;

// Implicit assets are the dependencies of the listed assets and the assets that depend on them
abstract_class IWorkingSet
{
public:
	virtual ~IWorkingSet() {}

	// Named by what they do: true for working sets made by the user ( the only ones SetName renames ), and true
	// for every working set
	virtual bool CanRename() = 0;
	virtual bool IsValid() = 0;

	virtual const char *GetName() = 0;
	// The name is made unique among the working sets first
	virtual bool SetName( const CUtlString &name ) = 0;

	virtual int GetAssetCount( bool bIncludeImplicit ) = 0;
	virtual bool ContainsAsset( IAsset *pAsset, bool bIncludeImplicit ) = 0;
	virtual bool AddAsset( IAsset *pAsset, bool bIncludeImplicit ) = 0;
	virtual bool RemoveAsset( IAsset *pAsset ) = 0;
	virtual void GetAssets( CUtlVector< IAsset * > *pAssets, bool bIncludeImplicit ) = 0;

	// "WorkingSetName", "AssetPath", "ImplicitDependencies", "ImplicitDependingOnMe"
	virtual bool LoadFromKV3( KeyValues3 *pKV ) = 0;
	virtual bool SaveToKV3( KeyValues3 *pKV ) = 0;

	// Named by what it does: whether the working set has implicit assets ( true for the loaded resources )
	virtual bool HasImplicitAssets() = 0;
	// Named by what it does: rebuilds the procedural working sets
	virtual void Refresh() = 0;

	virtual void SetIncludeImplicitDependencies( bool bInclude ) = 0;
	virtual void SetIncludeImplicitDependingOnMe( bool bInclude ) = 0;
	virtual bool GetIncludeImplicitDependencies() = 0;
	virtual bool GetIncludeImplicitDependingOnMe() = 0;

	// Named by what they do: whether the implicit asset options apply ( user working sets only ), whether this
	// is the most recently used working set, and true for working sets made by the user
	virtual bool HasImplicitAssetOptions() = 0;
	virtual bool IsMRUWorkingSet() = 0;
	virtual bool IsUserWorkingSet() = 0;
};

#endif // IWORKINGSET_H
