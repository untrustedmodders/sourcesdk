//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A joint between two bodies of the physics world.
//
//=============================================================================//

#ifndef IPHYSICSJOINT_H
#define IPHYSICSJOINT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier1/utldelegate.h"
#include "mathlib/vector.h"
#include "mathlib/transform.h"
#include "schemasystem/schematypes.h"
#include "vphysics2/physicsjointdesc.h"

class IVPhysics2World;
class IPhysicsBody;
class CRnJoint;

//-----------------------------------------------------------------------------
// A joint between two bodies, created and removed by IVPhysics2World. A null
// body is the world. Angles are in degrees.
//-----------------------------------------------------------------------------
abstract_class IPhysicsJoint
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	virtual IVPhysics2World *GetWorld() = 0;
	virtual const IVPhysics2World *GetWorld() const = 0;

	// Enables or disables the joint in the solver. Enabling removes the contacts
	// between the two bodies unless collision between them is enabled
	virtual void SetEnabled( bool bEnabled ) = 0;
	virtual bool IsEnabled() const = 0;
	virtual PhysicsJointType_t GetType() const = 0;

	// Description of the joint, filled when the joint is of that kind and left at the
	// defaults otherwise
	virtual PhysicsSphericalJointDesc_t GetSphericalJointDesc() const = 0;
	virtual PhysicsRevoluteJointDesc_t GetRevoluteJointDesc() const = 0;
	virtual PhysicsPrismaticJointDesc_t GetPrismaticJointDesc() const = 0;
	virtual PhysicsConicalJointDesc_t GetConicalJointDesc() const = 0;
	virtual PhysicsWeldJointDesc_t GetWeldJointDesc() const = 0;
	virtual PhysicsGenericJointDesc_t GetGenericJointDesc() const = 0;
	virtual PhysicsSpringJointDesc_t GetSpringJointDesc() const = 0;
	virtual PhysicsPulleyJointDesc_t GetPulleyJointDesc() const = 0;

	// Base description of a null joint
	virtual PhysicsJointDesc_t GetNullJointDesc() const = 0;
	virtual PhysicsSplineJointDesc_t GetSplineJointDesc() const = 0;
	virtual PhysicsWheelJointDesc_t GetWheelJointDesc() const = 0;

	// Body 0 or 1; a static body (the world) is held as null
	virtual IPhysicsBody *GetBody( int nIndex ) const = 0;

	// Named by what it does: SetBody1 or SetBody2 by index
	virtual void SetBody( int nIndex, IPhysicsBody *pBody ) = 0;
	virtual IPhysicsBody *GetBody1() const = 0;
	virtual IPhysicsBody *GetBody2() const = 0;

	// Named by what it does: the other body of the joint, null when the body is not in it
	virtual IPhysicsBody *GetOtherBody( const IPhysicsBody *pBody ) const = 0;

	// Named by what they do: move the joint to another body. A static body is held as null
	virtual void SetBody1( IPhysicsBody *pBody ) = 0;
	virtual void SetBody2( IPhysicsBody *pBody ) = 0;

	// Named by what it does: wakes the dynamic bodies of an enabled joint
	virtual void WakeBodies() = 0;

	// Anchors are the local origins of the joint frame on each body, scaled by the body
	// scale; GetAnchor* return world space
	virtual Vector GetAnchor1() const = 0;
	virtual Vector GetLocalAnchor1() const = 0;
	virtual void SetLocalAnchor1( const Vector &vAnchor ) = 0;
	virtual Vector GetAnchor2() const = 0;
	virtual Vector GetLocalAnchor2() const = 0;
	virtual void SetLocalAnchor2( const Vector &vAnchor ) = 0;

	// Named by what they do: orientation of the joint frame on each body, world space and
	// local
	virtual Quaternion GetBasis1() const = 0;
	virtual Quaternion GetLocalBasis1() const = 0;
	virtual void SetLocalBasis1( const Quaternion &qBasis ) = 0;
	virtual Quaternion GetBasis2() const = 0;
	virtual Quaternion GetLocalBasis2() const = 0;
	virtual void SetLocalBasis2( const Quaternion &qBasis ) = 0;

	// Named by what they do: the anchor and basis accessors above by body index (0 or 1)
	virtual Vector GetAnchor( int nIndex ) const = 0;
	virtual Vector GetLocalAnchor( int nIndex ) const = 0;
	virtual void SetLocalAnchor( int nIndex, const Vector &vAnchor ) = 0;
	virtual Quaternion GetBasis( int nIndex ) const = 0;
	virtual Quaternion GetLocalBasis( int nIndex ) const = 0;
	virtual void SetLocalBasis( int nIndex, const Quaternion &qBasis ) = 0;

	// Named by what it does: tests the free linear and angular axes of the joint (and, with
	// a body, the masses and mass priorities of the two bodies) against the flags
	virtual bool TestFreeAxes( uint32 nFlags ) const = 0;
	virtual bool TestFreeAxes( uint32 nFlags, const IPhysicsBody *pBody ) const = 0;

	// A disabled linear or angular constraint leaves those axes free
	virtual void EnableLinearConstraint( bool bEnable ) = 0;
	virtual bool IsLinearConstraintEnabled() const = 0;
	virtual void EnableAngularConstraint( bool bEnable ) = 0;
	virtual bool IsAngularConstraintEnabled() const = 0;

	// Named by what it does: accumulated impulse of one axis (the generic joint only, 0
	// for the other kinds)
	virtual float GetLinearConstraintImpulse( int nAxis ) const = 0;
	virtual float GetLinearConstraintImpulse() const = 0;
	virtual float GetAngularConstraintImpulse() const = 0;

	// When a limit is above zero, an impulse over it breaks the joint
	virtual void SetMaxLinearConstraintImpulse( float flMaxImpulse ) = 0;
	virtual float GetMaxLinearConstraintImpulse() const = 0;
	virtual void SetMaxAngularConstraintImpulse( float flMaxImpulse ) = 0;
	virtual float GetMaxAngularConstraintImpulse() const = 0;

	// Added to the difference of the mass priorities of the two bodies
	virtual void SetMassPriorityShift( int8 nShift ) = 0;
	virtual int8 GetMassPriorityShift() const = 0;

	// Named by what they do: a pointer kept by the joint for its owner
	virtual void SetUserData( void *pUserData ) = 0;
	virtual void *GetUserData() const = 0;

	// Does nothing
	virtual void Stub_60() = 0;

	// Returns 0
	virtual int Stub_61() = 0;
	virtual const CUtlString &GetName() const = 0;
	virtual void SetName( const char *pszName ) = 0;

	// Named by what they do: handle of the entity that owns the joint
	virtual void SetEntityHandle( uint32 nHandle ) = 0;
	virtual uint32 GetEntityHandle() const = 0;

	// -1 once the joint is removed from the world
	virtual int GetIndexInWorld() const = 0;

	// Collision between the two bodies of the joint
	virtual void EnableCollision( bool bEnable ) = 0;
	virtual bool IsCollisionEnabled() const = 0;

	// Named by what it does: the transform of the body that satisfies the joint given the
	// two transforms; a free linear or angular part keeps the relative position or rotation
	virtual CTransform ComputeConstrainedTransform( const IPhysicsBody *pBody, const CTransform &xform1, const CTransform &xform2, bool bLinear, bool bAngular, uint8 nMode ) const = 0;

	// Named by what it does: calls the break handler with the joint and disables it; the
	// joint stays in the world until it is removed
	virtual void Break() = 0;

	// Called when the joint breaks
	virtual void SetOnBreakHandler( const CUtlDelegate< void ( IPhysicsJoint * ) > &handler ) = 0;

	// Named by what it does: the solver joint behind this interface
	virtual CRnJoint *GetRnJoint() const = 0;

	// Does nothing
	virtual void Stub_73() = 0;

	// Returns a zeroed 40-byte value; do not call
	virtual void Stub_74() = 0;

	virtual ~IPhysicsJoint() {}
};

#endif // IPHYSICSJOINT_H
