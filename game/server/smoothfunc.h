#ifndef SMOOTHFUNC_H
#define SMOOTHFUNC_H

#pragma once

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

//-----------------------------------------------------------------------------
// Virtual table of CSmoothFunc, a smoothing function of the server. The class carries a VTable
// suffix and declares virtual methods only: the game class of the same name is a schema class,
// so a module declares its own class with the members it needs and derives it from this one.
// Four slots on both platforms, no virtual destructor.
//-----------------------------------------------------------------------------
abstract_class CSmoothFuncVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( CSmoothFuncVTable );
};

#include "schemacompiler/schemaoff.h"

#endif // SMOOTHFUNC_H
