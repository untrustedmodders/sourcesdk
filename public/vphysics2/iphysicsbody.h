//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A rigid body of the physics world.
//
//=============================================================================//

#ifndef IPHYSICSBODY_H
#define IPHYSICSBODY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"
#include "tier0/utlsortvector.h"
#include "mathlib/vector.h"
#include "mathlib/fltx4.h"
#include "schemasystem/schematypes.h"
#include "vphysics2/rnqueries.h"

class IVPhysics2World;
class IPhysicsShape;
class IPhysicsJoint;
class IPhysAggregateInstance;
class IPhysicsShadowController;
class IPhysicsFrictionSnapshot;
class CPhysSurfaceProperties;
class CTransform;
class Quaternion;
struct matrix3x4_t;
struct AABB_t;
struct RnSphere_t;
struct RnCapsule_t;
struct RnHull_t;
struct RnMesh_t;
struct RnCompound_t;
struct RnCollisionAttr_t;

//-----------------------------------------------------------------------------
// How a body moves: never, along the transforms the caller sets, or by the
// solver.
//-----------------------------------------------------------------------------
enum PhysicsBodyType_t
{
	BODY_STATIC = 0,
	BODY_KEYFRAMED = 1,
	BODY_DYNAMIC = 2,
	BODY_TYPE_COUNT = 3,
};

//-----------------------------------------------------------------------------
// Material of a shape, built from a surface property: density (per cubic
// inch), friction, restitution, the soft contact and wheel values, the name
// hash of the surface property and the surface property itself.
//-----------------------------------------------------------------------------
struct RnMaterial_t
{
	float32 m_flDensity;
	float32 m_flFriction;
	float32 m_flRestitution;
	float32 m_flThickness;
	float32 m_flSoftContactFrequency;
	float32 m_flSoftContactDampingRatio;
	float32 m_flWheelDrag;
	float32 m_flWheelFrictionScale;
	// Left zero when the material is built from a surface property
	uint32 m_nReserved;
	uint32 m_nSurfacePropertyHash;
	const CPhysSurfaceProperties *m_pSurfaceProperties;
};

//-----------------------------------------------------------------------------
// Box with the inertia of a body: the principal axes as an orientation, the
// world mass center, the half extents of a uniform box of the body's mass with
// that inertia, and the principal moments of inertia.
//-----------------------------------------------------------------------------
struct RnInertiaBox_t
{
	Quaternion m_qOrientation;
	Vector m_vCenter;
	Vector m_vHalfExtents;
	Vector m_vPrincipalInertia;
};

//-----------------------------------------------------------------------------
// Fluid a body is in, filled by the buoyancy helper of an entity for
// IPhysicsBody::ApplyFluidForces. The wheel tables map the submerged fraction
// of a wheel to a friction scale and to a drag. When bit 0 of m_nPlaneFlags
// is set, the fluid surface is the plane m_vSurfaceNormal . x = m_flSurfaceDist.
//-----------------------------------------------------------------------------
struct RnFluidParams_t
{
	CUtlStringToken m_nFluidType;
	uint64 m_nHelperFlags;
	float32 m_flDeltaTime;
	float32 m_flFluidDensity;
	float32 m_flNeutrallyBuoyantGravity;
	float32 m_flNeutrallyBuoyantLinearDamping;
	float32 m_flNeutrallyBuoyantAngularDamping;
	bool m_bNeutrallyBuoyant;
	const float32 *m_pFractionOfWheelSubmergedForWheelFriction;
	const float32 *m_pWheelFrictionScales;
	int m_nWheelFrictionCount;
	const float32 *m_pFractionOfWheelSubmergedForWheelDrag;
	const float32 *m_pWheelDrag;
	int m_nWheelDragCount;
	// Tested for every shape of the body
	void *m_pShapeFilter;
	uint8 m_nPlaneFlags;
	Vector m_vSurfaceNormal;
	float32 m_flSurfaceDist;
	// Called with the body's result after the forces are applied
	void *m_pResultCallback;
};

