//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: An asset type of the asset system ( assettypes_common.txt / assettypes_internal.txt ):
//          its extensions, icons and compile behaviour; resource asset types also own a compiled
//          resource type
//
//===========================================================================//

#ifndef IASSETTYPE_H
#define IASSETTYPE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"

class IAsset;
class IAssetSystem;

// Named by what it holds: the state of one dependency and compile state update of an asset ( the asset first, the
// name of its content file, the dependency context of the asset type, the dependency lists found ); built by the
// asset system on the stack
struct AssetDependencyUpdateContext_t;

// The schema class the asset type was read from ( a resource asset type info for resource asset types )
class CSimpleAssetTypeInfo;

// One file extension of an asset type
struct AssetTypeFileExtension_t
{
	// 0 game ( the compiled extension of a resource asset type ), 1 content
	int m_nLocation;
	char m_szExtension[ 260 ];
	// The suppress substrings of the asset type
	CUtlVector< CUtlString > *m_pSuppressSubstrings;
};

// Named by what it holds: an entry of the asset system string table ( -1 when none ); returned by value
struct AssetStringHandle_t
{
	int m_nStringIndex;
};

abstract_class IAssetType
{
public:
	virtual const char *GetFriendlyName() = 0;
	// Appends the content extension and, for resource asset types, the compiled extension
	virtual void GetFileExtensions( CUtlVector< AssetTypeFileExtension_t > *pExtensions ) = 0;
	// The compiled resource type; 0 for asset types without one
	virtual int64 GetResourceType() = 0;
	virtual const char *GetLargeIcon() = 0;
	virtual const char *GetSmallIcon() = 0;
	virtual bool IsHiddenByDefault() = 0;
	virtual bool IgnoresCompiledState() = 0;
	virtual bool IsContentFileText() = 0;
	// Named by what they do: true for asset types without a compiled resource, and the opposite
	virtual bool IsSimpleAssetType() = 0;
	virtual bool PrefersLivePreview() = 0;
	virtual bool IsResourceAssetType() = 0;
	// Named by what it does: a 32-bit member of the asset type
	virtual int GetTypeFlags() = 0;

	// The content extension, the additional extensions and, for resource asset types, the compiled extension;
	// ppExtensions gets GetExtensionCount() entries
	virtual int GetExtensionCount() = 0;
	virtual void GetExtensions( const char **ppExtensions ) = 0;

	virtual bool IsNontrivialChildAssetType() = 0;
	// The content extension
	virtual const char *GetExtension() = 0;
	virtual bool PrefersIconForThumbnail() = 0;
	// The key FindAssetTypeByKey matches
	virtual const char *GetKey() = 0;
	virtual bool CannotBeAMultiParentChildCompile() = 0;
	virtual bool ShouldCompileErrorFallbackToDisk() = 0;
	virtual bool ErrorOnUnrecognizedOutboundRefs() = 0;
	virtual CUtlVector< CUtlString > *GetUnrecognizedOutboundRefsErrorTypeExceptions() = 0;
	virtual const char *GetPreviewThumbnailOverlayIcon() = 0;
	virtual const CSimpleAssetTypeInfo *GetTypeInfo() = 0;
	// See SetPriority
	virtual int GetPriority() = 0;
	// The extensions of GetExtensions as strings
	virtual void GetAllExtensions( CUtlVector< CUtlString > *pExtensions ) = 0;

	virtual ~IAssetType() {}

	// Assets of the type are allocated from a pool of the asset type and initialised with IAsset::Init
	virtual IAsset *CreateAsset( IAssetSystem *pAssetSystem, uint64 nAssetId ) = 0;
	virtual void DestroyAsset( IAsset *pAsset ) = 0;
	// Named by what it does: stores the index of the asset type in the low 10 bits of the asset id
	virtual void SetAssetIdType( IAssetSystem *pAssetSystem, uint64 *pAssetId ) = 0;
	// Named by what it does: adds the extensions of the asset type to the string table of the asset system
	virtual void RegisterStrings( IAssetSystem *pAssetSystem ) = 0;
	// Resource asset types also hand 1000 - nPriority to the resource system as the priority of the
	// resource type
	virtual void SetPriority( int nPriority ) = 0;
	// Named by what it does: fills the cached name of the compile context on first use
	virtual void PrepareCompileContext( AssetDependencyUpdateContext_t *pContext ) = 0;
	// The dependencies a compile of the asset reports ( input dependencies, additional related files, child
	// resources and weak references ); returns 256 for asset types without a compiled resource
	virtual int CalculateDependencies( AssetDependencyUpdateContext_t *pContext ) = 0;
	// Named by what it does: "Tools Auto-Checkout" for 0
	virtual const char *GetChangelistDescription( int nIndex ) = 0;
	// Named by what it does: the string table entry of the required special dependency
	virtual AssetStringHandle_t GetRequiredSpecialDependency() = 0;
};

#endif // IASSETTYPE_H
