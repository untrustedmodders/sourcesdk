//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The physics world: bodies, joints, aggregates, queries and the simulation step.
//
//=============================================================================//

#ifndef IVPHYSICS2WORLD_H
#define IVPHYSICS2WORLD_H
#ifdef _WIN32
#pragma once
#endif

#include <functional>
#include "tier0/platform.h"
#include "tier0/jobthread.h"
#include "tier0/utlvector.h"
#include "tier1/utldelegate.h"
#include "mathlib/vector.h"
#include "vphysics2/iphysicsbody.h"
#include "vphysics2/iphysaggregateinstance.h"
#include "vphysics2/physicsjointdesc.h"
#include "vphysics2/rnqueries.h"
#include "vphysics2/physicscontact.h"
#include "vphysics2/physicsworldtypes.h"
#include "vphysics2/physicsconstraints.h"

class IPhysicsWorldEventListener;
class ISceneWorld;
class CCommand;
class CFeModel;
class CFrustum;
class CCallQueue;
class ISceneViewDebugOverlays;
class IPhysicsShape;
class IPhysicsJoint;
class IPhysicsSoftbody;
class IPhysicsRope;
class IPhysicsParticleRope;
class IPhysicsVehicle;
class IPhysicsCharacterProxy;
class IPhysicsMotionController;
class IMotionEvent;
class IPhysicsRagdoll;
class IPhysicsRagdollControl;
class CPhysAggregateData;
class IPhysicsQueryCache;
class IPhysReflContext;
class CRayIntervalVector;
class CTransform;
struct RnToolQueryHit_t;
struct RnCollisionAttr_t;
struct RnQueryAttr_t;
struct Ray_t;
struct AABB_t;
class CBufferString;