//-----------------------------------------------------------------------------
// A rigid body: shapes, mass, transform, velocities, forces, sleeping, joints and
// contacts. Angular values are in degrees.
//-----------------------------------------------------------------------------
abstract_class IPhysicsBody
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	virtual IVPhysics2World *GetWorld() = 0;
	virtual const IVPhysics2World *GetWorld() const = 0;
	virtual void SetType( PhysicsBodyType_t nType ) = 0;
	virtual PhysicsBodyType_t GetType() const = 0;

	// Removes the body from the simulation or adds it back
	virtual void SetEnabled( bool bEnabled ) = 0;
	virtual bool IsEnabled() const = 0;
	virtual int GetShapeCount() const = 0;
	virtual IPhysicsShape *GetShape( int nIndex ) = 0;
	virtual const IPhysicsShape *GetShape( int nIndex ) const = 0;
	virtual int GetShapeIndex( const IPhysicsShape *pShape ) const = 0;
	virtual IPhysicsShape *AddSphereShape( const RnSphere_t &sphere, float flScale, bool bBuildMass ) = 0;
	virtual IPhysicsShape *AddCapsuleShape( const RnCapsule_t &capsule, float flScale, bool bBuildMass ) = 0;
	virtual IPhysicsShape *AddHullShape( const RnHull_t *pHull, float flScale, bool bBuildMass ) = 0;
	virtual IPhysicsShape *AddMeshShape( const RnMesh_t *pMesh, const Vector &vScale, bool bBuildMass, const CUtlVector< RnMaterial_t > *pMaterials ) = 0;

	// Compound overload
	virtual IPhysicsShape *AddMeshShape( const RnCompound_t *pCompound, float flScale, bool bBuildMass, const CUtlVector< RnMaterial_t > *pMaterials ) = 0;

	// Adds a copy of a shape of another body
	virtual IPhysicsShape *AddShapeCopy( const IPhysicsShape *pShape ) = 0;
	virtual void RemoveShape( IPhysicsShape *pShape ) = 0;
	virtual void PurgeShapes() = 0;

	// Sets or clears the touch event bit of every shape
	virtual void EnableTouchEvents( bool bEnable ) = 0;
	virtual void SetCollisionAttributes( const RnCollisionAttr_t &attr ) = 0;
	virtual bool SetMaterialIndex( CUtlStringToken token ) = 0;

	// Sum of the surface areas of the shapes
	virtual float GetSurfaceArea() const = 0;
	virtual Vector GetSupport( const Vector &vDirection ) const = 0;
	virtual Vector GetSupport( const CTransform &xf, const Vector &vDirection ) const = 0;

	// Named by what they do: overlap tests of the body's shapes with a sphere, a box and a capsule
	virtual bool OverlapSphere( const Vector &vCenter, float flRadius ) const = 0;
	virtual bool OverlapBox( const CTransform &xf, const AABB_t &bounds ) const = 0;
	virtual bool OverlapCapsule( const RnCapsule_t &capsule ) const = 0;
	virtual Vector GetClosestPoint( const Vector &vPoint ) const = 0;

	// Named by what it does: the point of the body closest to the segment and the index of that shape (-1 when none)
	virtual Vector GetClosestPointToSegment( const Vector &vStart, const Vector &vEnd, int *pShapeIndex ) const = 0;
	virtual AABB_t BuildBounds() const = 0;

	// Bounds of the shapes in world space
	virtual AABB_t BuildWorldBounds() const = 0;
	virtual void SetMass( float flMass, bool bForce ) = 0;

	// Overrides the local mass center
	virtual void SetLocalMassCenter( const Vector &vLocalMassCenter ) = 0;

	// Overrides mass, local mass center and inertia
	virtual void SetMassProperties( const RnMassProperties_t &massProperties, bool bForce ) = 0;

	// Named by what they do: the override bits set by SetMass, SetMassProperties and the inertia setters
	virtual bool HasMassOverride() const = 0;
	virtual bool HasMassCenterOverride() const = 0;
	virtual float GetMass() const = 0;
	virtual float GetMassInv() const = 0;

	// Stored as the inverse mass scale
	virtual void SetMassScaleInv( float flScaleInv ) = 0;
	virtual void ResetMassScaleInv() = 0;
	virtual Vector GetMassCenter() const = 0;
	virtual Vector GetLocalMassCenter() const = 0;
	virtual RnMassProperties_t GetMassProperties() const = 0;
	virtual bool HasInertiaOverride() const = 0;
	virtual matrix3x4_t GetLocalInertia() const = 0;
	virtual RnInertiaBox_t GetInertiaBox() const = 0;

	// Stored as the inverse inertia scale
	virtual void SetInertiaScaleInv( float flScaleInv ) = 0;
	virtual void ResetInertiaScaleInv() = 0;
	virtual void SetPosition( const Vector &vPosition ) = 0;
	virtual Vector GetPosition() const = 0;
	virtual void SetOrientation( const Quaternion &qOrientation ) = 0;
	virtual Quaternion GetOrientation() const = 0;
	virtual void SetTransform( const Vector &vPosition, const Quaternion &qOrientation ) = 0;
	virtual matrix3x4_t GetTransform() const = 0;

	// Sets the transform from a CTransform
	virtual void SetCTransform( const CTransform &xf ) = 0;
	virtual CTransform GetCTransform() const = 0;

	// The shadow controller's target when there is one, GetCTransform otherwise
	virtual CTransform GetShadowCTransform() const = 0;
	virtual Vector TransformVectorToLocal( const Vector &vVector ) const = 0;
	virtual Vector TransformVectorToParent( const Vector &vVector ) const = 0;
	virtual Vector TransformPointToLocal( const Vector &vPoint ) const = 0;
	virtual Vector TransformPointToParent( const Vector &vPoint ) const = 0;

	// Named by what they do: SIMD forms of TransformVectorToLocal / TransformVectorToParent
	virtual fltx4 TransformVectorToLocalSIMD( const fltx4 &vVector ) const = 0;
	virtual fltx4 TransformVectorToParentSIMD( const fltx4 &vVector ) const = 0;
	virtual void SetLinearVelocity( const Vector &vVelocity ) = 0;
	virtual void AddLinearVelocity( const Vector &vVelocity ) = 0;
	virtual Vector GetLinearVelocity() const = 0;
	virtual Vector GetVelocityAtPoint( const Vector &vPoint ) const = 0;
	virtual void SetAngularVelocity( const Vector &vAngularVelocity ) = 0;
	virtual void AddAngularVelocity( const Vector &vAngularVelocity ) = 0;
	virtual Vector GetAngularVelocity() const = 0;
	virtual void SetAngularVelocityLocal( const Vector &vAngularVelocity ) = 0;
	virtual void AddAngularVelocityLocal( const Vector &vAngularVelocity ) = 0;
	virtual Vector GetAngularVelocityLocal() const = 0;
	virtual void ApplyLinearImpulse( const Vector &vImpulse ) = 0;
	virtual void ApplyLinearImpulseAtWorldSpace( const Vector &vImpulse, const Vector &vPoint ) = 0;
	virtual void ApplyAngularImpulse( const Vector &vImpulse ) = 0;

	// Sets the velocities that move the body to the transform within the time step
	virtual void SetTargetTransform( const CTransform &xf, float flTimeStep ) = 0;

	// Velocity and angular velocity (degrees) that the force at the point would add
	virtual void CalculateVelocityOffset( const Vector &vForce, const Vector &vPoint, Vector *pVelocity, Vector *pAngularVelocity ) const = 0;

	// Named by what they do: linear and angular accelerations applied as a force and a torque
	virtual void ApplyLinearAcceleration( const Vector &vAcceleration, bool bWake ) = 0;
	virtual void ApplyForce( const Vector &vForce, bool bWake ) = 0;
	virtual void ApplyForceAt( const Vector &vForce, const Vector &vPoint, bool bWake ) = 0;
	virtual void ApplyAngularAcceleration( const Vector &vAcceleration, bool bWake ) = 0;
	virtual void ApplyTorque( const Vector &vTorque, bool bWake ) = 0;
	virtual void ClearForces() = 0;
	virtual void ClearTorques() = 0;
	virtual void EnableDrag( bool bEnable ) = 0;
	virtual bool IsDragEnabled() const = 0;
	virtual void SetLinearDrag( float flDrag ) = 0;
	virtual float GetLinearDrag() const = 0;
	virtual void SetAngularDrag( float flDrag ) = 0;
	virtual float GetAngularDrag() const = 0;
	virtual float GetAngularDragObjectSpace( const Vector &vDirection ) const = 0;
	virtual float GetLinearDragObjectSpace( const Vector &vDirection ) const = 0;
	virtual void SetLinearDamping( float flDamping ) = 0;
	virtual float GetLinearDamping() const = 0;
	virtual void SetAngularDamping( float flDamping ) = 0;
	virtual float GetAngularDamping() const = 0;

	// Named by what it does: a scale handed to the contact solver with the body (1 by default)
	virtual void SetSolverScale( float flScale ) = 0;
	virtual float GetSolverScale() const = 0;
	virtual void SetLinearFluidDragScale( float flScale ) = 0;
	virtual void SetAngularFluidDragScale( float flScale ) = 0;
	virtual void SetBuoyancyScale( float flScale ) = 0;
	virtual float GetBuoyancyScale() const = 0;

	// Buoyancy, fluid drag and neutral buoyancy for one step; returns the summed result the aggregate adds up
	virtual float ApplyFluidForces( const RnFluidParams_t *pParams ) = 0;

	// Named by what they do: the body has joints / links
	virtual bool HasJoints() const = 0;
	virtual bool HasLinks() const = 0;
	virtual IPhysicsJoint *GetFirstJoint() const = 0;
	virtual IPhysicsJoint *GetNextJoint( IPhysicsJoint *pJoint ) const = 0;
	virtual IPhysicsJoint *FindJoint( IPhysicsBody *pOther ) const = 0;
	virtual bool HasContacts() const = 0;
	virtual bool GetFirstContactPoint( Vector *pContactPoint, IPhysicsBody **ppOther ) const = 0;
	virtual bool GetFirstContactPoint( Vector *pContactPoint ) const = 0;

	// Entity handles of the bodies touching this one
	virtual void GetTouchingEntities( CUtlSortVector< uint32 > *pEntityHandles ) const = 0;

	// Named by what they do: snapshot of the contacts of the body
	virtual IPhysicsFrictionSnapshot *CreateFrictionSnapshot() = 0;
	virtual void DestroyFrictionSnapshot( IPhysicsFrictionSnapshot *pSnapshot ) = 0;

	// Named by what they do: shadow controller of the body
	virtual IPhysicsShadowController *EnsureShadowController() = 0;
	virtual void DestroyShadowController() = 0;
	virtual void SetHasShadowController( bool bHasShadowController ) = 0;
	virtual IPhysicsShadowController *GetShadowController() const = 0;

	// Does nothing
	virtual void Stub_120() = 0;
	virtual void SetShadowTarget( const Vector &vPosition, const Quaternion &qOrientation, float flTimeToArrive ) = 0;

	// Returns 0
	virtual float Stub_122() = 0;
	virtual bool HasShadowController() const = 0;

	// Named by what it does: a list owned by the body wrapper, freed with it
	virtual CUtlVector< void * > *GetUserDataList() = 0;
	virtual void EnableAutoSleeping( bool bEnable ) = 0;
	virtual bool IsAutoSleepingEnabled() const = 0;
	virtual void Sleep() = 0;
	virtual void Wake() = 0;
	virtual bool IsSleeping() const = 0;
	virtual void SetGravityScale( float flScale ) = 0;
	virtual float GetGravityScale() const = 0;

	// Per-body gravity vector
	virtual void SetGravity( const Vector &vGravity, bool bWake ) = 0;
	virtual Vector GetGravity() const = 0;
	virtual float GetTimeScale() const = 0;
	virtual void SetTimeScale( float flScale ) = 0;
	virtual void SetMassPriority( int8 nPriority ) = 0;
	virtual int8 GetMassPriority() const = 0;
	virtual void SetUserData( void *pUserData ) = 0;
	virtual void *GetUserData() const = 0;
	virtual uint32 GetGameFlags() const = 0;
	virtual void SetGameFlags( uint32 nFlags ) = 0;

	// Named by what they do: handle of the entity that owns the body
	virtual void SetEntityHandle( uint32 nHandle ) = 0;
	virtual uint32 GetEntityHandle() const = 0;
	virtual void SetGameIndex( uint16 nIndex ) = 0;
	virtual uint16 GetGameIndex() const = 0;
	virtual void SetAggregateInstance( IPhysAggregateInstance *pAggregate ) = 0;
	virtual IPhysAggregateInstance *GetAggregateInstance() const = 0;
	virtual const char *GetDebugName() const = 0;

	// Does nothing
	virtual void Stub_149() = 0;

	virtual ~IPhysicsBody() {}
};

#endif // IPHYSICSBODY_H
