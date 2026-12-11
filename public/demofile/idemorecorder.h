//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Demo recorders of the engine (IVEngineClient2::GetDemoRecorder, INetChannel::SetDemoRecorder)
//
//=============================================================================//

#ifndef IDEMORECORDER_H
#define IDEMORECORDER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

class CNetMessage;
class CDemoFile;
class CGameInfo;
class IDemoMessage;

//-----------------------------------------------------------------------------
// The part of a demo recorder the network channel calls while it parses and processes a packet
//-----------------------------------------------------------------------------
abstract_class IDemoRecorderBase
{
public:
	// Writes the parsed net message into the packet being recorded; returns true
	virtual bool ParseMessage( const CNetMessage *pMessage ) = 0;
	// A packet of nBits bits starts being parsed
	virtual void ParsingStarted( int nBits ) = 0;
	virtual void ParsingCompleted() = 0;
	// Stores the recorded packet (skipped when its payload is empty)
	virtual void ProcessingCompleted() = 0;
};

//-----------------------------------------------------------------------------
// Methods whose comment says "named by what it does" are named after their code.
//-----------------------------------------------------------------------------
abstract_class IDemoRecorder : public IDemoRecorderBase
{
public:
	virtual CDemoFile *GetDemoFile() = 0;
	virtual const CDemoFile *GetDemoFile() const = 0;
	// Current tick minus the tick the recording started at
	virtual int GetRecordingTick() = 0;
	virtual void StartRecording( const char *pszFileName ) = 0;
	// Writes the demo header on the first call while recording
	virtual void SetSignonState( int nSignonState ) = 0;
	virtual bool IsRecording() = 0;
	virtual void StopRecording( const CGameInfo *pGameInfo ) = 0;
	// Writes a DEM_ConsoleCmd message
	virtual void RecordCommand( const char *pszCommand ) = 0;
	// Empty in this build
	virtual void RecordUserInput( int nCommandNumber ) = 0;
	// Named by what it does: writes the networked class list (count, then the classes) as DEM_SendTables / DEM_ClassInfo
	virtual void RecordServerClasses( const void *pClasses ) = 0;
	virtual void RecordStringTables() = 0;
	// Named by what it does: writes pMessage as DEM_AnimationData
	virtual void RecordAnimationData( IDemoMessage *pMessage ) = 0;
	virtual void RecordCustomData( int nCallbackIndex, const void *pData, size_t nDataLength ) = 0;
	// Named by what they do: the first raises a flag, the second clears it again and flushes the demo file when
	// a recording is running
	virtual void SetDemoFileFlushPending() = 0;
	virtual void FlushDemoFile() = 0;
	// Finalizes the demo file when the process crashes while recording
	virtual void OnCrashed() = 0;

	virtual ~IDemoRecorder() {}
};

//-----------------------------------------------------------------------------
// Receives demo messages built outside the recorder (the client gets it with ISource2Client::OnDemoRecordStart)
//-----------------------------------------------------------------------------
abstract_class IDemoMessageSink
{
public:
	// Named by what it does: writes the message at the current recording tick (queues it while no file is open);
	// the sink owns and deletes pMessage
	virtual void WriteDemoMessage( IDemoMessage *pMessage ) = 0;
};

#endif // IDEMORECORDER_H
