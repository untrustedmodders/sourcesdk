//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A running particle effect ( CParticleCollection )
//
//===========================================================================//

#ifndef IPARTICLECOLLECTION_H
#define IPARTICLECOLLECTION_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/basetypes.h>
#include <tier0/bitvec.h>
#include <tier0/utlstring.h>
#include <tier0/utlvector.h>
#include <tier1/utlobjectreference.h>
#include <schemasystem/schematypes.h>
#include <resourcesystem/resourcehandletypes.h>
#include <materialsystem2/imaterial2.h>
#include "particles/iparticlesystemmgr.h"

#include "schemacompiler/schemaon.h"

class CBufferString;
class CModelHitBoxesInfo;
class CSceneObject;
class CTransform;
class CUtlStringToken;
class IParticleSystemQuery;
class IRenderContext;
class ISceneLayer;
class ISceneView;
class Quaternion;
class Vector;
struct ParticleSystemDefinitionConstants_t;

FORWARD_DECLARE_HANDLE( RenderBufferHandle_t );

// Modes of IParticleCollection::Restart
enum EParticleRestartMode_t
{
	RESTART_NORMAL = 0,
	RESTART_RESET_AND_MAKE_SURE_EMITS_HAPPEN = 1,
	// Named by what it does: also resets the simulation time and the previous control points
	RESTART_FULL = 2,
};

// IParticleCollection::GetFlags / SetFlags / RemoveFlags
enum ParticleCollectionFlags_t : uint32
{
	PCFLAGS_FIRST_FRAME = ( 1 << 0 ),
	PCFLAGS_PREV_CONTROL_POINTS_INITIALIZED = ( 1 << 1 ),
	PCFLAGS_IGNORE_NONWORLD_RENDERING = ( 1 << 2 ),
	PCFLAGS_SLEEPING = ( 1 << 3 ),
	PCFLAGS_NEEDS_SLEEPING_SIMULATION = ( 1 << 4 ),
	PCFLAGS_NEVER_SLEEP = ( 1 << 5 ),
	PCFLAGS_KILLABLE_DELAYED_CHILD = ( 1 << 6 ),
};

