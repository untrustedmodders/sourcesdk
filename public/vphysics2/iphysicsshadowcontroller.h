//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Moves a rigid body toward a target position and orientation.
//
//=============================================================================//

#ifndef IPHYSICSSHADOWCONTROLLER_H
#define IPHYSICSSHADOWCONTROLLER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "vphysics2/quat.h"

class Quaternion;
class QAngle;

//-----------------------------------------------------------------------------
// Shadow controller of a body, created by IPhysicsBody::CreateShadowController.
//-----------------------------------------------------------------------------
abstract_class IPhysicsShadowController
{
public:
	virtual ~IPhysicsShadowController() {}

	// Named by what they do: current target of the controller; either pointer may be null
	virtual void GetTargetPosition( Vector *pPosition, Quat *pOrientation ) const = 0;
	virtual void GetTargetPosition( Vector *pPosition, QAngle *pAngles ) const = 0;

	// Named by what they do: sets the target and the time to reach it
	virtual void Update( const Vector &vPosition, const Quat &qOrientation, float flTimeOffset ) = 0;
	virtual void Update( const Vector &vPosition, const QAngle &angles, float flTimeOffset ) = 0;

	// Do nothing
	virtual void Stub_6() = 0;
	virtual void Stub_7() = 0;

	// Zeroes the vector
	virtual void Stub_8( Vector *pOut ) const = 0;

	// Returns 0
	virtual float Stub_9() const = 0;

	// Does nothing
	virtual void Stub_10() = 0;

	// Both true when the controlled body is static
	virtual bool Stub_11() const = 0;
	virtual bool Stub_12() const = 0;
};

#endif // IPHYSICSSHADOWCONTROLLER_H
