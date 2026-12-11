//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Particle system definition interface ( the loaded .vpcf resource )
//
//===========================================================================//

#ifndef IPARTICLESYSTEMDEFINITION_H
#define IPARTICLESYSTEMDEFINITION_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/utlstring.h>
#include <tier0/utlvector.h>
#include <schemasystem/schematypes.h>
#include "particles/iparticlesystemmgr.h"

#include "schemacompiler/schemaon.h"

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;
class IParticleCollection;
class Vector;
struct ParticleControlPointConfiguration_t;

schema enum InheritableBoolType_t : uint32
{
	INHERITABLE_BOOL_INHERIT = 0,
	INHERITABLE_BOOL_FALSE = 1,
	INHERITABLE_BOOL_TRUE = 2,
};

//-----------------------------------------------------------------------------
// Implemented by CParticleSystemDefinition. The getters return the schema
// fields of the definition named after them.
//-----------------------------------------------------------------------------
schema class IParticleSystemDefinition
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	// Head of the list of collections that use this definition
	virtual IParticleCollection *GetFirstCollection() = 0;

	virtual int GetChildCount() = 0;
	virtual HParticleSystemDefinition GetChild( int nChild ) = 0;
	// Named by what it does: the first child marked m_bEndCap and not m_bDisableChild
	virtual HParticleSystemDefinition GetEndCapChild() = 0;

	// True when the definition, a child or an operator reads the control point
	virtual bool ReadsControlPoint( int nPoint ) = 0;
	// Named by what it does: a list of named values built on demand in tools mode;
	// the object is not declared
	virtual void *GetDebugNamedValues() = 0;

	virtual int GetSkipRenderControlPoint() = 0;
	virtual int GetAllowRenderControlPoint() = 0;
	virtual InheritableBoolType_t GetViewModelEffect() = 0;
	virtual bool IsScreenSpaceEffect() = 0;
	virtual bool HasInfiniteBounds() = 0;
	virtual float GetCullRadius() = 0;
	virtual float GetCullFillCost() = 0;
	virtual int GetCullControlPoint() = 0;
	virtual HParticleSystemDefinition GetCullReplacementDefinition() = 0;
	virtual float GetAggregateRadius() = 0;
	virtual int GetAggregationMinAvailableParticles() = 0;
	virtual HParticleSystemDefinition GetFallback() = 0;

	// Named by what they do: compare and set an integer kept on the definition
	// that is not a schema field
	virtual bool HasUserValue( int nValue ) = 0;
	virtual void SetUserValue( int nValue ) = 0;

	// m_flMaxDrawDistance, or the global default when it is negative
	virtual float GetMaxDrawDistance() = 0;
	virtual float GetMaxCreationDistance() = 0;
	virtual bool ShouldBatch() = 0;
	virtual void SetMaxParticles( int nMaxParticles ) = 0;
	virtual int GetMaxParticles() = 0;
	virtual HParticleSnapshot GetSnapshot() = 0;
	virtual int GetSnapshotControlPoint() = 0;
	virtual void GetBoundingBox( Vector &vecMin, Vector &vecMax ) = 0;

	// Case-insensitive lookup by name, NULL when not found
	virtual const ParticleControlPointConfiguration_t *FindControlPointConfiguration( const char *pName ) = 0;
	// Appends the names of all control point configurations
	virtual void GetControlPointConfigurationNames( CUtlVector< CUtlString > &names ) = 0;
	// True when every renderer has its resources ( textures and the like ) loaded
	virtual bool AreRendererResourcesLoaded() = 0;
	// Named by what it does: returns an object embedded in the definition that holds
	// the named value data; the object is not declared
	virtual void *GetNamedValueData() = 0;
	// m_bEnableNamedValues set and m_NamedValueDomain not empty
	virtual bool HasNamedValues() = 0;

	virtual ~IParticleSystemDefinition() {}

	virtual void KV3TransferSave( CKV3TransferSaveContext *pContext ) const = 0;
	virtual void KV3TransferLoad( CKV3TransferLoadContext *pContext ) = 0;
	// Returns "CParticleSystemDefinition"
	virtual const char *GetKV3TransferClassName() const = 0;
};

#include "schemacompiler/schemaoff.h"

#endif // IPARTICLESYSTEMDEFINITION_H
