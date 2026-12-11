//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A directory of the asset tree
//
//===========================================================================//

#ifndef IASSETDIR_H
#define IASSETDIR_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier1/utlvector.h"

class IAsset;

abstract_class IAssetDir
{
public:
	// The path relative to the asset root ( "" for the root )
	virtual const char *GetRelativePath() = 0;
	// The last component of the path
	virtual const char *GetName() = 0;
	virtual IAssetDir *GetParent() = 0;
	// Clear the vector first; bRecursive descends into the subdirectories
	virtual void GetSubdirs( CUtlVector< IAssetDir * > *pSubdirs, bool bRecursive ) = 0;
	virtual void GetAssets( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	// Named by what it does: a pointer-sized value kept with the directory ( nullptr when created )
	virtual void *GetUserData() = 0;
	virtual bool IsRoot() = 0;
};

#endif // IASSETDIR_H
