//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Rubikon shape, body and softbody descriptions
//
//=============================================================================//

#ifndef RNDESCS_H
#define RNDESCS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "mathlib/vector.h"
#include "mathlib/vectorws.h"
#include "mathlib/femodeldesc.h"
#include "vphysics2/rnshapes.h"

#include "schemacompiler/schemaon.h"

//-----------------------------------------------------------------------------
// The common part of a shape description: the collision attributes and the
// surface property of the shape (indices into the lists of its owner) and a
// name for tools.
//-----------------------------------------------------------------------------
schema struct RnShapeDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	uint32 m_nCollisionAttributeIndex;
	uint32 m_nSurfacePropertyIndex;
	CUtlString m_UserFriendlyName;
	bool m_bUserFriendlyNameSealed;
	bool m_bUserFriendlyNameLong;
	uint32 m_nToolMaterialHash;
};

schema struct RnSphereDesc_t : public RnShapeDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	RnSphere_t m_Sphere;
};

schema struct RnCapsuleDesc_t : public RnShapeDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	RnCapsule_t m_Capsule;
};

schema struct RnHullDesc_t : public RnShapeDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	RnHull_t m_Hull;
};

schema struct RnMeshDesc_t : public RnShapeDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	RnMesh_t m_Mesh;
};

schema struct RnCompoundDesc_t : public RnShapeDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	RnCompound_t m_Compound;
};

schema enum DynamicContinuousContactBehavior_t : uint8
{
	DYNAMIC_CONTINUOUS_ALLOW_IF_REQUESTED_BY_OTHER_BODY = 0,
	DYNAMIC_CONTINUOUS_ALWAYS = 1,
	DYNAMIC_CONTINUOUS_NEVER = 2,
};

//-----------------------------------------------------------------------------
// Saved state of a rigid body.
//-----------------------------------------------------------------------------
schema struct RnBodyDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlString m_sDebugName;
	VectorWS m_vPosition;
	QuaternionStorage m_qOrientation;
	Vector m_vLinearVelocity;
	Vector m_vAngularVelocity;
	Vector m_vLocalMassCenter;
	Vector m_LocalInertiaInv[ 3 ];
	float32 m_flMassInv;
	float32 m_flGameMass;
	float32 m_flMassScaleInv;
	float32 m_flInertiaScaleInv;
	float32 m_flLinearDamping;
	float32 m_flAngularDamping;
	float32 m_flLinearDragScale;
	float32 m_flAngularDragScale;
	float32 m_flLinearFluidDragScale;
	float32 m_flAngularFluidDragScale;
	Vector m_vLastAwakeForceAccum;
	Vector m_vLastAwakeTorqueAccum;
	float32 m_flBuoyancyScale;
	float32 m_flGravityScale;
	float32 m_flTimeScale;
	int32 m_nBodyType;
	uint32 m_nGameIndex;
	uint32 m_nGameFlags;
	int8 m_nMinVelocityIterations;
	int8 m_nMinPositionIterations;
	int8 m_nMassPriority;
	bool m_bEnabled;
	bool m_bSleeping;
	bool m_bIsContinuousEnabled;
	bool m_bDragEnabled;
	Vector m_vGravity;
	bool m_bSpeculativeEnabled;
	bool m_bHasShadowController;
	DynamicContinuousContactBehavior_t m_nDynamicContinuousContactBehavior;
};

//-----------------------------------------------------------------------------
// Particle softbody: particles, the springs between two particles and the
// capsules spanned by two particles.
//-----------------------------------------------------------------------------
schema struct RnSoftbodyParticle_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_flMassInv;
};

schema struct RnSoftbodySpring_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	uint16 m_nParticle[ 2 ];
	float32 m_flLength;
};

schema struct RnSoftbodyCapsule_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vCenter[ 2 ];
	float32 m_flRadius;
	uint16 m_nParticle[ 2 ];
};

#include "schemacompiler/schemaoff.h"

#endif // RNDESCS_H