//-----------------------------------------------------------------------------
// Implemented by CParticleCollection. Created and destroyed by IParticleSystemMgr.
// A collection keeps its child collections in a list; most setters below also
// apply to the children. "Attribute" is a particle attribute index ( XYZ, RADIUS, ... ),
// "particle" an index into the particles of the collection.
//-----------------------------------------------------------------------------
schema class IParticleCollection
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	// pOwner of IParticleSystemMgr::CreateParticleCollection
	virtual void *GetOwner() = 0;
	virtual void SetAssociatedObject( void *pObject ) = 0;
	virtual void *GetAssociatedObject() = 0;

	// Named by what they do: the object the named values of the definition are looked up in.
	// The collection owns it and deletes it when another one is set or the collection is destroyed
	virtual void SetNamedValueSource( void *pSource ) = 0;
	virtual void *GetNamedValueSource() = 0;

	// Named by what they do: a pointer kept for the caller; the particle system never reads it
	virtual void SetUserData( void *pData ) = 0;
	virtual void *GetUserData() = 0;

	// The definition is set
	virtual bool IsValid() = 0;
	// Neither this nor a child collection has a definition
	virtual bool IsFullyValid() = 0;
	virtual HParticleSystemDefinition GetDefinition() = 0;

	virtual IParticleCollection *GetParentCollection() = 0;
	virtual IParticleCollection *GetFirstChildCollection() = 0;
	virtual IParticleCollection *GetNextSiblingCollection() = 0;
	virtual IParticleCollection *GetNextCollectionUsingSameDef() = 0;

	// Named by what it does: the flags of the enabled renderers ORed together at creation
	virtual int GetRendererFlags() = 0;

	virtual bool IsControlPointSet( int nPoint ) = 0;
	virtual void SetControlPoint( int nPoint, const Vector &vecPosition ) = 0;
	virtual void SetControlPointObject( int nPoint, void *pObject ) = 0;
	virtual void SetControlPointOrientation( int nPoint, const Vector &vecForward, const Vector &vecRight, const Vector &vecUp ) = 0;
	// Named by what it does: SetControlPointOrientation from a quaternion
	virtual void SetControlPointOrientationQuaternion( int nPoint, const Quaternion &qOrientation ) = 0;
	// bUpdateSleepTime: a collection without a parent also renews the time it goes to sleep at
	virtual void SetControlPointSnapshot( int nPoint, HParticleSnapshot hSnapshot, bool bUpdateSleepTime ) = 0;
	virtual void SetControlPointModel( int nPoint, CWeakHandle< InfoForResourceTypeCModel > hModel ) = 0;

	// Named by what it does: sets the named values the definition declares locally ( m_NamedValueLocals )
	virtual void ApplyNamedValueLocals() = 0;

	// Named by what it does: the internal 224-byte state of the control point
	virtual void *GetControlPointData( int nPoint ) = 0;
	virtual void GetControlPointOrientation( int nPoint, Vector *pForward, Vector *pRight, Vector *pUp ) = 0;
	// Logs an error and returns NULL above the highest control point the operators read
	virtual void *GetControlPointObject( int nPoint ) = 0;
	virtual HParticleSnapshot GetControlPointSnapshot( int nPoint ) = 0;
	virtual const CModelHitBoxesInfo &ControlPointHitBox( int nPoint ) = 0;
	virtual bool ReadsControlPoint( int nPoint ) = 0;
	virtual bool IsNonPositionalControlPoint( int nPoint ) = 0;

	virtual void Restart( EParticleRestartMode_t eMode ) = 0;
	// Stops the emission, restarts with RESTART_FULL and starts the emission again
	virtual void FullRestart() = 0;
	virtual void Simulate( float flTimeStep ) = 0;
	// Named by what it does: recomputes the bounds and passes them to the scene object
	virtual void UpdateBounds() = 0;
	virtual void SkipToTime( float flTime, bool bForceEmission ) = 0;
	virtual float GetSimulationTime() = 0;
	virtual bool IsFinished() = 0;
	// FLT_MAX with PCFLAGS_NEVER_SLEEP
	virtual float GetNextSleepTime() = 0;
	virtual void UpdateNextSleepTime() = 0;
	// m_flMaximumTimeStep of the definition
	virtual float GetMaximumTimeStep() = 0;

	virtual float GetFloatAttributeValue( int nAttribute, int nParticle ) = 0;
	virtual int GetIntAttributeValue( int nAttribute, int nParticle ) = 0;
	virtual Vector GetVectorAttributeValue( int nAttribute, int nParticle ) = 0;

	// Named by what it does: a copy of the 200-byte block of constants the definition
	// computes when it is loaded
	virtual ParticleSystemDefinitionConstants_t GetDefinitionConstants() = 0;
	// Named by what they do: the GPU buffers of a GPU particle system; the second is
	// double-buffered
	virtual RenderBufferHandle_t GetGPUParticleBuffer() = 0;
	virtual RenderBufferHandle_t GetGPUCurrentBuffer() = 0;

	virtual void SetFloatAttributeValue( int nAttribute, int nParticle, float flValue ) = 0;
	virtual void SetIntAttributeValue( int nAttribute, int nParticle, int nValue ) = 0;
	virtual void SetVectorAttributeValue( int nAttribute, int nParticle, const Vector &vecValue ) = 0;
	virtual Vector SumVectorAttribute( int nAttribute ) = 0;
	virtual float SumFloatAttribute( int nAttribute ) = 0;

	// Named by what they do: ask the material proxy and status effect renderers to fill the
	// attributes in pAttributes / to apply their material to pSceneObject
	virtual void GetRendererMaterialAttributes( void *pAttributes ) = 0;
	virtual void ApplyRendererMaterial( CSceneObject *pSceneObject ) = 0;

	virtual bool IsBoundsValid() = 0;
	virtual const Vector &MinBounds() = 0;
	virtual const Vector &MaxBounds() = 0;
	virtual const Vector &MinUnbloatedBounds() = 0;
	virtual const Vector &MaxUnbloatedBounds() = 0;
	virtual void SetMinBounds( Vector vecMins ) = 0;
	virtual void SetMaxBounds( Vector vecMaxs ) = 0;
	virtual bool BloatBoundsUsingControlPoint() = 0;

	virtual void DrawDebug( IRenderContext *pRenderContext, const ISceneView *pView, ISceneLayer *pLayer, int nFlags ) = 0;
	// Named by what it does: while set, the render callback of the collection skips its renderers
	virtual void SetRenderSuppressed( bool bSuppressed ) = 0;

	virtual void StartEmission( bool bInfiniteOnly ) = 0;
	virtual void StopEmission( bool bInfiniteOnly, bool bRemoveAllParticles, bool bWakeOnStop, bool bPlayEndCap ) = 0;
	virtual bool IsEmissionStopped() = 0;
	virtual bool IsEmitting() = 0;
	// Named by what it does: sets the end cap state; children started with a delay keep
	// theirs unless bForce is set
	virtual void SetInEndCap( bool bInEndCap, bool bForce ) = 0;
	virtual float GetMinimumTimeStepModifier() = 0;
	virtual void StartQueuedEmission() = 0;
	virtual void SetDormant( bool bDormant ) = 0;
	virtual bool IsDormant() = 0;

	// Named by what it does: a GPU particle system, or a CPU one with particles
	virtual bool HasParticles() = 0;
	// bIncludeChildren: the total of the collection and its children
	virtual int ActiveParticleCount( bool bIncludeChildren ) = 0;
	virtual int AllocatedParticleCount() = 0;
	virtual int GetMaxAllowedParticleCount() = 0;
	// m_bIsGPUParticleSystem of the definition
	virtual bool IsGPUParticleSystem() = 0;
	// Named by what it does: this collection or a child is a GPU particle system
	virtual bool HasGPUParticleSystem() = 0;
	// Returns the number of particles added
	virtual int AddActiveParticles( int nCount ) = 0;

	virtual float GetDefCullRadius() = 0;
	virtual int GetDefCullControlPoint() = 0;
	virtual void SetQueuedStartEmission( bool bQueued ) = 0;
	virtual bool GetQueuedStartEmission() = 0;
	virtual bool IsFrozen() = 0;
	virtual void SetFrozen( bool bFrozen ) = 0;

	// Named by what they do: a float kept for the caller ( 1 by default ); the particle
	// system never reads it
	virtual float GetUserScale() = 0;
	virtual void SetUserScale( float flScale ) = 0;

	// Also sets the snapshot control point of the definition
	virtual void SetSnapshot( HParticleSnapshot hSnapshot ) = 0;
	virtual void SetLayerMatchID( CUtlStringToken nLayerMatchID ) = 0;
	// Text of the text renderers, measured with the font
	virtual void SetText( const char *pszText, uint32 nFont ) = 0;

	// Model list overrides of the renderers, applied when nGroupID is m_nGroupID of the definition.
	// AddModellistOverrideElement returns the index of the element, -1 when it was not added
	virtual int AddModellistOverrideElement( const CStrongHandle< InfoForResourceTypeCModel > &hModel, float flSpawnProbability, int nGroupID ) = 0;
	virtual void ClearModellistOverride( int nGroupID ) = 0;
	virtual void SetVData( CUtlString sVData ) = 0;

	// Named by what it does: pData points into the operator data of the collection
	virtual bool OwnsOperatorData( const void *pData ) = 0;

	virtual ~IParticleCollection() {}

	// NULL sets the built-in query
	virtual void SetQueryInterface( IParticleSystemQuery *pQuery ) = 0;
	// MSVC orders the two overloads in reverse
	virtual void SetAttributeToConstant( int nAttribute, float flValue ) = 0;
	virtual void SetAttributeToConstant( int nAttribute, float flValueX, float flValueY, float flValueZ ) = 0;

	// The texture all renderers use instead of their own
	virtual void SetOverrideTexture( HRenderTexture hTexture ) = 0;
	// Named by what it does: the renderers use hReplacement where they would use hTexture
	virtual void SetTextureReplacement( HRenderTexture hTexture, HRenderTexture hReplacement ) = 0;

	virtual void SetOwningSceneObject( CSceneObject *pSceneObject ) = 0;
	// The scene object of the root collection
	virtual CSceneObject *GetOwningSceneObject() = 0;
	virtual void SetMaterialOverride( HMaterialWeak hMaterial, bool bIncludeChildren ) = 0;
	virtual bool GetRenderingEnabled() = 0;
	virtual void SetRenderingEnabled( bool bEnabled ) = 0;
	virtual bool InEndCap() = 0;

	// ParticleCollectionFlags_t
	virtual uint32 GetFlags() = 0;
	virtual void SetFlags( uint32 nFlags ) = 0;
	virtual void RemoveFlags( uint32 nFlags ) = 0;

	virtual void GetSecondarySceneObjects( CUtlVector< CSceneObject * > &sceneObjects ) = 0;
	virtual bool HasAttribute( int nAttribute ) = 0;
	virtual void SetMinimumTimeStepModifier( float flModifier ) = 0;
	virtual void OnSleepingStateChanged( bool bSleeping ) = 0;
	// bHasErrors and bHasWarnings are or-ed over the children; pszName receives the name of the system
	virtual void ValidateSystem( bool *pbHasErrors, bool *pbHasWarnings, CUtlString *pszName ) = 0;
	virtual int GetSystemParticleCount() = 0;
	virtual int GetSystemMaxParticleCount() = 0;
	virtual int GetTotalSystemCount() = 0;

	// Named by what it does: the time step of the previous simulation
	virtual float GetPreviousTimeStep() = 0;
	// Named by what it does: a renderer reports render flag 4
	virtual bool HasRendererFlag4() = 0;
	// Named by what it does: writes up to nMax control point objects to ppObjects, returns the count
	virtual int GetControlPointObjects( int nMax, void **ppObjects ) = 0;
	// Named by what it does: passes pData to every enabled operator of the definition
	virtual void NotifyOperators( void *pData ) = 0;
	// The control points the definition reads, a bit per point
	virtual CBitVec< 64 > GetReadControlPointMask() = 0;

	// Named by what they do: per-collection performance counters, kept only while enabled.
	// GetStatistics copies the 40-byte block to pStats and returns false when disabled
	virtual void SetStatisticsEnabled( bool bEnabled ) = 0;
	virtual bool IsStatisticsEnabled() = 0;
	virtual bool GetStatistics( void *pStats ) = 0;

	// Named by what it does: copies the time, particles, bounds and control points of pOther
	virtual void CopyStateFrom( IParticleCollection *pOther ) = 0;
	// Named by what it does: kills the particles for which the point test of pVolume, at the
	// position interpolated by flLerp and moved into the space of xform, returns bInside
	virtual void KillParticlesInVolume( const void *pVolume, const CTransform &xform, bool bInside, float flLerp ) = 0;
	// Named by what it does: links pChild in as the first child
	virtual void AddChildCollection( IParticleCollection *pChild ) = 0;

	// Named by what they do: the world time of the collection, taken from pSource with the world
	// token. MSVC orders the two overloads in reverse
	virtual void SetWorldTimeSource( void *pSource ) = 0;
	virtual void SetWorldTime() = 0;
	virtual void SetWorldTime( float flTime ) = 0;
	virtual float GetWorldTime() = 0;
	// Named by what it does: the number of simulation steps since the last restart
	virtual int GetSimulationStepCount() = 0;
	// The token the query gave at creation
	virtual CUtlStringToken GetWorldToken() = 0;

	// Named by what they do: append "Total particles created : %u" / the name, active particle
	// count, bounds and simulation time to buf. The arguments after buf are passed on to the
	// formatter and are not reconstructed
	virtual void AppendCreatedCount( CBufferString &buf ) = 0;
	virtual void AppendDebugDescription( CBufferString &buf, void *pFormatArg, uint64 nFormatArg ) = 0;
	// Named by what it does: every renderer is ready; pflTime receives the time a renderer reports
	virtual bool AreRenderersReady( float *pflTime ) = 0;
	// Named by what it does: sets a named value of the collection and its children
	virtual void SetNamedValue( const void *pName, const void *pValue ) = 0;
	// Named by what it does: passes pData to the model render helpers of the particles
	virtual void UpdateModelRenderHelpers( void *pData ) = 0;

private:
	template < class T > friend class CUtlReference;
	noschema CUtlReferenceList< IParticleCollection > m_References;
};

#include "schemacompiler/schemaoff.h"

#endif // IPARTICLECOLLECTION_H
