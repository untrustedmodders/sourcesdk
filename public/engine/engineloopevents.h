//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Events the engine loop dispatches to the engine services, the client
// and the server each frame (CEventDispatcher payloads).
//
//=============================================================================//

#ifndef ENGINELOOPEVENTS_H
#define ENGINELOOPEVENTS_H
#ifdef _WIN32
#pragma once
#endif

#include <iloopmode.h>
#include <splitscreenslot.h>

#include "schemacompiler/schemaon.h"

//-----------------------------------------------------------------------------
// Application and frame
//-----------------------------------------------------------------------------
schema struct EventAppShutdown_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventAppShutdown_t );

	int m_nDummy0;
};

schema struct EventFrameBoundary_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventFrameBoundary_t );

	float m_flFrameTime;
};

schema struct EventModInitialized_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventModInitialized_t );
};

schema struct EventSplitScreenStateChanged_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventSplitScreenStateChanged_t );
};

schema struct EventProfileStorageAvailable_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventProfileStorageAvailable_t );

	CSplitScreenSlot m_nSplitScreenSlot;
};

schema struct EventSetTime_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventSetTime_t );

	EngineLoopState_t m_LoopState;
	int m_nClientOutputFrames;
	double m_flRealTime;
	double m_flRenderTime;
	double m_flRenderFrameTime;
	double m_flRenderFrameTimeUnbounded;
	double m_flRenderFrameTimeUnscaled;
	double m_flTickRemainder;
};

schema struct EventSimpleLoopFrameUpdate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventSimpleLoopFrameUpdate_t );

	EngineLoopState_t m_LoopState;
	float m_flRealTime;
	float m_flFrameTime;
};

//-----------------------------------------------------------------------------
// Simulation ticks. The members of EventSimulate_t are initialised, which makes
// it a non-POD base: the derived events start in its tail padding on Itanium
// (the first derived member at 44 on Linux, at 48 on Windows).
//-----------------------------------------------------------------------------
schema struct EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventSimulate_t );

	EngineLoopState_t m_LoopState;
	bool m_bFirstTick = false;
	bool m_bLastTick = false;
};

schema struct EventAdvanceTick_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventAdvanceTick_t );

	int m_nCurrentTick;
	int m_nCurrentTickThisFrame;
	int m_nTotalTicksThisFrame;
	int m_nTotalTicks;
};

schema struct EventPostAdvanceTick_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventPostAdvanceTick_t );

	int m_nCurrentTick;
	int m_nCurrentTickThisFrame;
	int m_nTotalTicksThisFrame;
	int m_nTotalTicks;
};

//-----------------------------------------------------------------------------
// Server loop
//-----------------------------------------------------------------------------
schema struct EventServerPollNetworking_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerPollNetworking_t );
};

schema struct EventServerProcessNetworking_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerProcessNetworking_t );
};

schema struct EventServerBeginSimulate_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerBeginSimulate_t );
};

schema struct EventServerAdvanceTick_t : public EventAdvanceTick_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerAdvanceTick_t );
};

schema struct EventServerPostAdvanceTick_t : public EventPostAdvanceTick_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerPostAdvanceTick_t );

	bool m_bLastTickBeforeClientUpdate;
};

schema struct EventServerEndSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerEndSimulate_t );

	bool m_bLastTick;
};

schema struct EventServerPostSimulate_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerPostSimulate_t );

	bool m_bLastTickBeforeClientUpdate;
};

schema struct EventServerBeginAsyncPostTickWork_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerBeginAsyncPostTickWork_t );

	bool m_bIsOncePerFrameAsyncWorkPhase;
};

schema struct EventServerEndAsyncPostTickWork_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventServerEndAsyncPostTickWork_t );
};

//-----------------------------------------------------------------------------
// Client loop
//-----------------------------------------------------------------------------
schema struct EventClientPollNetworking_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPollNetworking_t );

	int m_nTickCount;
	int m_nTotalTicks;
};

schema struct EventClientProcessNetworking_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientProcessNetworking_t );

	int m_nTickCount;
};

schema struct EventClientPollInput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPollInput_t );

	EngineLoopState_t m_LoopState;
	float m_flRealTime;
};

schema struct EventClientProcessInput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientProcessInput_t );

	EngineLoopState_t m_LoopState;
	float m_flRealTime;
	float m_flTickInterval;
	double m_flTickStartTime;
};

schema struct EventClientProcessGameInput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientProcessGameInput_t );

	EngineLoopState_t m_LoopState;
	float m_flRealTime;
	float m_flFrameTime;
};

schema struct EventClientPreSimulate_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPreSimulate_t );
};

schema struct EventClientSimulate_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientSimulate_t );
};

schema struct EventClientPostSimulate_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPostSimulate_t );
};

schema struct EventClientPauseSimulate_t : public EventSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPauseSimulate_t );
};

schema struct EventClientAdvanceTick_t : public EventAdvanceTick_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientAdvanceTick_t );
};

schema struct EventClientPostAdvanceTick_t : public EventPostAdvanceTick_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPostAdvanceTick_t );
};

schema struct EventClientFrameSimulate_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientFrameSimulate_t );

	EngineLoopState_t m_LoopState;
	float m_flRealTime;
	float m_flFrameTime;
	bool m_bScheduleSendTickPacket;
};

schema struct EventClientAdvanceNonRenderedFrame_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientAdvanceNonRenderedFrame_t );
};

schema struct EventClientPreOutput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPreOutput_t );

	EngineLoopState_t m_LoopState;
	double m_flRenderTime;
	double m_flRenderFrameTime;
	double m_flRenderFrameTimeUnbounded;
	float m_flRealTime;
	bool m_bRenderOnly;
};

schema struct EventClientPreOutputParallelWithServer_t : public EventClientPreOutput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPreOutputParallelWithServer_t );
};

schema struct EventClientOutput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientOutput_t );

	EngineLoopState_t m_LoopState;
	float m_flRenderTime;
	float m_flRealTime;
	float m_flRenderFrameTimeUnbounded;
	bool m_bRenderOnly;
};

schema struct EventClientPostOutput_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientPostOutput_t );

	EngineLoopState_t m_LoopState;
	double m_flRenderTime;
	float m_flRenderFrameTime;
	float m_flRenderFrameTimeUnbounded;
	bool m_bRenderOnly;
};

schema struct EventClientSceneSystemThreadStateChange_t
{
	DECLARE_SCHEMA_DATA_CLASS( EventClientSceneSystemThreadStateChange_t );

	bool m_bThreadsActive;
};

#include "schemacompiler/schemaoff.h"

#endif // ENGINELOOPEVENTS_H
