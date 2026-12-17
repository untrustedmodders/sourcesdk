//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The sounds of the physics constraints (hinges, sliders) and their profile.
//
//=============================================================================//

#ifndef PHYSCONSTRAINT_SOUNDS_H
#define PHYSCONSTRAINT_SOUNDS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

//-----------------------------------------------------------------------------
// Both classes are schema classes embedded in the constraints; these classes declare their
// virtual methods only (see playerpawn_component.h for the VTable pattern): the schema-class
// prologue of a class with KV3 transfer. No virtual destructor.
//-----------------------------------------------------------------------------
abstract_class SimpleConstraintSoundProfileVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( SimpleConstraintSoundProfileVTable );
};

abstract_class ConstraintSoundInfoVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( ConstraintSoundInfoVTable );
};

#include "schemacompiler/schemaoff.h"

#endif // PHYSCONSTRAINT_SOUNDS_H
