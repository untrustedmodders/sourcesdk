//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The file access of the asset system: the disk file system of the tools, or an in-memory
//          file system for the asset system self test
//
//===========================================================================//

#ifndef IASSETFILESYSTEM_H
#define IASSETFILESYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include <memory>

#include "tier0/platform.h"
#include "tier0/fileio.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"

class CBufferString;
class CUtlBuffer;
class ICommandLine;
struct ResourceFileHeader_t;

// The parsed assettypes_common.txt / assettypes_internal.txt
class CAssetTypeConfig;

// A resource header read from a file in the background ( or from memory )
abstract_class IAsyncLoadResourceHeaderPromise
{
public:
	virtual ~IAsyncLoadResourceHeaderPromise() {}
	// Named by what it does: the file the header is read from
	virtual const char *GetFileName() = 0;
	// Named by what it does: blocks until the read is resolved
	virtual void Wait() = 0;
	// Only after the read is resolved
	virtual bool IsHeaderValid() = 0;
	// Only when IsHeaderValid()
	virtual const ResourceFileHeader_t *GetHeader() = 0;
};

abstract_class IAssetFileSystemInterface
{
public:
	virtual ~IAssetFileSystemInterface() {}

	// Named by what it does: empty in both file systems
	virtual void AssetFS_NoOp() = 0;

	virtual bool AssetFS_FileExists( const char *pFileName, const char *pPathID ) = 0;
	virtual const char *AssetFS_RelativePathToFullPath( const char *pFileName, const char *pPathID, CBufferString &fullPath ) = 0;
	virtual bool AssetFS_GetCurrentDirectory( CBufferString &directory ) = 0;

	// Named by what it does: the "CONTENTROOT" and "GAMEROOT" paths and the "CONTENT" and "GAME" search paths
	virtual void AssetFS_GetRootsAndSearchPaths( CUtlString *pContentRoot, CUtlString *pGameRoot, CUtlVector< CUtlString > *pContentSearchPaths, CUtlVector< CUtlString > *pGameSearchPaths ) = 0;

	// Named by what it does: loads the asset type configuration; nullptr with the reason in pError on failure
	virtual CAssetTypeConfig *AssetFS_LoadAssetTypeConfig( CUtlString *pError ) = 0;

	virtual bool AssetFS_GetFileCRC( const char *pFileName, uint32 *pCRC, uint64 *pFileSize ) = 0;
	virtual bool AssetFS_GetFileInfo( const char *pFileName, FioBaseFileInfo_t *pFileInfo ) = 0;
	virtual bool AssetFS_TraverseDirectoryAndWatchForChanges( const char *pDirectory, CDirTreeWatchManager::Visitor *pVisitor, uint64 nFlags ) = 0;

	// Named by what it does: hands the files changed since the last call to pVisitor
	virtual void AssetFS_VisitChangedFiles( CDirTreeWatchManager::Visitor *pVisitor ) = 0;

	// Named by what they do: true for the disk file system, and whether the file can be opened for reading
	virtual bool AssetFS_IsDiskFileSystem() = 0;
	virtual bool AssetFS_CanOpenFileForRead( const char *pFileName ) = 0;

	// Named by what it does: starts reading the header of a compiled resource; the 4-byte ids are copied into
	// the promise
	virtual std::shared_ptr< IAsyncLoadResourceHeaderPromise > AssetFS_LoadResourceHeaderAsync( const char *pFileName, const uint32 *pBlockIds, uint32 nBlockIdCount ) = 0;

	// Creates the directories of the file first
	virtual bool AssetFS_EnsureDirAndWriteFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf ) = 0;
	virtual bool AssetFS_ReadFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf, int nMaxBytes, int nStartingByte ) = 0;

	// Named by what it does: true for the self test file system
	virtual bool AssetFS_IsTestFileSystem() = 0;

	virtual ICommandLine *AssetFS_GetCommandLine() = 0;
};

#endif // IASSETFILESYSTEM_H
