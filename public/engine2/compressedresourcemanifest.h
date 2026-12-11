//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A list of resource names stored as shared path and extension
// symbols, sent with spawn groups and save games and loaded through
// IGameResourceService::LoadCompressedGameResourceManifest.
//
//=============================================================================//

#ifndef COMPRESSEDRESOURCEMANIFEST_H
#define COMPRESSEDRESOURCEMANIFEST_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/utlstring.h>
#include <tier0/utlsymbol.h>
#include <tier0/utlstringmap.h>

class CCompressedResourceManifest
{
public:
	// One resource: the file name without path and extension, with the symbols of both
	struct CompressedResourceName_t
	{
		CUtlSymbol m_path;
		CUtlString m_baseFileName;
		CUtlSymbol m_extension;
	};

	CCompressedResourceManifest() :
		m_resources( true, 32 ),
		m_paths( 0, 16, false ),
		m_extensions( 0, 16, false )
	{
	}

	// Keyed by the full resource name, case-insensitive
	CUtlStringMap< CompressedResourceName_t > m_resources;
	CUtlSymbolTable m_paths;
	CUtlSymbolTable m_extensions;
};

#endif // COMPRESSEDRESOURCEMANIFEST_H
