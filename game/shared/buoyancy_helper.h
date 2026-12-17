//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Buoyancy of physics bodies.
//
//=============================================================================//

#ifndef BUOYANCY_HELPER_H
#define BUOYANCY_HELPER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "imotionevent.h"
#include "networksystem/networkvar_vtable.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class CNetworkSerializerClassInfo;
struct NetworkStateChanged_t;
struct NetworkStateChangedRemove_t;

//-----------------------------------------------------------------------------
// The virtual table of CBuoyancyHelper: IMotionEvent and the schema class virtuals. Buoyancy of the bodies in
// water; an IMotionEvent of its own and a schema class. The game class has members this declaration does not
// have.
//-----------------------------------------------------------------------------
abstract_class CBuoyancyHelperVTable : public IMotionEvent
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( CBuoyancyHelperVTable );
	DECLARE_EMBEDDED_NETWORKVAR()
};

#include "schemacompiler/schemaoff.h"

#endif // BUOYANCY_HELPER_H
