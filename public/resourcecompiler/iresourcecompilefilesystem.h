//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The file access of the resource compiler: the engine file system, or a test file system
//          installed by the asset system self test
//
//===========================================================================//

#ifndef IRESOURCECOMPILEFILESYSTEM_H
#define IRESOURCECOMPILEFILESYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"
#include "filesystem.h"

class CBufferString;
class CUtlBuffer;

abstract_class IResourceCompileFileSystemInterface
{
public:
	// Named by what it does: true for the test file system
	virtual bool RCFS_IsTestFileSystem() = 0;

	// Creates the directories of the file first
	virtual bool RCFS_EnsureDirAndWriteFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf ) = 0;
	virtual bool RCFS_ReadFile( const char *pFileName, const char *pPathID, CUtlBuffer &buf, int nMaxBytes, int nStartingByte ) = 0;
	virtual bool RCFS_FileExists( const char *pFileName, const char *pPathID ) = 0;
	virtual bool RCFS_GetAbsoluteFileCRC( const char *pAbsolutePath, uint32 *pCRC ) = 0;

	// Splits a full path under one of the roots of pPathID ( "CONTENTROOT", "GAMEROOT" or a search path id )
	// into the root, the mod ( "<mod>_addons/<addon>" for addons ) and the path relative to the mod
	virtual bool RCFS_SplitFullPath( const char *pFullPath, const char *pPathID, CBufferString *pRoot, CBufferString *pMod, CBufferString *pRelativePath ) = 0;

	virtual void RCFS_GetSearchPath( CUtlVector< CUtlString > *pPaths, const char *pPathID ) = 0;
	// Adds the path in front of the other paths of pPathID
	virtual void RCFS_AddPrioritySearchPath( const char *pPath, const char *pPathID ) = 0;
	virtual bool RCFS_RemoveSearchPath( const char *pPath, const char *pPathID ) = 0;
	virtual SearchPathStateHandle_t RCFS_SaveSearchPathState( const char *pszName ) = 0;
	virtual void RCFS_RestoreAndDestroySearchPathState( SearchPathStateHandle_t hState ) = 0;

	// Named by what it does: whether the file is a compiled test resource ( .vtest_c, .vtestdep_c ); false for
	// the engine file system
	virtual bool RCFS_IsTestResourceFile( const char *pFileName ) = 0;

	virtual const char *RCFS_RelativePathToFullPath( const char *pFileName, const char *pPathID, CBufferString &fullPath ) = 0;
	virtual bool RCFS_GetCurrentDirectory( CBufferString &directory ) = 0;
	virtual bool RCFS_IsFileInReadOnlySearchPath( const char *pFileName, const char *pPathID ) = 0;
};

#endif // IRESOURCECOMPILEFILESYSTEM_H
