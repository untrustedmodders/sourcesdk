//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Output device of the sound system mixer (one implementation per output back end)
//
//===========================================================================//

#ifndef IAUDIODEVICE_H
#define IAUDIODEVICE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/threadtools.h"

class CAudioMixBuffer;


//-----------------------------------------------------------------------------
// Returned by IAudioDevice2::GetDeviceSelection. Named by what it holds: the device the back end
// picked when it opened and the speaker configuration asked for in the device parameters.
//-----------------------------------------------------------------------------
struct AudioDeviceSelection_t
{
	// Name of the picked output device; NULL for devices without a device list
	const wchar_t *m_pDeviceName;

	// Requested speaker configuration, -1 for the default of the device
	int m_nSpeakerConfiguration;
};


//-----------------------------------------------------------------------------
// Returned by IAudioDevice2::GetBufferTiming. Named by what it holds: two times kept by the back end
// (zero when it keeps none) and the length of one mix buffer in seconds (512 samples at 44.1 kHz).
//-----------------------------------------------------------------------------
struct AudioDeviceBufferTiming_t
{
	float m_flLastOutputTime;
	float m_flOutputDelay;
	float m_flBufferDuration;
};


//-----------------------------------------------------------------------------
// Output device the mixer writes to (IAudioDevice2 of ISoundSystem::CreateDefaultDevice /
// CreateNullDevice)
//-----------------------------------------------------------------------------
abstract_class IAudioDevice2
{
public:
	virtual ~IAudioDevice2() {}

	// Queues one mix buffer per channel
	virtual void OutputBuffer( int nMixChannelCount, CAudioMixBuffer *pChannelArray ) = 0;
	virtual void Shutdown() = 0;

	// Returns how many mix buffers the device can take now; writes the number still queued
	virtual int EmptyBufferCount( int *pQueuedBufferCount ) = 0;
	// Drops the queued output
	virtual void CancelOutput() = 0;
	// Sleeps until the queued output has played
	virtual void WaitForComplete() = 0;
	virtual void MuteDevice( bool bMute ) = 0;

	virtual const wchar_t *GetDeviceID() const = 0;
	// Named by what it returns: the picked device and the requested speaker configuration
	virtual AudioDeviceSelection_t GetDeviceSelection() const = 0;
	virtual void OutputDebugInfo() const = 0;

	// Named by what it does: true when the device was opened with a mix callback that its back end
	// calls for data
	virtual bool HasMixCallback() const = 0;
	// Named by what it does: peak of the last output in dB, -90 for silence
	virtual float GetOutputPeakDB() const = 0;
	// Named by what it returns
	virtual AudioDeviceBufferTiming_t GetBufferTiming() const = 0;

	const char *Name() const { return m_pName; }
	int ChannelCount() const { return m_nChannels; }
	int BitsPerSample() const { return m_nSampleBits; }
	int SampleRate() const { return m_nSampleRate; }
	bool IsActive() const { return m_bIsActive; }
	bool IsCaptureDevice() const { return m_bIsCaptureDevice; }

protected:
	// Named by what it does: set by the back end's data callback (and by ISoundSystem::QueueRestart)
	// to wake the thread that feeds the device
	CThreadEvent m_BufferEvent;

	const char *m_pName;

	// Named by what it holds: the speaker configuration the device was opened with (-1 when unknown)
	int m_nSpeakerConfiguration;
	uint16 m_nChannels;
	uint16 m_nSampleBits;
	int m_nSampleRate;
	bool m_bIsActive;
	bool m_bIsCaptureDevice;
};


#endif // IAUDIODEVICE_H
