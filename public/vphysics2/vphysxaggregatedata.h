//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Physics data of a model resource: body parts with their shapes,
// joints, constraints, collision attributes and the softbody descriptions
//
//=============================================================================//

#ifndef VPHYSXAGGREGATEDATA_H
#define VPHYSXAGGREGATEDATA_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlvector.h"
#include "tier0/utlleanvector.h"
#include "tier0/utlstring.h"
#include "tier0/globalsymbol.h"
#include "mathlib/vector.h"
#include "mathlib/mathlib.h"
#include "mathlib/transform.h"
#include "mathlib/femodeldesc.h"
#include "vphysics2/rnshapes.h"
#include "vphysics2/rndescs.h"

#include "schemacompiler/schemaon.h"

//-----------------------------------------------------------------------------
// The shapes of a body part, grouped by kind, and the collision attribute
// index of every shape.
//-----------------------------------------------------------------------------
schema struct VPhysics2ShapeDef_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlLeanVector< RnSphereDesc_t > m_spheres;
	CUtlLeanVector< RnCapsuleDesc_t > m_capsules;
	CUtlLeanVector< RnHullDesc_t > m_hulls;
	CUtlLeanVector< RnMeshDesc_t > m_meshes;
	CUtlLeanVector< RnCompoundDesc_t > m_compounds;
	CUtlVector< uint16 > m_CollisionAttributeIndices;
};

schema struct VPhysXBodyPart_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	enum VPhysXFlagEnum_t
	{
		FLAG_STATIC = 1,
		FLAG_KINEMATIC = 2,
		FLAG_JOINT = 4,
		FLAG_MASS = 8,
		FLAG_ALWAYS_DYNAMIC_ON_CLIENT = 16,
		FLAG_DISABLE_CCD = 32,
	};

	uint32 m_nFlags;
	float32 m_flMass;
	VPhysics2ShapeDef_t m_rnShape;
	uint16 m_nCollisionAttributeIndex;
	uint16 m_nReserved;
	float32 m_flInertiaScale;
	float32 m_flLinearDamping;
	float32 m_flAngularDamping;
	float32 m_flLinearDrag;
	float32 m_flAngularDrag;
	bool m_bOverrideMassCenter;
	Vector m_vMassCenterOverride;
};

//-----------------------------------------------------------------------------
// Collision attributes of the shapes, as layer indices and as the names they
// were authored with.
//-----------------------------------------------------------------------------
schema struct VPhysXCollisionAttributes_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	int32 m_nIncludeDetailLayerCount;
	uint32 m_CollisionGroup;
	CUtlVector< uint32 > m_InteractAs;
	CUtlVector< uint32 > m_InteractWith;
	CUtlVector< uint32 > m_InteractExclude;
	CUtlVector< uint32 > m_DetailLayers;
	CUtlString m_CollisionGroupString;
	CUtlVector< CUtlString > m_InteractAsStrings;
	CUtlVector< CUtlString > m_InteractWithStrings;
	CUtlVector< CUtlString > m_InteractExcludeStrings;
	CUtlVector< CUtlString > m_DetailLayerStrings;
};

schema struct VPhysXConstraintParams_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	// Bit numbers in m_nFlags
	enum EnumFlags0_t
	{
		FLAG0_SHIFT_INTERPENETRATE = 0,
		FLAG0_SHIFT_CONSTRAIN = 1,
		FLAG0_SHIFT_BREAKABLE_FORCE = 2,
		FLAG0_SHIFT_BREAKABLE_TORQUE = 3,
	};

	int8 m_nType;
	int8 m_nTranslateMotion;
	int8 m_nRotateMotion;
	int8 m_nFlags;
	Vector m_anchor[ 2 ];
	QuaternionStorage m_axes[ 2 ];
	float32 m_maxForce;
	float32 m_maxTorque;
	float32 m_linearLimitValue;
	float32 m_linearLimitRestitution;
	float32 m_linearLimitSpring;
	float32 m_linearLimitDamping;
	float32 m_twistLowLimitValue;
	float32 m_twistLowLimitRestitution;
	float32 m_twistLowLimitSpring;
	float32 m_twistLowLimitDamping;
	float32 m_twistHighLimitValue;
	float32 m_twistHighLimitRestitution;
	float32 m_twistHighLimitSpring;
	float32 m_twistHighLimitDamping;
	float32 m_swing1LimitValue;
	float32 m_swing1LimitRestitution;
	float32 m_swing1LimitSpring;
	float32 m_swing1LimitDamping;
	float32 m_swing2LimitValue;
	float32 m_swing2LimitRestitution;
	float32 m_swing2LimitSpring;
	float32 m_swing2LimitDamping;
	Vector m_goalPosition;
	QuaternionStorage m_goalOrientation;
	Vector m_goalAngularVelocity;
	float32 m_driveSpringX;
	float32 m_driveSpringY;
	float32 m_driveSpringZ;
	float32 m_driveDampingX;
	float32 m_driveDampingY;
	float32 m_driveDampingZ;
	float32 m_driveSpringTwist;
	float32 m_driveSpringSwing;
	float32 m_driveSpringSlerp;
	float32 m_driveDampingTwist;
	float32 m_driveDampingSwing;
	float32 m_driveDampingSlerp;
	int32 m_solverIterationCount;
	float32 m_projectionLinearTolerance;
	float32 m_projectionAngularTolerance;
};

