//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Descriptions of the joints a physics world creates
//
//=============================================================================//

#ifndef PHYSICSJOINTDESC_H
#define PHYSICSJOINTDESC_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier1/utldelegate.h"

class IPhysicsBody;
class IPhysicsJoint;

enum PhysicsJointType_t
{
	NULL_JOINT = 0,
	SPHERICAL_JOINT = 1,
	PRISMATIC_JOINT = 2,
	REVOLUTE_JOINT = 3,
	QUAT_ORTHOTWIST_JOINT = 4,
	MOUSE_JOINT = 5,
	WELD_JOINT = 6,
	SPRING = 7,
	PULLEY = 8,
	GEAR = 9,
	CONICAL_JOINT = 10,
	PRISMATIC_WELD_FUSED_JOINT = 11,
	REVOLUTE_WELD_FUSED_JOINT = 12,
	GENERIC_JOINT = 13,
	BEVEL_GEAR_FAST_JOINT = 14,
	SPLINE_JOINT = 15,
	WHEEL_JOINT = 16,

	JOINT_COUNT = 17,
};

enum PhysicsJointMotorMode_t
{
	JOINT_MOTOR_POSITION_MODE = 0,
	JOINT_MOTOR_VELOCITY_MODE = 1,
	JOINT_MOTOR_POSITION_AND_VELOCITY_MODE = 2,
	JOINT_MOTOR_DISABLED = 3,
};

enum JointMotion_t
{
	JOINT_MOTION_FREE = 0,
	JOINT_MOTION_LOCKED = 1,

	JOINT_MOTION_COUNT = 2,
};

//-----------------------------------------------------------------------------
// Common part of every joint description. Both local frames are relative to
// their body; a missing body means the world.
//-----------------------------------------------------------------------------
struct PhysicsJointDesc_t
{
	PhysicsJointType_t m_nType;
	IPhysicsBody *m_pBody1;
	IPhysicsBody *m_pBody2;
	Vector m_vLocalOrigin1;
	Quaternion m_qLocalBasis1;
	Vector m_vLocalOrigin2;
	Quaternion m_qLocalBasis2;
	bool m_bIsEnabled;
	bool m_bIsLinearConstraintEnabled;
	bool m_bIsAngularConstraintEnabled;
	bool m_bEnableCollision;

	// Named by what it does: the local origins are given in the scaled space
	// of their body and get divided by the body scale.
	bool m_bApplyBodyScale;

	float m_flFriction;
	float m_flElasticity;
	float m_flPlasticity;
	float m_flMaxLinearConstraintImpulse;
	float m_flMaxAngularConstraintImpulse;
	CUtlDelegate< void ( IPhysicsJoint * ) > m_BreakDelegate;
	CUtlString m_Tag;

	// Named by what it does: lets one of the two bodies be null (attached
	// to the world).
	bool m_bAllowMissingBody;
};

struct PhysicsSphericalJointDesc_t : public PhysicsJointDesc_t
{
	PhysicsJointMotorMode_t m_nMotorMode;
	Quaternion m_qMotorTargetOrientation;
	float m_flMotorFrequency;
	float m_flMotorDampingRatio;
	Vector m_vMotorTargetVelocity;
	float m_flMotorMaxTorque;
};

struct PhysicsConicalJointDesc_t : public PhysicsJointDesc_t
{
	PhysicsJointMotorMode_t m_nMotorMode;
	Quaternion m_qMotorTargetOrientation;
	float m_flMotorFrequency;
	float m_flMotorDampingRatio;
	Vector m_vMotorTargetVelocity;
	float m_flMotorMaxTorque;
	bool m_bEnableSwingLimit;
	float m_flSwingLimit;
	bool m_bEnableTwistLimit;
	float m_flMinTwistAngle;
	float m_flMaxTwistAngle;
};

struct PhysicsPrismaticJointDesc_t : public PhysicsJointDesc_t
{
	bool m_bUseBlockSolver;
	PhysicsJointMotorMode_t m_nMotorMode;
	float m_flMotorTargetOffset;
	float m_flMotorFrequency;
	float m_flMotorDampingRatio;
	float m_flMotorTargetVelocity;
	float m_flMotorMaxForce;
	bool m_bEnableLimit;
	float m_flMinOffset;
	float m_flMaxOffset;
};

