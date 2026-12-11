//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: An asset of the asset system: the content and game files of one asset name, its
//          compile state, its dependencies and references, its tags and attributes
//
//===========================================================================//

#ifndef IASSET_H
#define IASSET_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"
#include "tier0/utlhashtable.h"
#include "resourcefile/resourcetype.h"
#include "assetsystem/iassetsystem.h"

class IAssetDir;
class IAssetType;
class KeyValues;
class KeyValues3;
class CUtlBuffer;
class CBufferString;
class CLargeVarBitVec;

// The bitmap interface of bitmap assets ( a second base of the bitmap asset class )
class IBitmapAsset;

// Named by what it holds: an entry of the full dependency list of a resource asset ( the packed asset id of the
// dependency with its location in the top bits first, then flags of the dependency )
struct AssetDependencyEntry_t;

// Named by what it holds: an entry of the asset to 16-bit value map of a resource asset
struct AssetRelatedValue_t
{
	IAsset *m_pAsset;
	// The 16-bit value, zero extended
	uint32 m_nValue;
};

// An engine command of the asset type ( assettypeinfo.h )
struct AssetEngineCommand_t;

// An asset tag ( the asset tag VData of the tag table )
class CAssetTagInfo;

// Named by what it does: a cache of file CRCs that IAsset::UpdateFileCRCs reads ( flag 4 ) and fills ( flag 8 );
// the asset system gets one from the resource system and deletes it when the update is done
abstract_class IAssetFileCRCCache
{
public:
	virtual ~IAssetFileCRCCache() {}
	// Named by what they do: the cached CRC of a file ( false when not cached ), and stores the CRC of a file
	virtual bool GetCachedCRC( const char *pszFilename, uint32 *pCRC ) = 0;
	virtual void SetCachedCRC( const char *pszFilename, uint32 nCRC ) = 0;
};

// Where the files of an asset live
enum AssetLocation_t
{
	ASSET_LOCATION_INVALID = -1,

	ASSET_LOCATION_GAME = 0,
	ASSET_LOCATION_CONTENT,

	ASSET_LOCATION_COUNT
};

// Index of a mod in search path order ( smaller is leafier )
typedef int ModSearchIndex_t;
#define MOD_SEARCH_INDEX_INVALID ( ModSearchIndex_t( -1 ) )
// The leafiest mod for the given asset location
#define MOD_SEARCH_INDEX_LEAFIEST_FOR_LOCATION ( ModSearchIndex_t( -2 ) )
// The leafiest mod for the whole asset ( across all locations )
#define MOD_SEARCH_INDEX_LEAFIEST_FOR_ASSET ( ModSearchIndex_t( -3 ) )
// The leafiest mod for all assets
#define MOD_SEARCH_INDEX_LEAFIEST_MOD ( ModSearchIndex_t( 0 ) )

// What CompileState returns
enum AssetFileCompileState_t
{
	// Up to date ( or always up to date: no compiled state, read-only compiled information, empty assets )
	ASSET_FILE_COMPILED = 0,
	// Out of date ( no game file, corrupt game file, invalid dependency information, out-of-date dependencies )
	ASSET_FILE_UNCOMPILED = 1,
	// Named by what it means: "Resource Compile Failed"
	ASSET_FILE_COMPILE_FAILED = 2,
	// Named by what it means: the compile state cannot be determined yet
	ASSET_FILE_COMPILE_STATE_PENDING = 3,
};

// How RecompileAsset treats the parents of a child resource
enum class ResourceCompileMode_t : int
{
	FORCE_PARENTS = 1,
};

