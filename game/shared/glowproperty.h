#ifndef GLOWPROPERTY_H
#define GLOWPROPERTY_H

#pragma once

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
// Virtual table of CGlowProperty, the glow settings an entity embeds
// (CBaseModelEntity::m_Glow). The class carries a VTable suffix and declares virtual methods
// only: the game class of the same name is a schema class, so a module declares its own class
// with the members it needs and derives it from this one. Eight slots on both platforms, no
// virtual destructor; the save / load pair comes before the network notifications here.
//-----------------------------------------------------------------------------
abstract_class CGlowPropertyVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( CGlowPropertyVTable );

	// The network variable wrapper of the embedded member forwards the first and the last to
	// the owning entity
	DECLARE_EMBEDDED_NETWORKVAR_NOTFLATTENED()
};

#include "schemacompiler/schemaoff.h"

#endif // GLOWPROPERTY_H
