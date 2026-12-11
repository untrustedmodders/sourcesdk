//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Parameters and results of the game's save / restore entry points
// (ISource2Server::SaveGame, ISource2Server::GetLevelsFromSaveFile).
//
//=============================================================================//

#ifndef ENGINE_SAVEGAME_H
#define ENGINE_SAVEGAME_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/utlstring.h>
#include <mathlib/mathlib.h>

// Returned by ISource2Server::SaveGame; enumerators named by what the game does
enum SaveGameResult_t : int
{
	SAVEGAME_RESULT_OK = 0,
	// No save system, or it failed to write the save
	SAVEGAME_RESULT_FAILED = 1,
	// The world or the entity system is not in a state that can be saved
	SAVEGAME_RESULT_NOT_READY = 2,
	// The save was queued to run asynchronously; see ISource2Server::IsAsyncSaveInProgress / FinishAsyncSave
	SAVEGAME_RESULT_ASYNC = 3,
};

// Passed by reference to ISource2Server::SaveGame; the save system keeps a copy while it saves.
// Field names are named by what the engine puts in them and what the save system does with them.
struct SaveGameParams_t
{
	SaveGameParams_t() : m_nSaveType( 0 ), m_bFinishWritesWhenDone( false ), m_bSetLastSaveFile( true ) {}

	// 0 for a regular save, 4 for the save the engine makes on a level transition;
	// 2 and 3 may run asynchronously when the game allows it
	uint8 m_nSaveType;
	CUtlString m_sSaveName;
	// Written into the comment of the save's game header
	CUtlString m_sComment;
	// The save system resolves it from m_sSaveName when no transition level is set
	CUtlString m_sSaveFileName;
	// Level transition: the level being loaded, the level being left (a transition save makes no .sav file) and the landmark
	CUtlString m_sNextLevelName;
	CUtlString m_sTransitionFromLevelName;
	CUtlString m_sLandmarkName;
	// When set, the save system finishes its queued file writes once the save is finalized
	bool m_bFinishWritesWhenDone;
	// When set (the default), the save becomes the "last save file" the game reloads from
	bool m_bSetLastSaveFile;
};

// One spawn group (level) read back from a save file, filled by ISource2Server::GetLevelsFromSaveFile
class CCreateGameServerLoadInfo
{
public:
	matrix3x4a_t m_vecWorldOrigin;
	CUtlString m_SpawnGroupName;
	CUtlString m_SpawnGroupFilterName;
	// Base file name of the spawn group's entity file inside the save
	CUtlString m_SpawnGroupSaveFileName;
	CUtlString m_EntityLumpName;
	// Set for every spawn group read from a save file
	bool m_bStreamEntitiesFromSaveFile;
	bool m_bIsClientSideSpawnGroup;
	bool m_bSuppressAllEntities;
};

#endif // ENGINE_SAVEGAME_H
