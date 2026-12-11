//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Rubikon contacts as the physics world hands them out: the two
//          shapes in touch and their contact manifolds
//
//=============================================================================//

#ifndef PHYSICSCONTACT_H
#define PHYSICSCONTACT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "tier1/utlsharedarray.h"

class IPhysicsShape;

//-----------------------------------------------------------------------------
// One point of a contact manifold. The points are kept in the local space of
// the two bodies; the separation is recomputed from them and the manifold
// normal, it is not stored.
//-----------------------------------------------------------------------------
struct ManifoldPoint_t
{
	Vector m_vLocalP1;
	Vector m_vLocalP2;

	// Normal impulse, carried over from the point with the same id of the
	// previous step (warm starting)
	float m_flImpulse;

	// Feature pair the point comes from; matches points between steps
	uint32 m_nID;

	// Triangle of a mesh shape, otherwise the value the shape pair passes
	int32 m_nTriangle;

	// Named by what it holds: where on m_nTriangle the point lies, 1 to 3 a
	// vertex, 4 to 6 an edge, 7 the face; 0 for shapes that are not meshes
	uint8 m_nTriangleFeature;

	// Named by what it holds: set when no point of the previous step had the
	// same id, so the impulse starts at zero
	bool m_bNew;
};

//-----------------------------------------------------------------------------
// Contact manifold of a shape pair: up to four points sharing one normal and
// friction frame. The friction and twist impulses are carried over between
// steps like the point impulses.
//-----------------------------------------------------------------------------
struct Manifold_t
{
	int m_nPointCount;
	Vector m_vCenter;
	Vector m_vNormal;
	float m_flTwistImpulse;
	Vector m_vTangent1;
	float m_flTangentImpulse1;
	Vector m_vTangent2;
	float m_flTangentImpulse2;
	ManifoldPoint_t m_Points[ 4 ];
};

//-----------------------------------------------------------------------------
// A contact as IVPhysics2World::GetContact, GetReportContact and the contact
// callback hand it out.
//
// m_pManifolds holds a reference on the manifold array of the contact (NULL
// when it has none). Filling a record that already holds an array releases
// that one first. The holder of the last reference returns the array with
// IVPhysics2::FreePooledArray.
//-----------------------------------------------------------------------------
struct PhysicsContact_t
{
	IPhysicsShape *m_pShape1;
	IPhysicsShape *m_pShape2;

	// Named by what it does: zeroed by every code that creates a record and
	// read by none
	int32 m_nUnused;

	CUtlSharedArray< Manifold_t > *m_pManifolds;
};

#endif // PHYSICSCONTACT_H
