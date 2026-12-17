//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The networked environment structs of a player: fog, 3D skybox, sound.
//
//=============================================================================//

#ifndef PLAYERNET_VARS_H
#define PLAYERNET_VARS_H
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
// The virtual table of the schema struct audioparams_t. The sound environment of a player, networked. The game
// class has members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class audioparams_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( audioparams_tVTable );
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;
};

//-----------------------------------------------------------------------------
// The virtual table of the schema struct fogparams_t. Fog parameters, networked. The game class has members
// this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class fogparams_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( fogparams_tVTable );
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;
};

//-----------------------------------------------------------------------------
// The virtual table of the schema struct fogplayerparams_t. The fog of a player, networked. The game class has
// members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class fogplayerparams_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( fogplayerparams_tVTable );
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;
};

//-----------------------------------------------------------------------------
// The virtual table of the schema struct sky3dparams_t. The 3D skybox of a player, networked. The game class
// has members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class sky3dparams_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( sky3dparams_tVTable );
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;
};

#include "schemacompiler/schemaoff.h"

#endif // PLAYERNET_VARS_H
