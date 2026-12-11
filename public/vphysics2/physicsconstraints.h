//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Parameters of the constraint-style joint creation of a Rubikon
//			physics world (IVPhysics2World::Create*Constraint)
//
//=============================================================================//

#ifndef PHYSICSCONSTRAINTS_H
#define PHYSICSCONSTRAINTS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "mathlib/transform.h"

#include "schemacompiler/schemaon.h"

//-----------------------------------------------------------------------------
// Strength, break limits and activation shared by every constraint. A
// constraint that is not active is created with collision between its two
// bodies enabled.
//-----------------------------------------------------------------------------
schema struct constraint_breakableparams_t
{
	float strength;
	float forceLimit;
	float torqueLimit;
	float bodyMassScale[ 2 ];
	bool isActive;
};

//-----------------------------------------------------------------------------
// Limits (degrees) and motor of one rotation axis.
//-----------------------------------------------------------------------------
schema struct constraint_axislimit_t
{
	float flMinRotation;
	float flMaxRotation;
	float flMotorTargetAngSpeed;
	float flMotorMaxTorque;
};

//-----------------------------------------------------------------------------
// Ball and socket: the anchor in the space of each body.
//-----------------------------------------------------------------------------
struct constraint_ballsocketparams_t
{
	Vector constraintPosition[ 2 ];
	constraint_breakableparams_t constraint;
};

//-----------------------------------------------------------------------------
// Ragdoll joint. An axis whose limit range is under five degrees is locked;
// with all three locked the joint is a weld.
//-----------------------------------------------------------------------------
struct constraint_ragdollparams_t
{
	constraint_breakableparams_t constraint;
	CTransform constraintToReference;
	CTransform constraintToAttached;
	int parentIndex;
	int childIndex;
	constraint_axislimit_t axes[ 3 ];
	bool onlyAngularLimits;
	bool isActive;
	bool useClockwiseRotations;
};

//-----------------------------------------------------------------------------
// Pulley: a rope from each body over its pulley point. totalLength is
// filled by the caller but the world measures the lengths itself.
//-----------------------------------------------------------------------------
struct constraint_pulleyparams_t
{
	constraint_breakableparams_t constraint;
	Vector pulleyPosition[ 2 ];
	Vector objectPosition[ 2 ];
	float totalLength;

	// Named by what they do: a positive value replaces the measured rest
	// length of the rope of that body.
	float restLength[ 2 ];

	float gearRatio;

	// Named by what they do: a positive value caps the force of the joint,
	// spring frequency and damping ratio of a soft pulley.
	float maxForce;
	float frequency;
	float dampingRatio;

	bool isRigid;
};

//-----------------------------------------------------------------------------
// Distance (spring joint) between a point of each body.
//-----------------------------------------------------------------------------
struct constraint_lengthparams_t
{
	constraint_breakableparams_t constraint;
	Vector objectPosition[ 2 ];
	float totalLength;
	float minLength;
};

//-----------------------------------------------------------------------------
// Prismatic joint along an axis of the reference body. Equal limits leave
// the axis unlimited; a positive motor force enables the motor.
//-----------------------------------------------------------------------------
struct constraint_slidingparams_t
{
	CTransform attachedRefXform;
	Vector vSlideAxisRef;
	constraint_breakableparams_t constraintParams;
	float flLimitMin;
	float flLimitMax;
	float flMotorMaxForce;
	float flMotorTargetSpeed;
};

//-----------------------------------------------------------------------------
// Weld joint.
//-----------------------------------------------------------------------------
struct constraint_fixedparams_t
{
	CTransform attachedRefXform;
	constraint_breakableparams_t constraint;
};

#include "schemacompiler/schemaoff.h"

#endif // PHYSICSCONSTRAINTS_H
