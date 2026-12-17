//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The collision attribute of entities.
//
//=============================================================================//

#ifndef VPHYSICSCOLLISIONATTRIBUTE_H
#define VPHYSICSCOLLISIONATTRIBUTE_H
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
// The virtual table of the schema struct VPhysicsCollisionAttribute_t. The collision attribute of an entity,
// networked. The serializer getter comes first here, unlike in the other networked structs. The game class has
// members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class VPhysicsCollisionAttribute_tVTable
{
public:
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( VPhysicsCollisionAttribute_tVTable );
};

#include "schemacompiler/schemaoff.h"

#endif // VPHYSICSCOLLISIONATTRIBUTE_H
