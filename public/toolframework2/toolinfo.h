//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The tools the tools framework knows: engine tools ( tool libraries ) and external tools ( programs )
//
//===========================================================================//

#ifndef TOOLINFO_H
#define TOOLINFO_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier1/utlvector.h"

#include "schemacompiler/schemaon.h"

schema class CBaseToolInfo
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlString m_Name;
	CUtlString m_OverrideToolShortcutName;
	CUtlString m_FriendlyName;
	CUtlString m_ToolIcon;
};

schema class CEngineToolInfo : public CBaseToolInfo
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlString m_Library;
	CUtlString m_InterfaceName;
	bool m_bShowInRevisionSubMenu;
	bool m_bShowInToolsMenu;
	bool m_bIsSecondaryTool;
	bool m_bDoNotWarnAboutLargeAssetBatches;
	bool m_bIsWorkshopManagerTool;
	bool m_bIsWorkshopItemTool;
	bool m_bCanHighlightSubassets;
	CUtlVector< CUtlString > m_AssetTypes;
	CUtlVector< CUtlString > m_LimitToMods;
	CUtlVector< CUtlString > m_ExcludeFromMods;

	// Not registered in the schema. Named by what it holds: the tool index IToolFramework2::FindTool and the
	// asset lookups return for this tool ( 0xFF from the constructor )
	noschema uint8 m_nToolIndex;
};

schema class CExternalToolInfo : public CBaseToolInfo
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlString m_Executable;
	CUtlString m_Args;
	CUtlString m_ArgsWithLineColumn;
	CUtlString m_WorkingDir;
	CUtlString m_MatchSystemExecutable;
	CUtlVector< CUtlString > m_SupportedExts;
	CUtlVector< CUtlString > m_PriorityExts;
	bool m_bDebugCommandline;
};

#include "schemacompiler/schemaoff.h"

#endif // TOOLINFO_H
