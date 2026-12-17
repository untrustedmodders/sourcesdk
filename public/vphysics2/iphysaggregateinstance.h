//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: An instance of a physics aggregate: the bodies and joints created
// from one CPhysAggregateData in a physics world.
//
//=============================================================================//

#ifndef IPHYSAGGREGATEINSTANCE_H
#define IPHYSAGGREGATEINSTANCE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstringtoken.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include "schemasystem/schematypes.h"
#include "vphysics2/iphysicsbodylist.h"
#include "vphysics2/physicsworldtypes.h"

class IVPhysics2World;
class IPhysicsBody;
class IPhysicsShape;
class IPhysicsJoint;
class CPhysAggregateData;
class CRnShape;
class CTransform;
class CUtlString;
struct AABB_t;
struct RnCollisionAttr_t;
struct RnQueryAttr_t;
struct PhysShapeMarkup_t;
struct PhysicsTrace_t;
struct RnFluidParams_t;

//-----------------------------------------------------------------------------
// The shape markups of the aggregate data (hit groups of the shapes, sorted by
// body and shape index), returned by value: a pointer on Windows, two
// registers on Linux.
//-----------------------------------------------------------------------------
struct PhysShapeMarkupList_t
{
	const PhysShapeMarkup_t *m_pMarkups;
	int m_nCount;
};