//-----------------------------------------------------------------------------
// A physics world. Created by IVPhysics2::CreateWorld; the game keeps one per
// world group (CPhysicsGameSystem::m_mapLevelWorlds). No virtual destructor.
//
// Gravity (SetGravity) and air density (SetAirDensity) are read by every step:
// a body without its own gravity (IPhysicsBody::SetGravity) falls with the
// world gravity, and a body with drag enabled uses the world air density.
//-----------------------------------------------------------------------------
abstract_class IVPhysics2World
{
public:
	// Named by what it does
	virtual void Step( float flDt, bool bAsync ) = 0;
	virtual void StepEndReadOnlyGetResults( VPhysXWorldStepResults *pResults ) = 0;
	// Named by what it does
	virtual void StepSoftbodies( float flTimeStep, int nJobParam ) = 0;
	virtual void ExecuteDelayedDeletions() = 0;
	// Named by what it does
	virtual ThreadId_t GetSimulationThreadId() const = 0;
	virtual void CleanupDeleteList() = 0;
	virtual void Clear() = 0;
	// Named by what it does
	virtual void AdvanceTime( float flDt ) = 0;
	// Named by what it does: one step as a new frame (the frame start time is updated), without the motion controller pass of Step
	virtual void StepSimulation( float flDt ) = 0;
	virtual void OnBeginProcessing() = 0;
	virtual void OnEndProcessing() = 0;
	virtual void BeginAsyncPostTickJobs( void *pUnused, bool bOncePerFrameAsyncWorkPhase ) = 0;
	// Named by what it does
	virtual void EndAsyncPostTickJobs() = 0;
	// Named by what it does
	virtual void AddPostRopeJob( std::function< void() > &&job, bool bOncePerFrameOnly ) = 0;
	// Named by what it does
	virtual void FlushRopeResults() = 0;
	// Named by what it does
	virtual bool IsInAsyncPostTickJobs() const = 0;
	virtual void StepCollision() = 0;
	virtual void KeepObjectsInBounds() = 0;
	virtual void SetGravity( const Vector &vGravity ) = 0;
	virtual const Vector &GetGravity() const = 0;
	virtual void SetAirDensity( float flDensity ) = 0;
	virtual float GetAirDensity() const = 0;
	virtual void SetSimulation( PhysicsSimulation_t simulation ) = 0;
	virtual PhysicsSimulation_t GetSimulation() const = 0;
	virtual void SetPositionIterations( int nIterations ) = 0;
	virtual int GetPositionIterations() const = 0;
	virtual void SetVelocityIterations( int nIterations ) = 0;
	virtual int GetVelocityIterations() const = 0;
	// Named by what it does
	virtual void ResetSoftbodyIterations() = 0;
	virtual void SetSoftbodyIterations( int nIterations ) = 0;
	virtual int GetSoftbodyIterations() const = 0;
	virtual void ScaleLambdas( float flScale ) = 0;
	// Returns a flag of the broadphase object of the world (set by Stub_33)
	virtual bool Stub_32() const = 0;
	// Sets the flag Stub_32 returns and requeues the pending broadphase entries
	virtual void Stub_33( bool bValue ) = 0;
	// Named by what it does
	virtual bool IsMultithreadingEnabled() const = 0;
	// Named by what it does
	virtual void EnableMultithreading( bool bEnable ) = 0;
	// Named by what it does
	virtual int GetMaxThreadCount() const = 0;
	// Named by what it does
	virtual void SetMaxThreadCount( int nCount ) = 0;
	// Named by what it does
	virtual void SetJobPriority( JobPriority_t priority ) = 0;
	virtual float GetSimulationTimeElapsed() const = 0;
	// Named by what it does
	virtual float GetFrameStartSimulationTime() const = 0;
	virtual float GetSimulationTime() const = 0;
	virtual int GetSimulationFrame() const = 0;
	virtual void SetSoftbodySimulationFlags( uint32 nFlags ) = 0;
	virtual uint32 GetSoftbodySimulationFlags() const = 0;
	virtual void SetSoftbodySubsteps( uint32 nSubsteps ) = 0;
	virtual uint32 GetSoftbodySubsteps() const = 0;
	virtual void SetStabilization( PhysicsStabilization_t stabilization ) = 0;
	virtual PhysicsStabilization_t GetStabilization() const = 0;
	// Named by what it does: the function the world asks for the wind velocity at a position (cloth and ropes); without one a constant is used
	virtual void SetWindFunction( Vector ( *pfnGetWind )( const Vector &vPosition ) ) = 0;
	// Named by what it does
	virtual void EnableSleeping( bool bEnable ) = 0;
	// Named by what it does
	virtual bool IsSleepingEnabled() const = 0;
	virtual int GetSleepingBodies() const = 0;
	// Named by what it does
	virtual void BeginDeferredBodyOps() = 0;
	// Named by what it does
	virtual void EndDeferredBodyOps() = 0;
	// Named by what it does
	virtual bool IsDeferringBodyOps() const = 0;
	virtual int GetBodyCount() const = 0;
	virtual IPhysicsBody *GetBody( int nIndex ) = 0;
	virtual const IPhysicsBody *GetBody( int nIndex ) const = 0;
	virtual bool HasBody( const IPhysicsBody *pBody ) const = 0;
	virtual IPhysicsBody *AddBody() = 0;
	virtual IPhysicsBody *AddBody( const Vector &vPosition, const Quaternion &qOrientation, float flScale ) = 0;
	virtual void RemoveBody( IPhysicsBody *pBody ) = 0;
	// Named by what it does
	virtual int GetActiveBodyCount() const = 0;
	virtual void GetActiveBodies( CUtlVector< IPhysicsBody * > &bodies ) const = 0;
	virtual IPhysicsSoftbody *AddSoftbody( const CFeModel *pFeModel ) = 0;
	virtual void RemoveSoftbody( IPhysicsSoftbody *pSoftbody ) = 0;
	virtual int GetSoftbodyCount() const = 0;
	virtual IPhysicsSoftbody *GetSoftbody( int nIndex ) = 0;
	virtual const IPhysicsSoftbody *GetSoftbody( int nIndex ) const = 0;
	virtual float GetSoftbodyGroundTraceRaise() const = 0;
	virtual void SetSoftbodyGroundTraceRaise( float flRaise ) = 0;
	virtual void SetSoftbodyReloadCallback( void ( *pfnCallback )( IPhysicsSoftbody * ) ) = 0;
	virtual void ( *GetSoftbodyReloadCallback() )( IPhysicsSoftbody * ) = 0;
	virtual int GetJointCount() const = 0;
	virtual IPhysicsJoint *GetJoint( int nIndex ) = 0;
	virtual const IPhysicsJoint *GetJoint( int nIndex ) const = 0;
	virtual bool HasJoint( const IPhysicsJoint *pJoint ) const = 0;
	virtual IPhysicsJoint *AddSphericalJoint( const PhysicsSphericalJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddRevoluteJoint( const PhysicsRevoluteJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddPrismaticJoint( const PhysicsPrismaticJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddConicalJoint( const PhysicsConicalJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddWeldJoint( const PhysicsWeldJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddGenericJoint( const PhysicsGenericJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddSpringJoint( const PhysicsSpringJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddPulleyJoint( const PhysicsPulleyJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddNullJoint( const PhysicsJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddSplineJoint( const PhysicsSplineJointDesc_t &desc ) = 0;
	virtual IPhysicsJoint *AddWheelJoint( const PhysicsWheelJointDesc_t &desc ) = 0;
	// Named by what it does: creates the joints of an aggregate description between the given bodies and appends them with their description indices
	virtual void CreateJoints( const void *pAggregateData, const CUtlVector< IPhysicsBody * > &bodies, void *pArg3, void *pArg4, bool bArg5, CUtlVector< IPhysicsJoint * > &joints, CUtlVector< int > &jointIndices ) = 0;
	virtual bool RemoveJoint( IPhysicsJoint *pJoint ) = 0;
	virtual IPhysicsJoint *CreateBallsocketConstraint( IPhysicsBody *pReferenceObject, IPhysicsBody *pAttachedObject, const constraint_ballsocketparams_t &ballsocket ) = 0;
	virtual IPhysicsJoint *CreateRagdollConstraint( IPhysicsBody *pReferenceObject, IPhysicsBody *pAttachedObject, const CTransform &xform, const constraint_ragdollparams_t &ragdoll ) = 0;
	virtual IPhysicsJoint *CreatePulleyConstraint( IPhysicsBody *pReferenceObject, IPhysicsBody *pAttachedObject, const constraint_pulleyparams_t &pulley ) = 0;
	virtual IPhysicsJoint *CreateDistanceConstraint( IPhysicsBody *pReferenceObject, IPhysicsBody *pAttachedObject, const constraint_lengthparams_t &length ) = 0;
	virtual IPhysicsJoint *CreatePrismaticConstraint( IPhysicsBody *pReferenceObject, IPhysicsBody *pAttachedObject, const constraint_slidingparams_t &sliding, bool bUseBlockJoint ) = 0;
	virtual IPhysicsJoint *CreateFixedConstraint( IPhysicsBody *pReferenceObject, IPhysicsBody *pAttachedObject, const constraint_fixedparams_t &fixed, bool bUseBlockJoint ) = 0;
	// Named by what it does
	virtual void GetConnectedBodies( IPhysicsBody *pBody, CUtlVector< IPhysicsBody * > &bodies ) = 0;
	// Named by what it does
	virtual void RemoveBodyAttachments( IPhysicsBody *pBody ) = 0;
	virtual IPhysicsRope *CreateRope() = 0;
	virtual bool DestroyRope( IPhysicsRope *&pRope ) = 0;
	// Named by what it does: a particle rope through the given points; the floats default to 0.1, 2 and 8 when zero
	virtual IPhysicsParticleRope *CreateParticleRope( void *pArg1, const CTransform &transform, const CUtlVector< Vector > &points, float flArg4, float flArg5, float flArg6 ) = 0;
	virtual bool DestroyParticleRope( IPhysicsParticleRope *&pRope ) = 0;
	// Named by what it does
	virtual int GetParticleRopeCount() const = 0;
	// Named by what it does
	virtual IPhysicsParticleRope *GetParticleRope( int nIndex ) = 0;
	// Named by what it does
	virtual const IPhysicsParticleRope *GetParticleRope( int nIndex ) const = 0;
	// Named by what it does: creates a vehicle from a description
	virtual IPhysicsVehicle *CreateVehicle( const void *pDesc ) = 0;
	// Named by what it does
	virtual bool DestroyVehicle( IPhysicsVehicle *&pVehicle ) = 0;
	// Named by what it does
	virtual int GetVehicleCount() const = 0;
	// Named by what it does
	virtual IPhysicsVehicle *GetVehicle( int nIndex ) = 0;
	// Named by what it does
	virtual const IPhysicsVehicle *GetVehicle( int nIndex ) const = 0;
	// Named by what it does: creates a character proxy
	virtual IPhysicsCharacterProxy *CreateCharacterProxy() = 0;
	// Named by what it does
	virtual bool DestroyCharacterProxy( IPhysicsCharacterProxy *&pProxy ) = 0;
	// Named by what it does
	virtual int GetCharacterProxyCount() const = 0;
	// Named by what it does
	virtual IPhysicsCharacterProxy *GetCharacterProxy( int nIndex ) = 0;
	// Named by what it does
	virtual const IPhysicsCharacterProxy *GetCharacterProxy( int nIndex ) const = 0;
	virtual int GetContactCount() const = 0;
	virtual void GetContact( int nIndex, PhysicsContact_t &contact ) const = 0;
	// Named by what it does
	virtual int GetReportContactCount() const = 0;
	// Named by what it does
	virtual void GetReportContact( int nIndex, PhysicsContact_t &contact ) const = 0;
	virtual void RemoveContacts( IPhysicsBody *pBody1, IPhysicsBody *pBody2 ) = 0;
	virtual bool HasContact( IPhysicsBody *pBody1, IPhysicsBody *pBody2 ) const = 0;
	// Processes a vector of 256-byte collision records against the entity id set of the world (false flushes first)
	virtual void Stub_122( void *pRecords, bool bAppend ) = 0;
	// Releases the two record lists Stub_122 fills
	virtual void Stub_123() = 0;
	// Named by what it does: moves the scrape and friction records of the last step into a vector of 32-byte records (entity handle at +16, speed at +20)
	virtual void GetFrictionEvents( void *pEvents ) = 0;
	virtual IPhysicsMotionController *CreateMotionController( IMotionEvent *pHandler ) = 0;
	virtual void DestroyMotionController( IPhysicsMotionController *pController ) = 0;
	// Named by what it does
	virtual int GetMotionControllerCount() const = 0;
	virtual int GetAggregateCount() const = 0;
	virtual void GetActiveAggregateInstances( CUtlVector< IPhysAggregateInstance * > &instances ) const = 0;
	virtual IPhysAggregateInstance *GetAggregate( int nIndex ) = 0;
	virtual IPhysAggregateInstance *CreateAggregateInstance( const CPhysAggregateData *pData, const CTransform &xform, uint32 nEntityHandle, VPhysicsMotionType_t motionType ) = 0;
	virtual void DestroyAggregateInstance( IPhysAggregateInstance *pInstance ) = 0;
	// Named by what it does: creates a ragdoll of a model from its ragdoll description and the current and previous bone transforms
	virtual IPhysicsRagdoll *CreateRagdoll( const void *pModel, const void *pRagdollDesc, int nArg3, const void *pBoneTransforms, const void *pPrevBoneTransforms, uint32 nEntityHandle, uint16 nArg7, float flArg8 ) = 0;
	// Named by what it does
	virtual void DestroyRagdoll( IPhysicsRagdoll *pRagdoll ) = 0;
	// Named by what they do: an absolute ragdoll control from a shared bone name map or from a bone name list
	virtual IPhysicsRagdollControl *CreateAbsoluteRagdollControl( IPhysicsRagdoll *pRagdoll, void *const &pBoneMap ) = 0;
	virtual IPhysicsRagdollControl *CreateAbsoluteRagdollControl( IPhysicsRagdoll *pRagdoll, const void *pBoneNames ) = 0;
	// Named by what it does
	virtual void DestroyAbsoluteRagdollControl( IPhysicsRagdollControl *pControl ) = 0;
	// Named by what it does
	virtual void SetEventListener( IPhysicsWorldEventListener *pListener ) = 0;
	// Named by what it does
	virtual void AddPreStepCallback( const CUtlDelegate< void ( float ) > &callback ) = 0;
	// Named by what it does
	virtual void RemovePreStepCallback( const CUtlDelegate< void ( float ) > &callback ) = 0;
	// Named by what it does
	virtual void AddPostStepCallback( const CUtlDelegate< void () > &callback ) = 0;
	// Named by what it does
	virtual void RemovePostStepCallback( const CUtlDelegate< void () > &callback ) = 0;
	// Named by what it does
	virtual void SetContactCallback( const CUtlDelegate< void ( const PhysicsContact_t *, void * ) > &callback, void *pContext ) = 0;
	virtual bool DisableCollisionsOnEntityPair( uint32 nEntity1, uint32 nEntity2 ) = 0;
	virtual void EnableCollisionsOnEntityPair( uint32 nEntity1, uint32 nEntity2 ) = 0;
	virtual bool IsEntityPairDisabled( uint32 nEntity1, uint32 nEntity2 ) const = 0;
	virtual void RemoveAllPairsForEntityId( uint32 nEntity ) = 0;
	virtual bool DoesEntityHaveCollisionPairs( uint32 nEntity ) const = 0;
	// Named by what it does: copies the entity id pairs whose collisions are disabled into a vector of 8-byte pairs
	virtual void GetDisabledEntityPairs( void *pPairs ) = 0;
	// Named by what it does
	virtual bool ShouldQueryHitShape( IPhysicsShape *pShape, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does
	virtual uint64 GetUsedCollisionMask( int nMaskType ) const = 0;
	// Returns an empty 2-byte value
	virtual void Stub_152() = 0;
	virtual void ResetProfileStats() = 0;
	virtual AABB_t GetBroadphaseBounds() const = 0;
	// Named by what it does
	virtual AABB_t GetMaxWorldBounds() const = 0;
	// Fills a zeroed 24-byte value (the result is returned through the pointer)
	virtual void Stub_156( void *pResult ) = 0;
	virtual void Stub_156( void *pResult ) const = 0;
	virtual void CastRaySingleBody( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd, IPhysicsBody *pBody ) const = 0;
	virtual void CastRaySingle( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd, const RnQueryAttr_t &attr ) const = 0;
	virtual void CastRayMultiple( CUtlVectorFixedGrowable< PhysicsTrace_t, 128 > &traces, const Vector &vStart, const Vector &vEnd, const RnQueryAttr_t &attr ) const = 0;
	virtual void CastRaySingleUnfiltered( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd ) const = 0;
	// Named by what it does
	virtual void CastRayMultipleUnfiltered( CUtlVectorFixedGrowable< PhysicsTrace_t, 128 > &traces, const Vector &vStart, const Vector &vEnd ) const = 0;
	virtual void ToolCastRayMultipleUnfiltered( CUtlVectorFixedGrowable< RnToolQueryHit_t, 8 > &hits, const Vector &vStart, const Vector &vEnd, float flMaxDistance ) const = 0;
	virtual void CastRayIntervals( CRayIntervalVector &intervals, const Vector &vStart, const Vector &vDelta, const RnQueryAttr_t &attr, bool bMergeIntervals, float flMaxDistance ) const = 0;
	virtual void CastSphereSingleBody( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd, float flRadius, IPhysicsBody *pBody ) const = 0;
	virtual void CastSphereSingle( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd, float flRadius, const RnQueryAttr_t &attr ) const = 0;
	virtual void CastSphereMultiple( CUtlVectorFixedGrowable< PhysicsTrace_t, 128 > &traces, const Vector &vStart, const Vector &vEnd, float flRadius, const RnQueryAttr_t &attr ) const = 0;
	virtual void CastBoxSingleBody( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd, const Vector &vExtents, IPhysicsBody *pBody ) const = 0;
	virtual void CastBoxSingle( PhysicsTrace_t &trace, const Vector &vStart, const Vector &vEnd, const Vector &vExtents, const RnQueryAttr_t &attr ) const = 0;
	virtual void CastBoxMultiple( CUtlVectorFixedGrowable< PhysicsTrace_t, 128 > &traces, const Vector &vStart, const Vector &vEnd, const Vector &vExtents, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does
	virtual bool CastShapeSingle( PhysicsTrace_t &trace, const Ray_t &ray, const Vector &vStart, const Vector &vEnd, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does
	virtual bool CastShapeMultiple( CUtlVectorFixedGrowable< PhysicsTrace_t, 128 > &traces, const Ray_t &ray, const Vector &vStart, const Vector &vEnd, const RnQueryAttr_t &attr ) const = 0;
	virtual CLinearSweepResult LinearCast( const CTransform &xform, const RnCapsule_t &capsule, const Vector &vDelta, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	// Named by what it does
	virtual CSweepResult SweepBody( const CTransform &startXform, const CTransform &endXform, IPhysicsBody *pBody, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	virtual void SweepBodyMultiple( CUtlVectorFixedGrowable< CSweepResult, 128 > &results, const CTransform &startXform, const CTransform &endXform, IPhysicsBody *pBody, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	virtual CSweepResult SweepShape( const CTransform &startXform, const CTransform &endXform, IPhysicsShape *pShape, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	virtual void SweepShapeMultiple( CUtlVectorFixedGrowable< CSweepResult, 128 > &results, const CTransform &startXform, const CTransform &endXform, IPhysicsShape *pShape, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	virtual CSweepResult SweepShape( const CTransform &startXform, const CTransform &endXform, const Ray_t &shape, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	virtual void SweepShapeMultiple( CUtlVectorFixedGrowable< CSweepResult, 128 > &results, const CTransform &startXform, const CTransform &endXform, const Ray_t &shape, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap ) const = 0;
	// Named by what it does
	virtual bool Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vCenter, float flRadius, const RnQueryAttr_t &attr, OverlapTest_t overlapTest ) const = 0;
	// Named by what it does
	virtual bool Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const AABB_t &bounds, const RnQueryAttr_t &attr, OverlapTest_t overlapTest ) const = 0;
	// Named by what it does
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vStart, const Vector &vEnd, const Vector &vExtents, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vStart, const Vector &vEnd, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Vector &vStart, const Vector &vEnd, float flRadius, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does
	virtual bool Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Ray_t &shape, const Vector &vOrigin, const RnQueryAttr_t &attr, OverlapTest_t overlapTest ) const = 0;
	// Named by what it does
	virtual void Query( CUtlVectorFixedGrowable< IPhysicsShape *, 128 > &shapes, const Ray_t &ray, const Vector &vStart, const Vector &vEnd, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does: broadphase query with a result object of its own (eighth overload of the group)
	virtual bool Query( void *pResults, const RnQueryAttr_t &attr ) const = 0;
	// Named by what it does: calls the callback for every shape whose broadphase leaf overlaps the box, on the broadphase layers selected by the mask
	virtual void EnumerateShapesInBounds( const AABB_t &bounds, uint8 nLayerMask, const std::function< void( IPhysicsShape * ) > &callback ) = 0;
	// Named by what it does: creates a query cache (released by DestroyQueryCache)
	virtual IPhysicsQueryCache *CreateQueryCache( void *pArg1, void *pArg2 ) = 0;
	// Named by what it does
	virtual void DestroyQueryCache( IPhysicsQueryCache *pCache ) = 0;
	// Named by what they do: the distance to the closest point of the shapes that pass the filter within the distance; the result is a closest point record or the point
	virtual float ClosestPoint( const Vector &vPoint, float flMaxDistance, const std::function< bool( IPhysicsShape * ) > &filter, void *pResult ) const = 0;
	virtual float ClosestPoint( const Vector &vPoint, float flMaxDistance, const std::function< bool( IPhysicsShape * ) > &filter, Vector *pClosest ) const = 0;
	virtual void CollideShape( CUtlVectorFixedGrowable< CRnPlaneResult, 32 > &planes, const CTransform &xform, const Ray_t &shape, const RnQueryAttr_t &attr, bool bIgnoreInitialOverlap, float flMargin ) const = 0;
	// Stores a pointer in the world (Stub_195 returns it)
	virtual void Stub_194( void *pValue ) = 0;
	// Returns the pointer Stub_194 stores
	virtual void *Stub_195() const = 0;
	// Adds an id to the entity id set of the world when absent and returns its index
	virtual int Stub_196( uint32 nId ) = 0;
	virtual uint32 GetCreateFlags() const = 0;
	virtual void SetUserData( void *pData ) = 0;
	virtual void *GetUserData() const = 0;
	// Named by what it does: writes the world to a save context (KeyValues3)
	virtual bool SaveState( void *pContext ) = 0;
	// Named by what it does: records that an old world pointer of a save maps to a world of this game
	virtual void AddRestorePointerRemap( void *pRemap ) = 0;
	// Named by what it does: reads the world from a save context (KeyValues3)
	virtual bool RestoreState( void *pContext ) = 0;
	// Named by what it does: clears the remap entries AddRestorePointerRemap added
	virtual void ClearRestorePointerRemap() = 0;
	// Returns nullptr
	virtual void *Stub_204() = 0;
	// Named by what it does
	virtual void SetDebugName( const char *pszName ) = 0;
	// Does nothing
	virtual void Stub_206() = 0;
	// Returns the address of an internal member of the world
	virtual void *Stub_207() = 0;
	// Returns nullptr
	virtual void *Stub_208() = 0;
	// Returns nullptr
	virtual void *Stub_209() = 0;
	// Named by what it does
	virtual void SetExcludedFromPhysicsDebugger( bool bExclude ) = 0;
	// Named by what it does: fills a 20-byte record with the counts of bodies, softbodies and two more object lists (the result is returned through the pointer)
	virtual void GetObjectCounts( void *pCounts ) const = 0;
	// Fills a zeroed 40-byte value
	virtual void Stub_212( void *pResult ) = 0;
	// Fills a zeroed 40-byte value
	virtual void Stub_213( void *pResult ) = 0;
	// Fills a zeroed 40-byte value
	virtual void Stub_214( void *pResult ) = 0;
	// Named by what it does
	virtual IPhysReflContext *GetReflContext() = 0;
	// Sends the world to the physics debugger stream when it accepts the world, otherwise clears the serialized object lists
	virtual void Stub_216( bool bMarkDirty ) = 0;
	// Clears the serialized object lists of the world
	virtual void Stub_217() = 0;
	// Does nothing
	virtual void Stub_218() = 0;
	// Does nothing
	virtual void Stub_219( void *pArg1, void *pArg2, void *pArg3, void *pArg4, void *pArg5 ) = 0;
	// Updates the debug scene objects of the shapes of every body
	virtual void Stub_220( bool bValue ) = 0;
	// Releases the debug scene objects of the bodies and two more lists
	virtual void Stub_221() = 0;
	virtual void Draw( ISceneViewDebugOverlays *pOverlays, const CFrustum *pFrustum ) = 0;
	virtual void UpdateSceneObjects( CCallQueue &callQueue ) = 0;
	// Returns the address of an internal member of the world
	virtual void *Stub_224() = 0;
	// Named by what it does
	virtual uint64 GetDebugLayers() const = 0;
	// Named by what it does
	virtual void SetDebugLayers( uint64 nLayers ) = 0;
	virtual void SetDebugScene( ISceneWorld *pScene ) = 0;
	virtual ISceneWorld *GetDebugScene() const = 0;
	virtual void SetVisualDebugCameraHint( int nIndex, const CFrustum &frustum ) = 0;
	virtual const CFrustum &GetVisualDebugCameraHint( int nIndex ) = 0;
	// Does nothing in release builds
	virtual void Stub_231( void *pUnused, IPhysicsBody *pBody ) = 0;
	// Copies 32 bytes of the world to the output (may be null) and returns a body
	virtual IPhysicsBody *Stub_232( void *pUnused, void *pOut ) const = 0;
	// Tells the event listener the world needs debug rendering, then draws the world with the given options
	virtual void Stub_233( const void *pOptions ) = 0;
	virtual void StopDebugRendering() = 0;
	// Named by what it does
	virtual bool ShouldDebugDraw( const RnCollisionAttr_t &attr ) const = 0;
	// Named by what it does
	virtual bool ShouldDebugDraw( IPhysicsShape *pShape ) const = 0;
	// Named by what it does
	virtual bool ShouldDebugDraw( IPhysicsBody *pBody, bool b ) const = 0;
	// Named by what it does
	virtual bool ShouldDebugDraw( IPhysicsSoftbody *pSoftbody ) const = 0;
	// Named by what it does
	virtual bool ShouldDebugDraw( IPhysicsJoint *pJoint ) const = 0;
	// Passes a sorted range of { shape id, value } pairs to the debug scene objects of the shapes
	virtual void Stub_240( const void *pBegin, const void *pEnd ) = 0;
	// Sends the debug name of the world to the physics debugger stream
	virtual void Stub_241() = 0;
	// Named by what it does: the name SetDebugName stores; release builds return nullptr
	virtual const char *GetDebugName() const = 0;
	virtual const char *GetDeviceName() const = 0;
	virtual void DumpState( const CCommand &args ) = 0;
	// Named by what it does: writes the world as a benchmark file (.rnsave) under the benchmark path
	virtual void SaveBenchmark( const char *pszName ) = 0;
	// Named by what it does: the folder of the benchmark files
	virtual void GetBenchmarkPath( CBufferString &path ) = 0;
	// Returns an int of the world (the end of the serialized object lists)
	virtual int Stub_247() const = 0;
	// Returns a pointer of the world (next to the int Stub_247 returns)
	virtual void *Stub_248() const = 0;
	// Named by what it does: an HTML report of whether and why the two shapes collide
	virtual void DescribeCollision( CBufferString &text, IPhysicsShape *pShape1, IPhysicsShape *pShape2 ) = 0;
	// Named by what it does: an HTML report of whether and why a query with the attributes hits the shape
	virtual void DescribeQuery( CBufferString &text, IPhysicsShape *pShape, const RnQueryAttr_t &attr ) = 0;
};

#endif // IVPHYSICS2WORLD_H
