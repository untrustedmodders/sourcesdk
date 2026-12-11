//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Audio streams of the sound system: microphone capture (IAudioInputStream) and
//			sample streams the caller feeds (IAudioOutputStream)
//
//===========================================================================//

#ifndef IAUDIOSTREAM_H
#define IAUDIOSTREAM_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/refcount.h"

#include <functional>

class IAudioInputStream;


//-----------------------------------------------------------------------------
// Parameters of ISoundSystem::CreateInputStream. The stream takes the callback over (the caller's
// copy is left empty).
//-----------------------------------------------------------------------------
struct AudioInputStreamParams_t
{
	// Sample rate of the captured stream; it is always mono 32-bit float
	int m_nSampleRate;

	// Capture device to open; 0xFFFFFFFE is the default recording device of the platform
	uint32 m_nDeviceId;

	// Called on the audio thread when captured data arrives, with the stream and the number of new samples
	std::function< void( IAudioInputStream *, int ) > m_DataCallback;
};


//-----------------------------------------------------------------------------
// Microphone capture stream (CAudioInputStream). Samples are mono 32-bit float.
//-----------------------------------------------------------------------------
abstract_class IAudioInputStream
{
public:
	virtual ~IAudioInputStream() {}

	// Copies up to nSamples captured samples into pSamples and returns how many were copied.
	// nToneIndex selects the phase of the test tone that replaces the microphone when the debug
	// convar for it is set.
	virtual int ReadAudioData( float *pSamples, int nSamples, uint32 nToneIndex ) = 0;

	// Captured samples waiting to be read
	virtual int AvailableSampleCount() = 0;

	// Buffer size of the capture device, in sample frames
	virtual int DeviceBufferSampleCount() = 0;

	// Closes the device stream and drops the data callback
	virtual void Close() = 0;
	virtual bool IsOpen() = 0;

	// Starts the capture ("Opened Audio Input Device: ...")
	virtual void Start() = 0;
};


//-----------------------------------------------------------------------------
// Stream of 16-bit samples the caller writes and the mixer plays (CAudioOutputStream; the stream
// attached to a sound event for ISoundSystem::CreateAttachedOutputStream implements it too).
//-----------------------------------------------------------------------------
abstract_class IAudioOutputStream
{
public:
	virtual ~IAudioOutputStream() {}

	// nSamples sample frames of nChannels interleaved channels; data is dropped when nChannels is not
	// the channel count of the stream
	virtual void WriteAudioData( const int16 *pSamples, uint32 nSamples, uint32 nChannels ) = 0;
	virtual void SetVolume( float flVolume ) = 0;

	// Sample frames queued and not played yet
	virtual uint32 QueuedSampleCount() = 0;
	virtual uint32 MaxWriteSampleCount() = 0;
	virtual uint32 LatencySamplesCount() = 0;

	virtual void Pause() = 0;
	virtual void Resume() = 0;

	// The sound event the stream is attached to: false (and 0) for a plain output stream
	virtual bool GetAttachedSoundEventGuid( uint32 *pSoundEventGuid ) = 0;
};


//-----------------------------------------------------------------------------
// Sink of PCM sample data in a set format
//-----------------------------------------------------------------------------
abstract_class IAudioStreamRecorder
{
public:
	virtual ~IAudioStreamRecorder() {}

	// Writes nBytes of samples (rounded down to whole samples) in the format set by SetFormat
	virtual void WriteAudioData( const void *pData, uint64 nBytes ) = 0;
	virtual void SetFormat( int nChannels, int nBitsPerSample, int nSampleRate ) = 0;
};


//-----------------------------------------------------------------------------
// Writes the recorded samples to a .wav file (ISoundSystem::CreateWaveTmpFileWriter and
// CreateWaveMicrophoneWriter). The format is 2 channels, 16 bits, 44100 Hz until SetFormat.
//-----------------------------------------------------------------------------
abstract_class IAudioWAVRecorder : public IAudioStreamRecorder, public IRefCounted
{
public:
	// Closes the open file, if any, and creates pFileName with the extension replaced by .wav under
	// DEFAULT_WRITE_PATH
	virtual void OpenFile( const char *pFileName ) = 0;
};


#endif // IAUDIOSTREAM_H
