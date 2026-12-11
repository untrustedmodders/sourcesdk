//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Game statistics of the current session. The game's stats driver
// allocates it and hands it to the engine (IVEngineServer2::SetGamestatsData /
// IVEngineClient2::SetGamestatsData).
//
//=============================================================================//

#ifndef GAMESTATSDATA_H
#define GAMESTATSDATA_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>

class KeyValues;

class CGamestatsData
{
public:
	CGamestatsData() : m_pKVData( NULL ), m_bHaveData( false ) {}

	// "gamestats_<id>" with the platform keys (IsPc, version, srcid, OS, OSType, GraphicsAPI)
	KeyValues *m_pKVData;
	bool m_bHaveData;
};

#endif // GAMESTATSDATA_H
