//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A test class of the Pulse entity IO
//
//=============================================================================//

#ifndef TEST_PULSE_IO_H
#define TEST_PULSE_IO_H

#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"
#include "kv3lib/kv3transfer_constants.h"

#include "schemacompiler/schemaon.h"

class CGlobalSymbol;
class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

//-----------------------------------------------------------------------------
// The virtual table of CTestPulseIOComponent, a schema class of 48 bytes (m_ComponentData, a
// CUtlString at 8, and the output m_OnComponentTestFunc at 16). The class carries a VTable
// suffix and declares virtual methods only. Five slots on both platforms, no virtual
// destructor.
//-----------------------------------------------------------------------------
abstract_class CTestPulseIOComponentVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( CTestPulseIOComponentVTable );
	// Named by what it does: this when typeName is the name of the class, null otherwise
	virtual void *CastToType( const CGlobalSymbol &typeName ) = 0;
};

//-----------------------------------------------------------------------------
// The virtual table of CTestPulseIOComponent_Derived, a schema class with no fields of its
// own (48 bytes, the size of CTestPulseIOComponent). It overrides all five slots; CastToType
// also accepts its own class name.
//-----------------------------------------------------------------------------
abstract_class CTestPulseIOComponent_DerivedVTable : public CTestPulseIOComponentVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	CLASS_USES_KV3TRANSFER_VIRTUAL_CLASSNAME( CTestPulseIOComponent_DerivedVTable );
	virtual void *CastToType( const CGlobalSymbol &typeName ) override = 0;
};

#include "schemacompiler/schemaoff.h"

#endif // TEST_PULSE_IO_H
