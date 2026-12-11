#ifndef CSTRIKE15_CS_TEAM_PREVIEW_CHARACTER_POSITION_H
#define CSTRIKE15_CS_TEAM_PREVIEW_CHARACTER_POSITION_H

#pragma once

#include "../baseentity.h"

//-----------------------------------------------------------------------------
// CCSGO_TeamPreviewCharacterPosition adds 2 methods to CBaseEntity: Linux slots 239-240, Windows 238-239.
//-----------------------------------------------------------------------------
template < class TBase = CBaseEntityVTable >
abstract_class CCSGO_TeamPreviewCharacterPositionVTable : public TBase
{
public:
	// Pure: no own implementation. The PreviewCharacterMode of the position: the team select positions return TEAM_SELECT (3), the team intro positions TEAM_INTRO (7), the wingman intro positions WINGMAN_INTRO (8), the rush intro positions RUSH_INTRO (9); the client end of match positions return END_OF_MATCH (4). No caller on the server
	virtual int GetPreviewCharacterMode() = 0;
	// Returns false, the team select positions too; the intro positions (team, wingman, rush) return true. No caller on the server. Named by what it does
	virtual bool IsIntroPosition() = 0;
};

#endif // CSTRIKE15_CS_TEAM_PREVIEW_CHARACTER_POSITION_H
