//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Settings of a Rubikon physics world
//
//=============================================================================//

#ifndef PHYSICSWORLDTYPES_H
#define PHYSICSWORLDTYPES_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/utlvector.h"

class IPhysAggregateInstance;

//-----------------------------------------------------------------------------
// Time stepping of a world (IVPhysics2World::SetSimulation). A new world uses
// CONTINUOUS_SIM.
//-----------------------------------------------------------------------------
enum PhysicsSimulation_t
{
	DISCRETE_SIM = 0,
	CONTINUOUS_SIM = 1,
};

//-----------------------------------------------------------------------------
// Solver stabilization of a world (IVPhysics2World::SetStabilization). A new
// world holds SOLVER_STABILIZATION. Named by what they do: the solver adds
// its stabilization pass for SOLVER_STABILIZATION only.
//-----------------------------------------------------------------------------
enum PhysicsStabilization_t
{
	NO_STABILIZATION = 0,
	SOLVER_STABILIZATION = 1,
};

//-----------------------------------------------------------------------------
// How the bodies of a new aggregate move: by the solver, never, or along
// the transforms the caller sets.
//-----------------------------------------------------------------------------
enum VPhysicsMotionType_t
{
	VPHYSICS_MOTION_TYPE_INVALID = 0,
	VPHYSICS_MOTION_TYPE_DYNAMIC = 1,
	VPHYSICS_MOTION_TYPE_FIXED = 2,
	VPHYSICS_MOTION_TYPE_KEYFRAMED = 3,
};

//-----------------------------------------------------------------------------
// Sleep state changes of the aggregates of a world since the last call:
// those that woke up, those that fell asleep, and every aggregate that is
// awake now.
//-----------------------------------------------------------------------------
struct VPhysXWorldStepResults
{
	CUtlVector< IPhysAggregateInstance * > m_wokeup;
	CUtlVector< IPhysAggregateInstance * > m_asleep;
	CUtlVector< IPhysAggregateInstance * > m_awake;
};

#endif // PHYSICSWORLDTYPES_H
