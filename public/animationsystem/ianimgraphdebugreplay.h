//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Recording and playback of animgraph frames for the animgraph debugger
//
//===========================================================================//

#ifndef IANIMGRAPHDEBUGREPLAY_H
#define IANIMGRAPHDEBUGREPLAY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/refcount.h"
#include "tier0/smartptr.h"
#include "tier0/receipt.h"
#include "tier0/utlstring.h"
#include "mathlib/transform.h"

class IAnimReplayListener;

//-----------------------------------------------------------------------------
// A replay is a ring of recorded frames ( at most GetMaxFrameCount() ) and a state: idle,
// recording or playing. IAnimationSystem::CreateAnimGraphReplay and LoadAnimGraphReplayFromFile
// create it.
//-----------------------------------------------------------------------------
abstract_class IAnimGraphDebugReplay : public CMutableRefCounted< CMutableRefCountBase< CRefMT > >
{
public:
	virtual ~IAnimGraphDebugReplay() {}

	// The listener stays registered while the caller holds the receipt
	virtual CSmartPtr< CReceipt > AddListener( IAnimReplayListener *pListener ) = 0;

	// Named by what they do: the name of the animgraph the replay was recorded from
	virtual const CUtlString &GetAnimGraphName() const = 0;
	virtual void SetAnimGraphName( const CUtlString &name ) = 0;

	virtual bool IsRecording() const = 0;
	virtual void StartRecording() = 0;
	// Stops recording and playback alike
	virtual void StopRecording() = 0;

	// Transform of the current frame; identity when there is no current frame
	virtual CTransform GetFrameLocalToWorldTransform() const = 0;
	virtual void SetFrameLocalToWorldTransform( const CTransform &transform ) = 0;

	virtual int GetMaxFrameCount() const = 0;
	// Drops the recorded frames and stops recording or playback
	virtual void SetMaxFrameCount( int nMaxFrameCount ) = 0;

	virtual bool IsPlaying() const = 0;
	virtual void StartPlayback() = 0;
	virtual void StopPlayback() = 0;
	virtual bool IsPlaybackPaused() const = 0;
	virtual void SetPlaybackPaused( bool bPaused ) = 0;
	virtual void ReRunFrame() = 0;

	virtual int GetFrameCount() const = 0;
	virtual int GetCurrentFrame() const = 0;
	virtual void SetCurrentFrame( int nFrame ) = 0;
	virtual float GetFrameTime( int nFrame ) const = 0;
	// Time between the first and the last recorded frame
	virtual float GetDuration() const = 0;
};

#endif // IANIMGRAPHDEBUGREPLAY_H