//-----------------------------------------------------------------------------
// An aggregate instance. The server keeps the one of a model or brush entity
// in CModelState::m_pVPhysicsAggregate of its skeleton instance; the world
// creates it (IVPhysics2World::CreateAggregateInstance) and reports the
// aggregates that woke up or fell asleep in VPhysXWorldStepResults.
//-----------------------------------------------------------------------------
abstract_class IPhysAggregateInstance : public IPhysicsBodyList
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;

	virtual IVPhysics2World *GetWorld() = 0;

	// Changes the type of every body: dynamic, fixed (static) or keyframed.
	virtual void SetMotionType( VPhysicsMotionType_t nMotionType ) = 0;
	virtual VPhysicsMotionType_t GetMotionType() = 0;
	virtual uint32 GetTransformStates() = 0;

	virtual const CPhysAggregateData *GetData() const = 0;

	// Destroys the bodies and joints.
	virtual void Clear() = 0;
	// True without bodies and joints.
	virtual bool IsEmpty() const = 0;

	// The position of the first body.
	virtual Vector GetOrigin() = 0;

	// Named by what they do: SetRootTransformOnKinematics and
	// SetRootTransformOnDynamics do nothing after DisableSetRootTransform.
	virtual bool CanSetRootTransform() const = 0;
	virtual void DisableSetRootTransform() = 0;

	// Moves the keyframed bodies; without bTeleport through their shadow
	// controllers over flDt.
	virtual void SetRootTransformOnKinematics( const CTransform &xform, float flDt, bool bTeleport ) = 0;
	// Moves the dynamic bodies.
	virtual void SetRootTransformOnDynamics( const CTransform &xform ) = 0;
	// Sweeps the bodies along vDelta, moves them to the hit and puts them to
	// sleep; returns the swept fraction.
	virtual float SweepAndSettle( const Vector &vDelta ) = 0;

	virtual float GetScale() = 0;
	virtual void Rescale( float flScale ) = 0;

	virtual void GetBbox( AABB_t *pBox ) const = 0;
	virtual void GetBboxFromProxies( AABB_t *pBox ) const = 0;
	virtual void GetBboxAfterRootTransform( const CTransform &xform, AABB_t *pBox ) const = 0;

	// The body at the index, null when the index is out of range.
	virtual IPhysicsBody *GetBodyHandle( int nIndex ) = 0;
	virtual IPhysicsBody *GetBodyHandle( int nIndex ) const = 0;
	// -1 when the body is not part of the aggregate.
	virtual int GetBodyIndex( IPhysicsBody *pBody ) = 0;
	virtual const char *GetBodyName( int nIndex ) const = 0;
	virtual uint32 GetBodyNameHash( int nIndex ) const = 0;
	// Hash 0 returns the first body.
	virtual IPhysicsBody *GetBodyByNameHash( uint32 nHash ) = 0;

	// Named by what it does: copies the first collision attributes of the data
	// whose collision group is above 3 (else the first ones) to pAttr when
	// given, and returns their InteractsAs mask.
	virtual uint64 GetCollisionAttributes( RnCollisionAttr_t *pAttr ) = 0;
	// Sets the attributes of every shape.
	virtual void SetCollisionAttributes( const RnCollisionAttr_t &attr ) = 0;
	virtual void SetSurfaceProperties( CUtlStringToken surfacePropertyHash ) = 0;

	// Named by what they do: the markup (hit group) of a shape of the
	// aggregate, null when it has none, and every markup of the data.
	virtual const PhysShapeMarkup_t *GetShapeMarkup( const IPhysicsShape *pShape ) = 0;
	virtual PhysShapeMarkupList_t GetShapeMarkups() const = 0;

	// The entity handles of everything touching the bodies.
	virtual void GetTouchingEntities( CUtlVector< uint32 > &entities ) const = 0;

	virtual int GetJointCount() const = 0;
	virtual IPhysicsJoint *GetJointHandle( int nIndex ) = 0;
	virtual IPhysicsJoint *GetJointHandle( int nIndex ) const = 0;

	// Named by what it does: the transform the instance was created with.
	virtual const CTransform &GetCreationTransform() const = 0;

	// Named by what it does: true when every body is held by one of its joints or
	// links in the way nConstraintFlags selects (the flags pick which locked
	// linear / angular axes count); true when there are no bodies.
	virtual bool AreAllBodiesConstrained( uint32 nConstraintFlags ) = 0;

	virtual Vector GetMassCenter() const = 0;
	virtual float GetTotalMass() const = 0;
	// Scales the masses of the bodies to the total.
	virtual void SetTotalMass( float flTotalMass ) = 0;
	// Named by what it does: gives every dynamic body the total mass divided
	// by the number of bodies.
	virtual void DistributeMassEvenly() = 0;
	virtual void SetMassPriority( int8 nPriority ) = 0;

	virtual void SetAutoSleeping( bool bEnable ) = 0;
	virtual void WakeUp() = 0;
	virtual void PutToSleep() = 0;
	// True when every body sleeps.
	virtual bool IsAsleep() const = 0;

	virtual void EnableDrag( bool bEnable ) = 0;
	virtual void SetLinearDrag( float flDrag ) = 0;
	virtual void SetAngularDrag( float flDrag ) = 0;
	virtual void SetLinearDamping( float flDamping ) = 0;
	virtual void SetAngularDamping( float flDamping ) = 0;

	// IPhysicsBody::ApplyFluidForces on every body; returns the sum of the results.
	virtual float ApplyFluidForces( const RnFluidParams_t *pParams ) = 0;

	virtual void SetBuoyancyScale( float flScale ) = 0;
	virtual void SetLinearFluidDragScale( float flScale ) = 0;
	virtual void SetAngularFluidDragScale( float flScale ) = 0;

	// Sweeps pShape from xformStart to xformEnd against the shapes of the
	// bodies that pass attr; keeps the closest hit in pTrace.
	virtual bool SweepShape( PhysicsTrace_t *pTrace, const CRnShape *pShape, const CTransform &xformStart, const CTransform &xformEnd, const RnQueryAttr_t &attr ) = 0;
	// Sweeps the bodies along vDelta; returns the fraction of the first hit.
	virtual float Sweep( const Vector &vDelta ) = 0;
	virtual bool CheckShapeOverlap( const CTransform &xform, const CRnShape *pShape, const RnQueryAttr_t &attr ) = 0;
	virtual bool CheckOverlap( const IPhysAggregateInstance *pOther ) = 0;
	virtual float DistanceToPoint( const Vector &vPoint ) const = 0;
	virtual float DistanceToAggregate( const IPhysAggregateInstance *pOther ) const = 0;

	// True when the data has bones.
	virtual bool IsAttachedToBone() const = 0;

	// Named by what it does: the centroid of the body positions and the
	// orientation of their principal axes.
	virtual CTransform GetBodyCentroidTransform() const = 0;

	// The handle of the owning entity, also given to every body.
	virtual void SetEntityHandle( uint32 nHandle ) = 0;
	virtual uint32 GetEntityHandle() const = 0;

	// Names the bodies "<name>_<index>".
	virtual void SetDebugName( const char *pszName ) = 0;
	virtual void AppendDebugInfo( CUtlString &str ) const = 0;

public:
	// The owning skeleton instance (a CSkeletonInstance on the server).
	void *m_pSkeleton;
	bool m_bIsAxisAligned;
};

#endif // IPHYSAGGREGATEINSTANCE_H
