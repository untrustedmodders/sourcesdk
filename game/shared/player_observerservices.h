#ifndef PLAYER_OBSERVERSERVICES_H
#define PLAYER_OBSERVERSERVICES_H

#pragma once

#include "playerpawn_component.h"
#include "playerslot.h"
#include "mathlib/vector.h"

class CBaseEntity;
class CCommand;
class CTraceFilter;

//-----------------------------------------------------------------------------
// CPlayer_ObserverServices, slots 23-37, on the client 30-54. See
// playerpawn_component.h.
//
// The methods are the observer part of the Source 1 CBasePlayer. The modes are
// ObserverMode_t values, declared as integers so that the header does not tie a
// module to one definition of the enum.
//-----------------------------------------------------------------------------
template < class TBase = CPlayerPawnComponentVTable >
abstract_class CPlayer_ObserverServicesVTable : public TBase
{
public:
	virtual uint32 GetObserverMode() = 0;

	// Clears the target, the mode and the forced mode
	virtual void ResetObserverMode() = 0;
	virtual CBaseEntity *GetObserverTarget() = 0;

	// The target in the in-eye and chase modes, null in the others
	virtual CBaseEntity *GetFollowedObserverTarget() = 0;
	virtual void CalcObserverView( Vector &eyeOrigin, QAngle &eyeAngles, float &fov ) = 0;
	virtual bool SetObserverTarget( CBaseEntity *pTarget ) = 0;
	virtual bool StartObserverMode( uint32 nMode ) = 0;
	virtual void StopObserverMode() = 0;
	virtual bool SetObserverMode( uint32 nMode ) = 0;
	virtual CBaseEntity *FindNextObserverTarget( bool bReverse ) = 0;
	virtual CPlayerSlot GetNextObserverSearchStartPoint( bool bReverse ) = 0;
	virtual bool IsValidObserverTarget( CBaseEntity *pTarget ) = 0;
	virtual void CheckObserverSettings() = 0;
	virtual void ForceObserverMode( uint32 nMode ) = 0;

	// Handles spectate, spec_mode, spec_next, spec_prev, spec_player and spec_goto
	virtual bool ClientCommand( const CCommand &args ) = 0;

#ifdef CLIENT_DLL
	// Client slot 45. Turns a key binding of the local observer into a command: +attack into
	// spec_next, +attack2 into spec_prev, +jump into spec_mode, and returns false for a key it
	// swallows. CCSObserver_ObserverServices also handles +duck, the map overview, lastinv,
	// invprev, invnext and the slot keys.
	virtual bool HandleSpectatorKeyInput( const char *pszCurrentBinding ) = 0;

	// Client slot 46. The change callback of m_iObserverMode: empty in the base class;
	// CCSObserver_ObserverServices compares the observer mode with the one it last saw and
	// starts the observer interpolation when the view goes from in-eye to chase.
	virtual void OnObserverModeChanged() = 0;

	// Client slot 47. The change callback of m_hObserverTarget: fires spec_target_updated
	// (userid, target); CCSObserver_ObserverServices compares the target with the one it last
	// saw and updates the HUD panels of the observed player.
	virtual void OnObserverTargetChanged() = 0;

	// OBSERVER_INTERP_NONE (0) in the base class; CCSObserver_ObserverServices returns
	// m_obsInterpState while it interpolates observer changes
	virtual int GetObserverInterpState() = 0;

	// False in the base class; CCSObserver_ObserverServices: m_obsInterpState is not
	// OBSERVER_INTERP_NONE while it interpolates observer changes
	virtual bool IsInObserverInterpolation() = 0;

	// Client slot 50. The offset of the chase camera above the target: the dead view height of
	// the view vectors when there is no target or it is not a player pawn. Not overridden.
	virtual Vector GetChaseCamViewOffset( CBaseEntity *pTarget ) = 0;

	// Client slot 51. Returns (by value) the trace filter CalcChaseCamView traces the camera
	// with, set up to skip the target entity; CCSObserver_ObserverServices adds a flag to it.
	// Named by what it does
	virtual CTraceFilter GetChaseCamTraceFilter( CBaseEntity *pTarget ) = 0;

	// Client slots 52-54. The views CalcObserverView picks by the observer mode: chase, in-eye,
	// and roaming (also used for the fixed mode). CCSObserver_ObserverServices overrides them;
	// its CalcRoamingView also clears m_obsInterpState.
	virtual void CalcChaseCamView( Vector &eyeOrigin, QAngle &eyeAngles, float &fov ) = 0;
	virtual void CalcInEyeCamView( Vector &eyeOrigin, QAngle &eyeAngles, float &fov ) = 0;
	virtual void CalcRoamingView( Vector &eyeOrigin, QAngle &eyeAngles, float &fov ) = 0;
#endif
};

#endif // PLAYER_OBSERVERSERVICES_H
