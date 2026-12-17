//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Render attributes of entities.
//
//=============================================================================//

#ifndef ENTITYRENDERATTRIBUTE_H
#define ENTITYRENDERATTRIBUTE_H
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
// The virtual table of the schema struct EntityRenderAttribute_t. A render attribute of an entity, networked.
// The game class has members this declaration does not have.
//-----------------------------------------------------------------------------
abstract_class EntityRenderAttribute_tVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR()
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( EntityRenderAttribute_tVTable );
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;
};

#include "schemacompiler/schemaoff.h"

#endif // ENTITYRENDERATTRIBUTE_H
