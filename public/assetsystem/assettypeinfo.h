//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The asset type configuration ( assettypes_common.txt / assettypes_internal.txt ) as read into the
//          asset system: one asset type info per asset type
//
//===========================================================================//

#ifndef ASSETTYPEINFO_H
#define ASSETTYPEINFO_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/bufferstring.h"
#include "tier1/utlvector.h"
#include "schemasystem/schematypes.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class CResourceAssetTypeInfo;
class CBitmapAssetTypeInfo;
class CMapAssetTypeInfo;
class CVMMDAssetTypeInfo;
class CSubassetTypeInfo;
class CAssetWarning;

// An engine command an asset type offers for its assets
schema struct AssetEngineCommand_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	CBufferString m_Command;
	CBufferString m_Icon;
	CBufferString m_Description;
	bool m_bBringEngineToFront;
};

// The game implements the virtual methods.
schema class CSimpleAssetTypeInfo
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding();
	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext );
	// Name of the most derived class
	virtual const char *GetKV3TransferClassName() const;

	virtual ~CSimpleAssetTypeInfo();

	// Named by what they do: this as the derived info class, nullptr for other classes
	virtual CResourceAssetTypeInfo *GetResourceAssetTypeInfo();
	virtual const CResourceAssetTypeInfo *GetResourceAssetTypeInfo() const;
	virtual CBitmapAssetTypeInfo *GetBitmapAssetTypeInfo();
	virtual const CBitmapAssetTypeInfo *GetBitmapAssetTypeInfo() const;
	virtual CMapAssetTypeInfo *GetMapAssetTypeInfo();
	virtual const CMapAssetTypeInfo *GetMapAssetTypeInfo() const;
	virtual CVMMDAssetTypeInfo *GetVMMDAssetTypeInfo();
	virtual const CVMMDAssetTypeInfo *GetVMMDAssetTypeInfo() const;

public:
	// Not registered in the schema. Named by what it holds: the name of the type's entry in the "assettypes" table
	// of the asset type configuration ( "material_asset", "model_asset", ... ), set after the table is read; the
	// key IAssetType::GetKey returns and IAssetSystem::FindAssetTypeByKey matches
	noschema CUtlString m_Key;

	CUtlString m_FriendlyName;
	CUtlString m_Ext;
	CUtlString m_IconLg;
	CUtlString m_IconSm;
	CUtlVector< CUtlString > m_SuppressSubstrings;
	CUtlVector< CUtlString > m_AdditionalExtensions;
	CUtlVector< AssetEngineCommand_t > m_EngineCommands;
	CUtlVector< CUtlString > m_LimitToMods;
	CUtlVector< CUtlString > m_ExcludeFromMods;
	CUtlVector< CUtlString > m_HideForRetailMods;
	CUtlString m_PreviewThumbnailOverlayIcon;
	bool m_bErrorOnUnrecognizedOutboundRefs;
	CUtlVector< CUtlString > m_UnrecognizedOutboundRefsErrorTypeExceptions;
	bool m_bHideTypeByDefault;
	bool m_bCannotBeShown;
	bool m_bIsNontrivialChildAssetType;
	bool m_bSuppressFullFingerprintCalculation;
	bool m_bIgnoreCompiledState;
	bool m_bContentFileIsText;
	bool m_bPrefersLivePreview;
	bool m_bPresentInGameTree;
	bool m_bShouldCompileErrorFallbackToDisk;
	int32 m_nAssetTypeVersion;
	int32 m_nAssetThumbnailVersion;
	CUtlString m_Test_InjectSearchable;
};

schema class CAssetTypeConfig
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlVector< CSimpleAssetTypeInfo * > m_AssetTypes;
	CUtlVector< CSubassetTypeInfo * > m_SubassetTypes;
	CUtlVector< CAssetWarning * > m_AssetWarnings;
};

#include "schemacompiler/schemaoff.h"

#endif // ASSETTYPEINFO_H
