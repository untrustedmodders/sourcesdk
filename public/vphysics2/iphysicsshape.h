//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A collision shape of a rigid body.
//
//=============================================================================//

#ifndef IPHYSICSSHAPE_H
#define IPHYSICSSHAPE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"
#include "mathlib/vector.h"

class IPhysicsBody;
class CRnContact;
class CTransform;
class Color;
struct matrix3x4_t;
struct AABB_t;
struct RnMaterial_t;
struct RnCollisionAttr_t;
struct PhysicsContact_t;

//-----------------------------------------------------------------------------
// Geometry kind of a shape.
//-----------------------------------------------------------------------------
enum PhysicsShapeType_t
{
	SHAPE_SPHERE = 0,
	SHAPE_CAPSULE = 1,
	SHAPE_HULL = 2,
	SHAPE_MESH = 3,
	SHAPE_COMPOUND = 4,
};

//-----------------------------------------------------------------------------
// Contact counters of a shape, filled by IPhysicsShape::GetContactStats.
// Named by what they hold.
//-----------------------------------------------------------------------------
struct RnContactStats_t
{
	int32 m_nContacts;
	int32 m_nStaticContacts;
	int32 m_nPoints;
	int32 m_nTouchingPoints;
	int32 m_nManifolds;
};

//-----------------------------------------------------------------------------
// A collision shape of a rigid body: material, collision attributes, queries
// against the shape, its bounds and its contacts.
//
// The query results (pResult of the casts) and the query shapes (pShape) are
// structures of the physics library that are not declared here.
//-----------------------------------------------------------------------------
abstract_class IPhysicsShape
{
public:
	// Named by what they do: removes the shape from the broadphase and destroys
	// its contacts, or puts it back
	virtual bool IsEnabled() const = 0;
	virtual void SetEnabled( bool bEnabled ) = 0;

	virtual IPhysicsBody *GetOwnerBody() = 0;
	virtual PhysicsShapeType_t GetType() const = 0;

	// Named by what it does: fills the query shape that describes this shape
	virtual void GetGenericShape( void *pShape ) const = 0;

	// Returns true when the density changed; bUpdateMass then rebuilds the mass of the body
	virtual bool SetMaterial( const RnMaterial_t &material, bool bUpdateMass ) = 0;
	virtual const RnMaterial_t *GetMaterial() const = 0;

	// The material index is the name hash of a surface property. Returns false
	// when no surface property has that hash
	virtual bool SetMaterialIndex( CUtlStringToken surfacePropertyHash ) = 0;
	virtual CUtlStringToken GetMaterialIndex() const = 0;

	// bRefilter filters the contacts and the broadphase pairs of the shape again
	virtual void SetCollisionAttributes( const RnCollisionAttr_t &attr, bool bRefilter ) = 0;
	virtual const RnCollisionAttr_t &GetCollisionAttributes() const = 0;
	virtual uint8 GetCollisionGroup() const = 0;
	virtual void SetBaseCollisionAttributes( const RnCollisionAttr_t &attr ) = 0;

	virtual bool CastRay( void *pResult, const Vector &vStart, const Vector &vDelta, float flMaxFraction ) const = 0;

	// A radius below FLT_EPSILON casts a ray
	virtual bool CastSphere( void *pResult, const Vector &vStart, const Vector &vDelta, float flRadius, float flMaxFraction ) const = 0;
	virtual bool CastBox( void *pResult, const matrix3x4_t &xf, const Vector &vMins, const Vector &vMaxs, const Vector &vDelta, float flMaxFraction ) const = 0;

	// Named by what it does: casts a query shape
	virtual bool CastShape( void *pResult, const matrix3x4_t &xf, const Vector &vStart, const Vector &vDelta, const void *pShape, float flMaxFraction ) const = 0;

	virtual bool Overlap( const Vector &vCenter, float flRadius ) const = 0;
	virtual bool Overlap( const matrix3x4_t &xf, const AABB_t &box ) const = 0;
	virtual bool Overlap( const CTransform &xf, const AABB_t &box ) const = 0;
	virtual bool Overlap( const CTransform &xf, const void *pShape ) const = 0;

	virtual Vector GetClosestPoint( const Vector &vPoint ) const = 0;

	// Returns the mass properties of the shape by value
	virtual void Stub_22() = 0;

	// Named by what they do: bounds of the broadphase proxy, local bounds and
	// bounds at the transform of the body
	virtual AABB_t GetProxyBounds() const = 0;
	virtual AABB_t BuildBounds() const = 0;
	virtual AABB_t BuildWorldBounds() const = 0;

	virtual Vector GetSupport( const Vector &vDirection ) const = 0;
	virtual Vector GetSupport( const CTransform &xf, const Vector &vDirection ) const = 0;

	// Returns the distance query proxy of the shape by value
	virtual void Stub_28() = 0;

	virtual float GetVolume() const = 0;
	virtual Vector GetOrthographicAreas() const = 0;

	// The shape of the contact that is not this one; null when the shape is not in it
	virtual IPhysicsShape *GetOtherShape( const PhysicsContact_t *pContact ) const = 0;
	virtual void GetContacts( CUtlVector< PhysicsContact_t > *pContacts ) const = 0;
	virtual RnContactStats_t GetContactStats() const = 0;
	virtual IPhysicsShape *GetOtherShape( CRnContact *pContact ) const = 0;
	virtual void GetContacts( CUtlVector< CRnContact * > *pContacts ) const = 0;

	// Named by what it does: sorted entity handles of the bodies touching the shape
	virtual void GetTouchingEntities( CUtlVector< uint32 > *pHandles ) const = 0;

	// Named by what they do: touching contacts of a shape with this set are handed
	// to the contact callback of the world
	virtual void SetContactCallbackEnabled( bool bEnabled ) = 0;
	virtual bool IsContactCallbackEnabled() const = 0;

	virtual size_t GetRuntimeSize() const = 0;

	// Named by what it does: volume and centroid of the part of the shape below a fluid surface
	virtual void ComputeSubmergedVolume( const void *pSurface, void *pResult ) const = 0;

	virtual void SetUserData( void *pUserData ) = 0;
	virtual void *GetUserData() const = 0;

	// Does nothing
	virtual void SetDebugName( const char *pName ) = 0;

	// Returns null
	virtual const char *GetDebugName() const = 0;
	virtual const char *GetOwnerDebugName() const = 0;
	virtual void SetUserFriendlyName( const char *pName ) = 0;
	virtual const char *GetUserFriendlyName() const = 0;

	// Named by what it does: draws the shape at a transform into a debug overlay
	virtual void DebugDraw( void *pOverlay, const CTransform &xf, const Color &color, uint64 nFlags, float flDuration ) const = 0;

	// A float of the shape, 1 by default
	virtual void Stub_49( float flValue ) = 0;
	virtual float Stub_50() const = 0;

	virtual ~IPhysicsShape() {}
};

#endif // IPHYSICSSHAPE_H
