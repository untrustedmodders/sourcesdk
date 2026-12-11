//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Listeners of the asset system: asset list changes, asset file changes and tag changes
//
//===========================================================================//

#ifndef IASSETLISTENERS_H
#define IASSETLISTENERS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/fileio.h"
#include "tier1/utlvector.h"

class IAsset;

enum AssetFileChangeType_t
{
	ASSET_FILE_MODIFIED = 0,
	ASSET_FILE_ADDED = 1,
	ASSET_FILE_DELETED = 2,
};

// One changed asset file, handed to the file listeners in batches
struct AssetFileChange_t
{
	IAsset *m_pAsset;
	// AssetFileChangeType_t
	int m_nChangeType;
	// The root path of the asset system the file was found under
	int m_nRootPathIndex;
	FioBaseFileInfo_t m_FileInfo;
};

abstract_class IAssetCacheListener
{
public:
	// The assets added to or changed in the asset cache since the last call
	virtual void OnAssetsChanged( const CUtlVector< IAsset * > &assets ) = 0;
};

abstract_class IAssetFileListener
{
public:
	virtual void OnAssetFilesChanged( const CUtlVector< AssetFileChange_t > &changes ) = 0;
};

abstract_class IAssetTagListener
{
public:
	// The tag list changed
	virtual void OnTagsChanged() = 0;
	// The tags of these assets changed
	virtual void OnAssetTagsChanged( const CUtlVector< IAsset * > &assets ) = 0;
};

#endif // IASSETLISTENERS_H
