//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The structured data of debug snapshots.
//
//=============================================================================//

#ifndef DEBUGSNAPSHOT_H
#define DEBUGSNAPSHOT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class CNetworkSerializerClassInfo;
struct NetworkStateChanged_t;
struct NetworkStateChangedRemove_t;

//-----------------------------------------------------------------------------
// The virtual table of the schema struct DebugSnapshotBaseStructuredData_t. The base of the structured data of
// a debug snapshot (AI_BaseNPC_DebugSnapshotData_t, DebugDrawBoneTransforms_t, ... override only). The game
// class has members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class DebugSnapshotBaseStructuredData_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( DebugSnapshotBaseStructuredData_tVTable );
	virtual ~DebugSnapshotBaseStructuredData_tVTable() = 0;
};

#include "schemacompiler/schemaoff.h"

#endif // DEBUGSNAPSHOT_H
