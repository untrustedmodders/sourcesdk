#ifndef IPHYSICSSPLINE_H
#define IPHYSICSSPLINE_H

#pragma once

#include <functional>

#include "tier0/platform.h"
#include "tier0/utlvector.h"
#include "tier0/utlleanvector.h"
#include "mathlib/vector.h"
#include "mathlib/vectorws.h"

//-----------------------------------------------------------------------------
// A spline the physics can follow. A second base of CPathSimple and
// CPathParticleRope.
//
// Virtual methods only, in the order of the game's table: the destructor (two slots
// on Linux, one on Windows) and five methods. The first four are named by what CPathSimple
// does with them.
//-----------------------------------------------------------------------------
abstract_class IPhysicsSpline
{
public:
	virtual ~IPhysicsSpline() {}

	// The number of nodes of the spline; CPathSimple builds the spline first when it is empty
	virtual int GetPointCount() = 0;
	// The node positions in world space
	virtual void GetWorldPositions( CUtlVector< Vector > *pOut ) = 0;
	// The in-tangents of the nodes in world space
	virtual void GetWorldInTangents( CUtlVector< Vector > *pOut ) = 0;
	// The out-tangents of the nodes in world space
	virtual void GetWorldOutTangents( CUtlVector< Vector > *pOut ) = 0;
	// Empty by default. CPathSimple finds the spline parameters of the two positions of the body
	// and, for every node passed between them, adds a call of the path's node-passed slot (with
	// the entity handle, nBody and the node index) to events, which the caller runs later
	virtual void FireEventsOnBodyMovementAsync( uint32 nBody, const VectorWS &vecStart, const VectorWS &vecEnd, CUtlLeanVector< std::function< void() > > &events ) = 0;
};

#endif // IPHYSICSSPLINE_H
