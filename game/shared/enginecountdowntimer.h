//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A countdown in engine time.
//
//=============================================================================//

#ifndef ENGINECOUNTDOWNTIMER_H
#define ENGINECOUNTDOWNTIMER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "networksystem/networkvar_vtable.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class CNetworkSerializerClassInfo;
struct NetworkStateChanged_t;
struct NetworkStateChangedRemove_t;

//-----------------------------------------------------------------------------
// The virtual table of the schema struct EngineCountdownTimer. A countdown in engine time. The game class has
// members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class EngineCountdownTimerVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( EngineCountdownTimerVTable );
};

#include "schemacompiler/schemaoff.h"

#endif // ENGINECOUNTDOWNTIMER_H
