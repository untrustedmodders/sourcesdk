//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Walks the contact points of a rigid body.
//
//=============================================================================//

#ifndef IPHYSICSFRICTIONSNAPSHOT_H
#define IPHYSICSFRICTIONSNAPSHOT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"

class IPhysicsBody;

//-----------------------------------------------------------------------------
// Iterator over the contact points of a body, point by point through the
// manifolds of every contact. Created by IPhysicsBody::CreateFrictionSnapshot.
// Normals and forces are given as seen from the body the snapshot was made for.
//-----------------------------------------------------------------------------
abstract_class IPhysicsFrictionSnapshot
{
public:
	virtual ~IPhysicsFrictionSnapshot() {}

	// False once every point was visited
	virtual bool IsValid() const = 0;

	// 0 is the body of the snapshot, 1 the other body of the contact
	virtual IPhysicsBody *GetBody( int nIndex ) const = 0;
	virtual void GetContactPoint( Vector &vPoint ) const = 0;
	virtual void GetSurfaceNormal( Vector &vNormal ) const = 0;
	virtual float GetNormalForce() const = 0;

	// Same as GetNormalForce
	virtual float GetEnergyAbsorbed() const = 0;
	virtual void NextFrictionData() = 0;

	// Square root of the product of the friction of the two shapes
	virtual float GetFrictionCoefficient() const = 0;

	// Does nothing
	virtual void GetFrictionData( void *pData ) = 0;
};

#endif // IPHYSICSFRICTIONSNAPSHOT_H
