#ifndef CSTRIKE15_CS_GAMEMODERULES_H
#define CSTRIKE15_CS_GAMEMODERULES_H

#pragma once

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"

class CBaseEntity;
class CCSPlayerController;
class CCSPlayerPawn;
class CNetworkSerializerClassInfo;
struct CTakeDamageResult;

//-----------------------------------------------------------------------------
// Virtual table of CCSGameModeRules, the per-mode part of the game rules
// (CCSGameRules::m_pGameModeRules), and of the modes derived from it: CCSGameModeRules_Noop,
// CCSGameModeRules_Deathmatch and CCSGameModeRules_ArmsRace, which only override. The class
// carries a VTable suffix and declares virtual methods only: the game classes of these names
// are schema classes, so a module declares its own class with the members it needs and
// derives it from this one.
//
// The slot number in the Stub_ name is the Windows index; on Linux the destructor takes two
// slots, so every slot after it is one further.
//-----------------------------------------------------------------------------
abstract_class CCSGameModeRulesVTable
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const = 0;

	virtual ~CCSGameModeRulesVTable() = 0;

	// True in the base and in the deathmatch and arms race modes, false in CCSGameModeRules_Noop.
	// While it is true the game rules skip their own needed-players and round-end checks. Named by
	// what it does
	virtual bool IsActive() = 0;
	// Empty in the base. Deathmatch and arms race: the per-frame logic that ends the warmup
	// and restarts the round or the match. CCSGameRules::Think calls it. Named by its caller
	virtual void Think() = 0;
	// Empty in the base. Deathmatch and arms race: every human player goes back to the unassigned
	// team, the bots are kicked, then the match and the round are reset (arms race also resets its
	// leader). The end-of-match code calls it when the level does not change and IsActive is true.
	// Named by what it does
	virtual void RestartMatch() = 0;
	// Empty in every mode
	virtual void Stub_6() = 0;
	// Empty in the base. Deathmatch clears its per-player kill counters and the bonus weapon (time,
	// length, weapon name); arms race sets its leader members to -1. Named by what it does
	virtual void ResetModeState() = 0;
	// Empty in the base. CCSPlayerController::ChangeTeam calls it before the team changes, with the
	// old and the new team. Deathmatch and arms race start the warmup or the game restart when the
	// first human player joins a team; arms race also sets m_GunGameImmunityColor of the pawn by
	// the new team. Named by its caller
	virtual void OnPlayerChangeTeam( CCSPlayerController *pController, int iOldTeam, int iNewTeam ) = 0;
	// Empty in the base and in deathmatch. CCSPlayerPawn::SetOrResetInitialState calls it last;
	// arms race gives the pawn the weapon of its level and a taser. Named by its caller
	virtual void OnSetOrResetInitialState( CCSPlayerPawn *pPawn ) = 0;
	// Empty in the base. A player pawn died: deathmatch counts the kills of the attacker, hands out
	// a health shot every few kills and adds the points of the weapon and of the bonus weapon;
	// arms race advances the killer through the weapon sequence and announces the level. Named by
	// what it does
	virtual void PlayerKilled( CBaseEntity *pVictim, const CTakeDamageResult &result ) = 0;
};

#endif // CSTRIKE15_CS_GAMEMODERULES_H