// Angles in degrees.
struct PhysicsRevoluteJointDesc_t : public PhysicsJointDesc_t
{
	bool m_bUseBlockSolver;
	PhysicsJointMotorMode_t m_nMotorMode;
	float m_flMotorTargetAngle;
	float m_flMotorFrequency;
	float m_flMotorDampingRatio;
	float m_flMotorTargetVelocity;
	float m_flMotorMaxTorque;
	bool m_bEnableLimit;
	float m_flMinAngle;
	float m_flMaxAngle;
};

struct PhysicsWeldJointDesc_t : public PhysicsJointDesc_t
{
	bool m_bUseBlockSolver;
	float m_flLinearFrequency;
	float m_flLinearDampingRatio;
	float m_flMaxForce;
	float m_flAngularFrequency;
	float m_flAngularDampingRatio;
	float m_flMaxTorque;
};

// Per axis of the joint frame.
struct PhysicsGenericJointDesc_t : public PhysicsJointDesc_t
{
	JointMotion_t m_nLinearMotions[ 3 ];
	float m_flLinearFrequencies[ 3 ];
	float m_flLinearDampingRatios[ 3 ];
	float m_flMaxLinearImpulses[ 3 ];
	JointMotion_t m_nAngularMotions[ 3 ];
	float m_flAngularFrequencies[ 3 ];
	float m_flAngularDampingRatios[ 3 ];
	float m_flMaxAngularImpulses[ 3 ];
};

struct PhysicsSpringJointDesc_t : public PhysicsJointDesc_t
{
	float m_flFrequency;
	float m_flDampingRatio;
	float m_flReferenceMass;
	float m_flMinRestLength;
	float m_flMaxRestLength;
};

struct PhysicsPulleyJointDesc_t : public PhysicsJointDesc_t
{
	Vector m_vGround1;
	Vector m_vGround2;
	float m_flRestLength1;
	float m_flRestLength2;
	float m_flRatio;
	float m_flFrequency;
	float m_flDampingRatio;
	bool m_bIsRigid;
};

//-----------------------------------------------------------------------------
// The path is a piecewise cubic curve through the points; the three arrays
// have one entry per point and at least two points.
//-----------------------------------------------------------------------------
struct PhysicsSplineJointDesc_t : public PhysicsJointDesc_t
{
	CUtlVector< Vector > m_Points;

	// Named by what they do: the two tangents of each point of the path.
	CUtlVector< Vector > m_InTangents;
	CUtlVector< Vector > m_OutTangents;

	float m_flLinearFrequency;
	float m_flLinearDampingRatio;

	// Named by what they do: a velocity motor along the path.
	bool m_bEnableMotor;
	float m_flMotorTargetVelocity;
	float m_flMotorMaxForce;

	bool m_bEnableLimit;
};

// Angles in degrees.
struct PhysicsWheelJointDesc_t : public PhysicsJointDesc_t
{
	float m_flSuspensionFrequency;
	float m_flSuspensionDampingRatio;
	float m_flSuspensionRestLoad;
	float m_flSuspensionHeightOffset;
	bool m_bEnableSuspensionLimit;
	float m_flMinSuspensionOffset;
	float m_flMaxSuspensionOffset;
	PhysicsJointMotorMode_t m_nSteeringMotorMode;
	float m_flSteeringMotorFrequency;
	float m_flSteeringMotorDampingRatio;
	float m_flSteeringMotorTargetAngle;
	float m_flSteeringMotorTargetVelocity;
	float m_flSteeringMotorMaxTorque;
	float m_flSteeringMotorFriction;
	bool m_bEnableSteeringLimit;
	float m_flMinSteeringAngle;
	float m_flMaxSteeringAngle;
	bool m_bEnableSpinMotor;
	float m_flSpinMotorTargetVelocity;
	float m_flSpinMotorMaxTorque;
};

#endif // PHYSICSJOINTDESC_H