// Asset names are kept as packed ids: asset type, file name, directory, mod and location fields.
// Most "_Transient" strings live in a small ring of buffers and must be copied by the caller.
abstract_class IAsset
{
public:
	// Named by what they do: the asset name ( the asset relative path with its extension ), and the same written
	// into pName
	virtual const char *GetName() = 0;
	virtual const char *FormatName( CBufferString *pName ) = 0;
	// Named by what it does: the file name field of the asset name ( no directory, no extension )
	virtual const char *GetBaseName() = 0;

	virtual const char *GetAbsolutePath_Transient( AssetLocation_t nLocation, ModSearchIndex_t nModFilter = MOD_SEARCH_INDEX_LEAFIEST_FOR_LOCATION ) = 0;
	virtual bool HasFileInLocation( AssetLocation_t nLocation, ModSearchIndex_t nModFilter = MOD_SEARCH_INDEX_LEAFIEST_FOR_LOCATION ) = 0;
	// Named by what they do: whether a file exists in any location, and the mod relative path of the active file of
	// a location
	virtual bool HasAnyFile() = 0;
	virtual const char *GetRelativePath( AssetLocation_t nLocation ) = 0;
	// Checks the file out from revision control; false for read-only mods and missing files
	virtual bool EnsureFileWritable( AssetLocation_t nLocation, ModSearchIndex_t nModFilter ) = 0;

	virtual IAssetType *GetAssetType() = 0;
	// The name of the mod GetMod returns
	virtual const char *GetModName() = 0;

	// The compiled resource ( resource assets only; 0 / nullptr otherwise )
	virtual ResourceType_t GetResourceType() = 0;
	// The handle of the loaded resource; nullptr when it is not loaded
	virtual ResourceHandle_t GetResourceHandle() = 0;
	virtual ResourceId_t GetResourceId() = 0;

	// Queues the asset ( and the assets that reload with it ) for a reload
	virtual void AddToReloadQueue( const char *pszReason, int nQueueSelf ) = 0;
	// Named by what they do: whether the asset is loaded ( resource or bitmap cache ), and whether it can be
	// reloaded ( pReason gets why not )
	virtual bool IsLoaded() = 0;
	virtual bool CanReload( CUtlString *pReason ) = 0;
	// Named by what it does: 0 when the instance info is up to date, 1 when it was never built, 2 while an update is
	// pending, 255 otherwise
	virtual uint8 GetInstanceInfoState() = 0;

	virtual bool RecompileAsset( ResourceCompileMode_t nMode = ResourceCompileMode_t::FORCE_PARENTS, KeyValues *pCompileOptions = nullptr, bool bInMemory = false, void *pCompileContext = nullptr, bool bWaitForQuietInputs = true ) = 0;
	// Named by what it does: whether the asset can be recompiled ( pReason gets why not )
	virtual bool CanRecompile( CUtlString *pReason ) = 0;
	virtual AssetFileCompileState_t CompileState() = 0;

	// Named by what they do: a load request counter ( the cache request is updated on every change )
	virtual void AddLoadRequest() = 0;
	virtual void ReleaseLoadRequest() = 0;

	// Named by what they do: compiles the content in memory instead of from disk ( resource assets ), and the content
	// and compiled data of that replacement
	virtual bool SetInMemoryReplacement( CUtlBuffer &content, KeyValues *pCompileOptions ) = 0;
	virtual CUtlBuffer *GetInMemoryReplacementContent() = 0;
	virtual void *GetInMemoryReplacementData() = 0;
	// "Discarding in-memory replacement"
	virtual void DiscardInMemoryReplacement() = 0;

	// Dependencies ( this asset uses them ) and the reverse lists ( assets that use this one ); bRecursive follows
	// the lists. Clear the vector first.
	// Compile dependencies of a location ( ASSET_LOCATION_INVALID: both )
	virtual void GetCompileDependencies( CUtlVector< IAsset * > *pAssets, bool bRecursive, AssetLocation_t nLocation ) = 0;
	virtual void GetAssetsDependingOnMe( CUtlVector< IAsset * > *pAssets, bool bRecursive, AssetLocation_t nLocation ) = 0;
	// Named by what they do: the assets AddToReloadQueue also queues, and the reverse list
	virtual void GetReloadTargets( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetReloadSources( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetStrongReferences( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetAssetsStrongReferencingMe( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetWeakReferences( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetAssetsWeakReferencingMe( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetChildAssets( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetParentAssets( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	// Named by what they do: the number of strong and weak references, and of the assets referencing this one
	virtual int GetReferenceCount( bool bRecursive ) = 0;
	virtual int GetReferencedByCount( bool bRecursive ) = 0;
	// Named by what they do: one collector of the dependency graph, called with an internal flag set and clear
	virtual void GetAllDependencies( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	virtual void GetAllDirectDependencies( CUtlVector< IAsset * > *pAssets, bool bRecursive ) = 0;
	// Named by what it does: the dependencies the asset system does not know ( "missing dependency" ); false when
	// there are none
	virtual bool GetMissingDependencies( CUtlVector< CUtlString > *pNames, bool bRequiredOnly ) = 0;

	// Named by what they do: dependencies on files that are no assets; nType 0 counts all ( 1 content dependency,
	// 2 game dependency, 3 reference, 4 weak reference )
	virtual int GetNonAssetDependencyCount( int nType ) = 0;
	virtual bool GetNonAssetDependency( int nType, int nIndex, CUtlString *pName, int *pType, bool *pOptional ) = 0;
	// Named by what it does: !HasAnyFile()
	virtual bool IsEmpty() = 0;

	// Named by what they do: the fingerprint of the compiled inputs, and of the inputs and their dependencies
	virtual uint32 CalculateFingerprint( bool bIncludeChildren ) = 0;
	virtual uint32 CalculateRecursiveFingerprint( int nMode ) = 0;

	// "Additional Related File": a related file and the asset that owns it ( nullptr when it is no asset )
	virtual int GetAdditionalRelatedFileCount() = 0;
	virtual const char *GetAdditionalRelatedFileName( int nIndex ) = 0;
	virtual AssetLocation_t GetAdditionalRelatedFileLocation( int nIndex ) = 0;
	virtual IAsset *GetAdditionalRelatedFileAsset( int nIndex ) = 0;

	// Named by what it does: true when every file of the asset is in a read-only mod; pModName gets the mod name
	virtual bool IsInReadOnlyMod( CUtlString *pModName ) = 0;

	// Named by what they do: attributes the compile reported ( "IsChildResource", ... ): int, float and string
	// values by name ( "!name", "!type", "!type_raw" are built in ), and every name and value of a kind
	virtual bool GetIntAttribute( const char *pszName, int *pValue ) = 0;
	virtual bool GetFloatAttribute( const char *pszName, float *pValue ) = 0;
	virtual bool GetStringAttribute( const char *pszName, CUtlString *pValue ) = 0;
	virtual void GetIntAttributes( CUtlVector< CUtlString > *pNames, CUtlVector< int > *pValues ) = 0;
	virtual void GetFloatAttributes( CUtlVector< CUtlString > *pNames, CUtlVector< float > *pValues ) = 0;
	virtual void GetStringAttributes( CUtlVector< CUtlString > *pNames, CUtlVector< CUtlString > *pValues ) = 0;

	// Named by what it does: the bitmap interface of bitmap assets; nullptr for other assets
	virtual IBitmapAsset *GetBitmapAsset() = 0;

	// Named by what they do: the per-user settings of the asset ( _toolsettings\asset_settings\<type>\<name>_user.txt )
	virtual bool LoadUserSettings( bool *pFileExists, KeyValues3 *pSettings ) = 0;
	virtual bool SaveUserSettings( bool *pFileWritten, const KeyValues3 *pSettings ) = 0;

	virtual const char *GetCompileStateReason_Transient() = 0;

	// Named by what they do: a list of names with a flag kept with the resource information
	virtual int GetCompileOutputCount() = 0;
	virtual bool GetCompileOutput( int nIndex, CUtlString *pName, bool *pFlag ) = 0;

	// Named by what they do: the asset id ( asset type in the low 10 bits ), and only its file name field
	virtual uint64 GetAssetId() = 0;
	virtual uint64 GetAssetIdNameField() = 0;
	// Named by what they do: the search order entry of the mod, and the leafiest mod of the active files
	virtual AssetModHandle_t GetModOrder() = 0;
	virtual AssetModHandle_t GetMod() = 0;
	// Named by what they do: whether a file is in nMod or a less leafy mod ( true without files ), whether a file is
	// in one of the mods of the bit vector, and whether a location has more than one file
	virtual bool HasFileInModOrBase( ModSearchIndex_t nMod ) = 0;
	virtual bool HasFileInMods( const CLargeVarBitVec &mods ) = 0;
	virtual bool HasMultipleFiles() = 0;
	// Named by what it does: the "IsChildResource" attribute is set and the asset type is not a nontrivial child
	// asset type
	virtual bool IsChildResource() = 0;

	// Tags ( 16-bit symbols of the asset tag table )
	// Named by what they do: whether a tag of the asset is a hidden tag, whether the asset has the tag, its tags,
	// its tag infos, remove and add a tag, and whether it has a tag without an owner
	virtual bool HasHiddenTag() = 0;
	virtual bool HasTag( uint16 nTag ) = 0;
	virtual void GetTags( CUtlVector< uint16 > *pTags ) = 0;
	virtual void GetTagInfos( CUtlVector< const CAssetTagInfo * > *pTagInfos ) = 0;
	virtual bool RemoveTag( uint16 nTag ) = 0;
	virtual void AddTag( uint16 nTag ) = 0;
	virtual bool HasUnownedTag() = 0;

	// Named by what they do: the number of files of a location, and the mod relative path of one of them
	virtual int GetFileCount( AssetLocation_t nLocation ) = 0;
	virtual const char *GetFileRelativePath( AssetLocation_t nLocation, int nIndex ) = 0;

	// Named by what it does: the engine commands of the asset type, "%r" replaced by the asset name and "%m" by its
	// mod name
	virtual void GetEngineCommands( CUtlVector< AssetEngineCommand_t > *pCommands ) = 0;

	// "Asset '%s' auto-recompile suppressed / unsuppressed": a counter
	virtual void SuppressAutoRecompile( bool bSuppress ) = 0;
	virtual bool IsAutoRecompileSuppressed() = 0;
	// Named by what it does: logs the compile state and the full dependency list ( "Checking compile state for
	// asset" )
	virtual void LogCompileState() = 0;

	// Named by what they do: assets kept with the resource information, a map from assets to 16-bit values and a
	// lookup in it
	virtual void GetRelatedAssets( CUtlVector< IAsset * > *pAssets ) = 0;
	virtual void GetRelatedAssetValues( CUtlVector< AssetRelatedValue_t > *pValues ) = 0;
	virtual uint16 GetRelatedAssetValue( IAsset *pAsset ) = 0;

	// Named by what it does: the parent ( in the mod of the asset ) that has to recompile to update this asset; the
	// asset itself when it can recompile
	virtual IAsset *GetRecompileParent() = 0;

	// Named by what they do: the directory field and the extension field of the asset name
	virtual const char *GetDirectory() = 0;
	virtual const char *GetExtension() = 0;

	// Named by what it does: refreshes the CRCs of the files ( nFlags: 1 all files, 4 read the cache, 8 write the
	// cache ); returns the number of files, *pTotalBytes the bytes read
	virtual int UpdateFileCRCs( uint32 nFlags, IAssetFileCRCCache *pCache, uint64 *pTotalBytes ) = 0;
	virtual bool Test_DoIDependOnAssetWithCRC( const char *pszAssetName, uint32 nCRC, bool bArg1, bool bArg2 ) = 0;

	// Named by what it does: the size field of the active file entry of the game location
	virtual uint64 GetFileSize() = 0;

	virtual IAssetDir *GetAssetDir() = 0;
	// Named by what it does: whether the asset is in pDir ( or below it when bRecursive )
	virtual bool IsInAssetDir( IAssetDir *pDir, bool bRecursive ) = 0;

	// Named by what they do: copies of three lists of the resource information
	virtual void GetFullDependencyList( CUtlVector< AssetDependencyEntry_t > *pEntries ) = 0;
	virtual void GetInputDependencyIds( CUtlVector< uint64 > *pIds ) = 0;
	virtual void GetOutputDependencyIds( CUtlVector< uint64 > *pIds ) = 0;

	// Named by what it does: reloads a loaded resource ( or bitmap ) that is out of date. A resource that is not
	// loaded itself adds the loaded assets it parents to pAssetsToReload with the reason instead
	virtual bool Reload( const char *pszReason, CUtlHashtable< IAsset *, const char * > *pAssetsToReload ) = 0;

	virtual ~IAsset() {}

	// Named by what it does: sets the asset type index and the asset id, then builds the resource information for
	// resource asset types
	virtual void Init( IAssetSystem *pAssetSystem, IAssetType *pAssetType, uint64 nAssetId ) = 0;
	// Named by what it does: "[manifest: Loaded]", "[manifest: Waiting]", "[no manifest]" or "[Not a resource]"
	virtual CUtlString GetLoadStateDescription() = 0;
	// Named by what it does: creates or releases the cache request of the asset ( the resource manifest or the
	// bitmap read ) to match the load request count
	virtual void UpdateCacheRequest( bool bBlocking ) = 0;
};

#endif // IASSET_H
