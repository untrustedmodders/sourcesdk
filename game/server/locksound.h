//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The lock sounds of doors and buttons.
//
//=============================================================================//

#ifndef LOCKSOUND_H
#define LOCKSOUND_H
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
// The virtual table of the schema struct locksound_t. The lock and unlock sounds of a door or button. The game
// class has members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class locksound_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( locksound_tVTable );
};

#include "schemacompiler/schemaoff.h"

#endif // LOCKSOUND_H
