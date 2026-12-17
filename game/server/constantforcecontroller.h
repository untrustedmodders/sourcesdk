//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A constant force on physics bodies.
//
//=============================================================================//

#ifndef CONSTANTFORCECONTROLLER_H
#define CONSTANTFORCECONTROLLER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "imotionevent.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class CNetworkSerializerClassInfo;
struct NetworkStateChanged_t;
struct NetworkStateChangedRemove_t;

//-----------------------------------------------------------------------------
// The virtual table of CConstantForceController: IMotionEvent and the schema class virtuals. A constant force
// or torque on physics bodies (phys_thruster, phys_torque); a schema class. The game class has members this
// declaration does not have.
//-----------------------------------------------------------------------------
abstract_class CConstantForceControllerVTable : public IMotionEvent
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( CConstantForceControllerVTable );
};

#include "schemacompiler/schemaoff.h"

#endif // CONSTANTFORCECONTROLLER_H
