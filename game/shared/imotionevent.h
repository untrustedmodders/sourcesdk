#ifndef IMOTIONEVENT_H
#define IMOTIONEVENT_H

#pragma once

#include "tier0/platform.h"

class IPhysicsBody;

//-----------------------------------------------------------------------------
// The callback of a physics motion controller. A second base of CKeepUpright and
// CTriggerPhysics; CBuoyancyHelper, CConstantForceController, CPhysicsShake and the ragdoll
// conflict fixup of CBaseAnimGraph implement it as well.
//
// Virtual methods only, in the order of the game's table (6 slots on both platforms,
// no destructor). Simulate applies the forces of the controller to a body; the other names
// are named by what the motion controller of the physics does with the slots: each step it
// calls PreSimulate, then Simulate for every awake dynamic body and SimulateInactive for the
// other bodies, then PostSimulate.
//-----------------------------------------------------------------------------
abstract_class IMotionEvent
{
public:
	// Called once a step before the bodies. Empty by default; CTriggerPhysics updates its
	// controller here unless m_bDisabled
	virtual void PreSimulate() = 0;
	// Called once a step after the bodies. Empty by default; the ragdoll conflict fixup
	// overrides it
	virtual void PostSimulate( float flDeltaTime ) = 0;
	// Applies the forces of the controller to the body for one step. The first argument is
	// not read by any implementation
	virtual void Simulate( void *pUnknown, IPhysicsBody *pBody, float flDeltaTime ) = 0;
	// Called for a body that is not an awake dynamic body, with the arguments of Simulate.
	// Empty by default; CBuoyancyHelper updates the buoyancy of each body here
	virtual void SimulateInactive( void *pUnknown, IPhysicsBody *pBody, float flDeltaTime ) = 0;
	// Empty in every implementation; the motion controller forwards one of its slots to it
	virtual void Stub_4() = 0;
	// Asked when the event is set on a motion controller: true runs the simulation in the
	// asynchronous post-tick job of the physics. Returns false by default; CPhysicsShake and the
	// ragdoll conflict fixup return true
	virtual bool ShouldSimulatePostTick() = 0;
};

#endif // IMOTIONEVENT_H