//-----------------------------------------------------------------------------
// A constraint between the parent and the child body part.
//-----------------------------------------------------------------------------
schema struct VPhysXConstraint2_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	uint32 m_nFlags;
	uint16 m_nParent;
	uint16 m_nChild;
	VPhysXConstraintParams_t m_params;
};

schema struct VPhysXRange_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	float32 m_flMin;
	float32 m_flMax;
};

//-----------------------------------------------------------------------------
// A joint between two body parts; the frames are relative to the bodies.
//-----------------------------------------------------------------------------
schema struct VPhysXJoint_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	enum Flags_t
	{
		JOINT_FLAGS_NONE = 0,
		JOINT_FLAGS_BODY1_FIXED = 1,
		JOINT_FLAGS_USE_BLOCK_SOLVER = 2,
	};

	uint16 m_nType;
	uint16 m_nBody1;
	uint16 m_nBody2;
	uint16 m_nFlags;
	CTransform m_Frame1;
	CTransform m_Frame2;
	bool m_bEnableCollision;
	bool m_bIsLinearConstraintDisabled;
	bool m_bIsAngularConstraintDisabled;
	bool m_bEnableLinearLimit;
	VPhysXRange_t m_LinearLimit;
	bool m_bEnableLinearMotor;
	Vector m_vLinearTargetVelocity;
	float32 m_flMaxForce;
	bool m_bEnableSwingLimit;
	VPhysXRange_t m_SwingLimit;
	bool m_bEnableTwistLimit;
	VPhysXRange_t m_TwistLimit;
	bool m_bEnableAngularMotor;
	Vector m_vAngularTargetVelocity;
	float32 m_flMaxTorque;
	float32 m_flLinearFrequency;
	float32 m_flLinearDampingRatio;
	float32 m_flAngularFrequency;
	float32 m_flAngularDampingRatio;
	float32 m_flFriction;
	float32 m_flElasticity;
	float32 m_flElasticDamping;
	float32 m_flPlasticity;
	CUtlString m_Tag;
};

//-----------------------------------------------------------------------------
// Hit group of one shape of a body part.
//-----------------------------------------------------------------------------
schema struct PhysShapeMarkup_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	int32 m_nBodyInAggregate;
	int32 m_nShapeInBody;
	CGlobalSymbol m_sHitGroup;
};

schema struct PhysSoftbodyDesc_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlVector< uint32 > m_ParticleBoneHash;
	CUtlVector< RnSoftbodyParticle_t > m_Particles;
	CUtlVector< RnSoftbodySpring_t > m_Springs;
	CUtlVector< RnSoftbodyCapsule_t > m_Capsules;
	CUtlVector< CTransform > m_InitPose;
	CUtlVector< CUtlString > m_ParticleBoneName;
};

//-----------------------------------------------------------------------------
// The physics data of a model: the bones the body parts follow, the parts, and
// the joints, constraints and collision attributes between them.
//-----------------------------------------------------------------------------
schema struct VPhysXAggregateData_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	enum VPhysXFlagEnum_t
	{
		FLAG_IS_POLYSOUP_GEOMETRY = 1,
		FLAG_LEVEL_COLLISION = 16,
		FLAG_IGNORE_SCALE_OBSOLETE_DO_NOT_USE = 32,
	};

	uint16 m_nFlags;
	uint16 m_nRefCounter;
	bool m_bCompoundsPacked;
	CUtlVector< uint32 > m_bonesHash;
	CUtlVector< CUtlString > m_boneNames;
	CUtlVector< uint16 > m_indexNames;
	CUtlVector< uint16 > m_indexHash;
	CUtlVector< matrix3x4a_t > m_bindPose;
	CUtlVector< VPhysXBodyPart_t > m_parts;
	CUtlVector< PhysShapeMarkup_t > m_shapeMarkups;
	CUtlVector< VPhysXConstraint2_t > m_constraints2;
	CUtlVector< VPhysXJoint_t > m_joints;
	PhysFeModelDesc_t *m_pFeModel;
	CUtlVector< uint16 > m_boneParents;
	CUtlVector< uint32 > m_surfacePropertyHashes;
	CUtlVector< VPhysXCollisionAttributes_t > m_collisionAttributes;
	CUtlVector< CUtlString > m_debugPartNames;
	CUtlString m_embeddedKeyvalues;
};

#include "schemacompiler/schemaoff.h"

#endif // VPHYSXAGGREGATEDATA_H
