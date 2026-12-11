//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Rubikon geometric query parameters and results
//
//=============================================================================//

#ifndef RNQUERIES_H
#define RNQUERIES_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "vphysics2/rnshapes.h"

class IPhysicsBody;
class IPhysicsShape;
class CPhysSurfaceProperties;

//-----------------------------------------------------------------------------
// Result state of a cast: the low three bits of the returned value.
//-----------------------------------------------------------------------------
enum RnState_t
{
	STATE_UNKNOWN = 0,
	STATE_FAILED = 1,
	STATE_OVERLAPPED = 2,
	STATE_TOUCHING = 3,
	STATE_SEPARATED = 4,
};

//-----------------------------------------------------------------------------
// Motion of a shape over a cast: start and end position, start and end
// orientation. The casts negate the end orientation when it is in the other
// hemisphere than the start one.
//-----------------------------------------------------------------------------
struct RnSweptTransform_t
{
	Vector m_vPosition1;
	Vector m_vPosition2;
	Quaternion m_qOrientation1;
	Quaternion m_qOrientation2;
};

//-----------------------------------------------------------------------------
// Result of a linear cast, returned by value in a register: the state and
// the time of impact in [0, 1] along the swept transforms.
//-----------------------------------------------------------------------------
struct RnLinearCastResult_t
{
	RnState_t m_nState;
	float m_flTime;
};

//-----------------------------------------------------------------------------
// Mass properties of a shape. Named by what they hold: the rows of the
// inertia tensor (fourth component zero), the center of mass and the mass.
// A zero mass gives an identity tensor.
//-----------------------------------------------------------------------------
struct ALIGN16 RnMassProperties_t
{
	VectorAligned m_vInertia[ 3 ];
	Vector m_vCenterOfMass;
	float m_flMass;
} ALIGN16_POST;

//-----------------------------------------------------------------------------
// Result of a shape cast, returned through the hidden return pointer. A
// separated cast leaves the time at 1 and the rest zero. m_vPoint1 and
// m_vPoint2 are the closest points on the two shapes at the time of impact,
// m_vNormal is the unit vector from the first to the second (named by what it
// holds).
//-----------------------------------------------------------------------------
struct RnShapeCastResult_t
{
	RnState_t m_nState;
	float m_flTime;
	Vector m_vPoint1;
	Vector m_vPoint2;
	Vector m_vNormal;
};

//-----------------------------------------------------------------------------
// Result of a closest points (GJK distance) query: the distance and the
// closest point on each shape.
//-----------------------------------------------------------------------------
struct RnClosestPointsResult_t
{
	float m_flDistance;
	Vector m_vPoint1;
	Vector m_vPoint2;
};

//-----------------------------------------------------------------------------
// One hit of a world ray, sphere, box or shape cast. m_flFraction starts at 1
// (no hit); m_flHitOffset is the plane distance of the hit, the dot product of
// the normal and the hit point. m_nShapeFeature and m_nTriangle are -1 when
// the hit shape has no such feature.
//-----------------------------------------------------------------------------
struct PhysicsTrace_t
{
	IPhysicsBody *m_HitObject;
	IPhysicsShape *m_HitShape;
	Vector m_vHitPoint;
	Vector m_vHitNormal;
	const CPhysSurfaceProperties *m_pSurfaceProperties;
	float m_flHitOffset;
	float m_flFraction;
	int32 m_nShapeFeature;
	int32 m_nTriangle;
	bool m_bStartInSolid;
};

//-----------------------------------------------------------------------------
// How a world overlap query tests a candidate: against its broadphase proxy
// (bounds) only, or against the shape itself.
//-----------------------------------------------------------------------------
enum OverlapTest_t
{
	OVERLAP_TEST_PROXY = 0,
	OVERLAP_TEST_SHAPE = 1,
};

//-----------------------------------------------------------------------------
// One hit of a world sweep: the hit body and shape, the fraction of the sweep
// at the time of impact (1 = no hit), the shape feature (child of a compound)
// and the triangle of a mesh, -1 when the shape has none. The game keeps the
// hit with the smallest fraction for the single sweeps and appends every hit
// for the multiple ones.
//-----------------------------------------------------------------------------
struct CSweepResult
{
	CSweepResult()
	{
		m_hBody = NULL;
		m_hShape = NULL;
		m_flAlpha = 1.0f;
		m_nShapeFeature = -1;
		m_nTriangle = -1;
	}

	bool DidHit() const { return m_flAlpha < 1.0f; }

	IPhysicsBody *m_hBody;
	IPhysicsShape *m_hShape;
	float m_flAlpha;
	int32 m_nShapeFeature;
	int32 m_nTriangle;
};

//-----------------------------------------------------------------------------
// One hit of a world linear cast: the sweep hit plus the contact point and
// normal (zero when there is no hit). The base has a user-provided
// constructor, so the Itanium ABI places m_vHitPoint in its tail padding.
//-----------------------------------------------------------------------------
struct CLinearSweepResult : public CSweepResult
{
	CLinearSweepResult()
	{
		m_vHitPoint.Init();
		m_vHitNormal.Init();
	}

	Vector m_vHitPoint;
	Vector m_vHitNormal;
};

//-----------------------------------------------------------------------------
// One contact plane of a world collide query and the shape it belongs to.
//-----------------------------------------------------------------------------
class CRnPlaneResult
{
public:
	RnPlane_t m_Plane;
	IPhysicsShape *m_hShape;
};

#endif // RNQUERIES_H
