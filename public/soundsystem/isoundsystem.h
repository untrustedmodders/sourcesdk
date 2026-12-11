//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose:
//
//===========================================================================//

#ifndef ISOUNDSYSTEM_H
#define ISOUNDSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "soundsystem/isoundopsystem.h"
#include "tier0/utlstringtoken.h"
#include "mathlib/vector.h"


//-----------------------------------------------------------------------------
// Forward declarations
//-----------------------------------------------------------------------------
class IAudioDevice;
class CAudioSource;
class CAudioMixer;
class IAudioDevice2;
class IAudioInputStream;
class IAudioOutputStream;
class IAudioWAVRecorder;
class CAudioProcessor;
class CAudioState;
class CAudioDecoderStretch;
class CSfxTable;
class CSoundViewerState;
class CVoiceTraceKV3;
class CUtlBuffer;
class CBufferString;
class CUtlString;
struct StartSoundParams_t;
struct AudioInputStreamParams_t;


//-----------------------------------------------------------------------------
// Sound handle
//-----------------------------------------------------------------------------
typedef unsigned short AudioSourceHandle_t;
enum
{
	AUDIOSOURCEHANDLE_INVALID = (AudioSourceHandle_t)~0
};


//-----------------------------------------------------------------------------
// Flags for FindAudioSource
//-----------------------------------------------------------------------------
enum FindAudioSourceFlags_t
{
	FINDAUDIOSOURCE_NODELAY = 0x1,
	FINDAUDIOSOURCE_PREFETCH = 0x2,
	FINDAUDIOSOURCE_PLAYONCE = 0x4,
};


//-----------------------------------------------------------------------------
// Guid of a voice started by ISoundSystem::StartSound (typesafe integer in the game)
//-----------------------------------------------------------------------------
class SoundGuid_t
{
public:
	SoundGuid_t() : m_Value( 0 ) {}
	explicit SoundGuid_t( uint32 nValue ) : m_Value( nValue ) {}

	uint32 m_Value;
};


//-----------------------------------------------------------------------------
// Memory priority of the voice's mix buffers
//-----------------------------------------------------------------------------
enum VMIX_MEMTYPE : uint8
{
	VMIX_MEM_PRIORITY_NORMAL = 0,
	VMIX_MEM_PRIORITY_HIGH = 10,
};

//-----------------------------------------------------------------------------
// Layer a voice plays on; a layer picks the mix graph and is paused or stopped as a whole
//-----------------------------------------------------------------------------
enum sound_voice_layer_t : uint8
{
	VOICE_LAYER_GAME = 0,
	VOICE_LAYER_UI,
	VOICE_LAYER_TOOL,
	VOICE_LAYER_ASYNC_LOAD,
	VOICE_LAYER_VOIP,
	NUM_VOICE_LAYERS,

	VOICE_LAYER_NONE = 254,
	VOICE_LAYER_ALL = 255,
};

//-----------------------------------------------------------------------------
// Channel of the source a voice plays
//-----------------------------------------------------------------------------
enum vaudio_channel_index_t : uint8
{
	VAUDIO_CHANNEL_0 = 0,
	VAUDIO_CHANNEL_1,
	VAUDIO_CHANNEL_2,
	VAUDIO_CHANNEL_3,

	VAUDIO_CHANNELS_ALL = 255,
};

//-----------------------------------------------------------------------------
// Owner of a voice, kept with the voice. Named by what the sound system does with it:
// sound event voices count against the voice limit, a fade out turns any voice into a direct one.
//-----------------------------------------------------------------------------
enum StartSoundOwner_t : uint8
{
	START_SOUND_OWNER_DIRECT = 0,		// tool, preview or sound operator voices
	START_SOUND_OWNER_MIX_GRAPH,		// the base mix graphs the sound system starts itself
	START_SOUND_OWNER_SOUND_EVENT,		// voices of sound events
};

//-----------------------------------------------------------------------------
// Parameters of ISoundSystem::StartSound (104 bytes)
//-----------------------------------------------------------------------------
struct StartSoundParams_t
{
	StartSoundParams_t() :
		origin( 0.0f, 0.0f, 0.0f ),
		pSfx( NULL ),
		m_nSource( -1 ),
		fvol( 1.0f ),
		delay( 0.0f ),
		m_nStartSample( 0 ),
		m_flFadeTime( 0.0f ),
		pitch( 100 ),
		m_nTargetVoiceGUID( 0 ),
		m_nSoundEventGUID( 0 ),
		m_nSoundEventName( -1 ),
		m_nTrackIndex( 0 ),
		m_nMemType( VMIX_MEM_PRIORITY_NORMAL ),
		m_nLayer( VOICE_LAYER_GAME ),
		m_nChannelSelect( VAUDIO_CHANNELS_ALL ),
		entchannel( 0 ),
		m_nOwner( START_SOUND_OWNER_DIRECT ),
		m_bForceToTrack( false ),
		m_bFadeIn( false ),
		m_bIsToolVoice( false ),
		m_bShouldPause( false ),
		m_bContainerFlag( false ),
		m_bVoiceFlag3( false ),
		m_bScaleActiveSpeakersOnly( false )
	{
		for ( int i = 0; i < 8; ++i )
			m_flInitSpeakerVolumes[ i ] = 1.0f;
	}

	Vector origin;
	CSfxTable *pSfx;
	// Source index of the voice, -1 for none
	int m_nSource;
	float fvol;
	// Seconds to wait before the voice starts
	float delay;
	int m_nStartSample;
	float m_flFadeTime;
	// Percent, 100 plays at the recorded pitch
	int pitch;
	// Guid to give the voice; 0 makes the sound system generate one
	SoundGuid_t m_nQueuedGUID;
	// Named by what it does: voice (mix graph) to play into; 0 picks the graph of m_nLayer
	SoundGuid_t m_nTargetVoiceGUID;
	// Named by what it does: sound event that owns the voice; the sound system finds the voices of
	// an event by it
	SoundEventGuid_t m_nSoundEventGUID;
	// Named by what it does: symbol of the sound event name, shown in the voice list; -1 starts the
	// voice spatialized at once
	int m_nSoundEventName;
	// Mix track of the voice
	uint16 m_nTrackIndex;
	VMIX_MEMTYPE m_nMemType;
	sound_voice_layer_t m_nLayer;
	vaudio_channel_index_t m_nChannelSelect;
	// Entity channel, CHAN_* of soundsystem/soundflags.h
	int8 entchannel;
	StartSoundOwner_t m_nOwner;

	bool m_bForceToTrack : 1;
	bool m_bFadeIn : 1;
	// Plays on VOICE_LAYER_TOOL whatever m_nLayer says
	bool m_bIsToolVoice : 1;
	bool m_bShouldPause : 1;
	// Named by what sets it: the sound operator stack sets it when its container parameter is above zero
	bool m_bContainerFlag : 1;
	// Named by what it does: copied into bit 3 of the voice flags
	bool m_bVoiceFlag3 : 1;
	// Named by what it does: the spatialization gain goes only to speakers whose volume is not zero
	bool m_bScaleActiveSpeakersOnly : 1;

	// Starting volume of each speaker, 0 to 1
	float m_flInitSpeakerVolumes[ 8 ];
};

// Reference-counted pointer the game returns by value (one pointer)
struct AudioObjectRef_t
{
	~AudioObjectRef_t() {}

	void *m_pObject;
};

// Reference to a voice container parameter table; a std::shared_ptr in the game (pointer + control block)
struct VoiceContainerParamTableRef_t
{
	~VoiceContainerParamTableRef_t() {}

	void *m_pTable;
	void *m_pRefCount;
};


//-----------------------------------------------------------------------------
// Low level sound system (soundsystem.dll, CSoundSystem). Names from s&box DWARF where the slot is
// there, otherwise named by what the CS2 code does (see re-workspace/vtables/data/proposals/sound_sdk.md).
// "Current voice" functions work on the voice the sound thread is processing (operators call them).
//-----------------------------------------------------------------------------
#define SOUNDSYSTEM_INTERFACE_VERSION "SoundSystem001"

abstract_class ISoundSystem : public IAppSystem
{
public:
	virtual IAudioDevice2 *CreateDefaultDevice() = 0;
	virtual void DestroyDevice( IAudioDevice2 *pDevice ) = 0;
	// Builds a CVMixPresetDSPProcessorDesc and creates its processor
	virtual CAudioProcessor *CreatePresetDSPProcessor( const char *pPresetName, int nPreset, float flMix, int nChannels, int nReserved, bool bStereo ) = 0;
	virtual IAudioDevice2 *CreateNullDevice() = 0;
	// Microphone capture stream (voice chat)
	virtual IAudioInputStream *CreateInputStream( const AudioInputStreamParams_t &params ) = 0;
	virtual void DestroyInputStream( IAudioInputStream *pStream ) = 0;
	virtual IAudioOutputStream *CreateOutputStream( int nSampleRate, int nChannels ) = 0;
	// Output stream fed by the caller (sounds/__attached_output_stream_wrapper_N.vsnd); used by the Panorama movie player
	virtual IAudioOutputStream *CreateAttachedOutputStream( uint32 nSoundEventGuid, int nReserved, int nSampleRate, int nChannels, int nBitsPerSample ) = 0;
	virtual void DestroyOutputStream( IAudioOutputStream *pStream ) = 0;
	virtual void InitSoundSystem( void *hWindow, void *pInitContext ) = 0;
	virtual bool IsSoundEnabled() = 0;
	virtual void Update( const CAudioState *pState, bool bUpdateMixer ) = 0;
	virtual void StopAllSounds() = 0;
	// Stops all sounds and every sound event instance
	virtual void ClearBuffer() = 0;
	virtual SoundGuid_t StartSound( StartSoundParams_t &params ) = 0;
	virtual void StopSound( SoundGuid_t guid ) = 0;
	// Named by what it does: keeps a time for nChannel (0 or 1) for a number of mix samples
	virtual void SetMixHoldTime( double flTime, int nChannel ) = 0;
	virtual void ClearMixHoldTime( int nChannel ) = 0;
	// Position of the voice in seconds (sample position / rate / pitch)
	virtual float GetSoundElapsedTime( SoundGuid_t guid ) = 0;
	// The overload without arguments sits here on Windows only (MSVC groups overloads)
	virtual bool IsSoundStillPlaying( SoundGuid_t guid ) = 0;
	virtual void SetSoundVolume( SoundGuid_t guid, float flVolume ) = 0;
	virtual int GetSoundSampleCount( SoundGuid_t guid ) = 0;
	// Returns NULL on failure; used by the play command
	virtual CSfxTable *PrecacheSound( const char *pVSndName, bool bLoad ) = 0;
	// Sound event preloading: the CSoundEvent overload is first on Linux, MSVC reverses overloads
	virtual void PreloadSoundEvent( CSoundEvent *pSoundEvent, uint16 nPreloadCount ) = 0;
	virtual void PreloadSoundEvent( const char *pSoundEventName, uint16 nPreloadCount ) = 0;
	// Sets the preload count of the sound event and loads or releases its vsnds
	virtual void UpdateSoundEventPreload( CSoundEvent *pSoundEvent, uint16 nPreloadCount ) = 0;
	virtual void UpdateSoundEventPreload( const char *pSoundEventName, uint16 nPreloadCount ) = 0;
	virtual float GetOutputLatency( bool bIncludeDevice ) = 0;
	// "Setting Mixer %s: MixGroup %s: %s : %f" on the active mixer
	virtual void SetMixGroupLevel( const char *pMixGroupName, float flLevel ) = 0;
	// Returns -1 for an unknown mixer
	virtual int GetMixLayerIndex( const char *pLayerName ) = 0;
	virtual void SetMixLayerLevel( int nLayer, float flLevel ) = 0;
	// Named by what it does: a float of the sound system read back by GetOutputGain
	virtual void SetOutputGain( float flGain ) = 0;
	virtual float GetOutputGain() = 0;
	// Destroys the device and creates the default one again
	virtual void RestartDevice( const char *pDeviceId, bool bForce ) = 0;
	// Returns a new CWaveTmpFileWriter; used by movie recording
	virtual IAudioWAVRecorder *CreateWaveTmpFileWriter() = 0;
	virtual bool IsNullDevice() = 0;
	virtual IAudioWAVRecorder *CreateWaveMicrophoneWriter( const char *pFileName ) = 0;
	// Voice container parameters of the current voice, by parameter token
	virtual void FindCurrentVoiceFloatParam( uint32 nParamToken ) = 0;
	virtual bool HasCurrentVoiceFloatParam( uint32 nParamToken ) = 0;
	virtual bool ClearCurrentVoiceResourceParam( uint32 nParamToken ) = 0;
	virtual bool ClearCurrentVoiceEventParam( uint32 nParamToken ) = 0;
	virtual bool HasCurrentVoiceEnumParam( uint32 nParamToken ) = 0;
	virtual bool SetCurrentVoiceParam( uint32 nParamToken, void *pValue, bool bForce ) = 0;
	virtual bool IsCurrentVoiceEventParamSet( uint32 nParamToken ) = 0;
	virtual bool SetCurrentVoiceIntParam( uint32 nParamToken, uint32 nValue ) = 0;
	virtual int64 GetCurrentVoiceIntParam( uint32 nParamToken ) = 0;
	virtual double GetCurrentVoiceFloatParam( uint32 nParamToken ) = 0;
	virtual double GetVoiceParamValue( uint32 nParamToken ) = 0;
	// DSP preset list (entries of the DSP type manager)
	virtual int GetDSPPresetId( int nIndex ) = 0;
	virtual CUtlString GetDSPPresetName( int nIndex ) = 0;
	virtual int GetDSPPresetCount() = 0;
	virtual bool SetCurrentVoiceResourceParam( uint32 nParamToken, void **ppResource, bool bForce ) = 0;
	// Names of the loaded mix graphs, without __toolspreview__
	virtual void GetMixGraphNames( CUtlVector< CUtlString > &names ) = 0;
	virtual CUtlStringToken GetActiveMixGraph() = 0;
	virtual void GetActiveSounds( CUtlVector< void * > &sounds ) = 0;
	// Voice chat streams (core.voip), keyed by the 64-bit id of the speaker
	virtual bool UpdateVoiceStream( uint64 nStreamId, uint32 nSoundEventGuid, void *pParams ) = 0;
	virtual void WriteVoiceStreamData( uint64 nStreamId, uint32 nSoundEventGuid, uint32 nSampleRate, const float *pSamples, int nSamples, void *pParams ) = 0;
	virtual void WriteVoiceStreamEncodedData( uint64 nStreamId, int nSoundEventGuid, int nCodec, const void *pData, int nBytes, void *pParams, bool bReset ) = 0;
	virtual bool IsVoiceStreamFinished( uint64 nStreamId ) = 0;
	// flVolume is clamped to [0, 1]
	virtual void SetVoiceStreamVolume( uint64 nStreamId, float flVolume ) = 0;
	virtual float GetVoiceStreamVolume( uint64 nStreamId ) = 0;
	virtual void ResetVoiceStreamVolumes() = 0;
	// Copies the debug visualizer state when its version changed
	virtual bool UpdateSoundViewerState( CSoundViewerState *pState ) = 0;
	// Guid counters: the first of each pair counts in the negative range, the second in the positive range
	virtual SoundGuid_t GenerateNegativeSoundGuid() = 0;
	virtual SoundGuid_t GeneratePositiveSoundGuid() = 0;
	virtual SoundEventGuid_t GenerateNegativeSoundEventGuid() = 0;
	virtual SoundEventGuid_t GeneratePositiveSoundEventGuid() = 0;
	virtual void PauseAllVoices() = 0;
	virtual void ResumeAllVoices() = 0;
	virtual bool AreAllVoicesPaused() = 0;
	virtual void ApplyVoicePauseState() = 0;
	virtual bool FadeOutSound( SoundGuid_t guid, float flFadeTime, bool bPause ) = 0;
	virtual void StopAllFadingSounds() = 0;
	virtual bool FadeOutSoundsOnLayer( int nLayer, float flFadeTime, bool bPause ) = 0;
	virtual const CAudioState *GetAudioState() = 0;
	// Overload of IsSoundStillPlaying( SoundGuid_t ): asks the sound op system whether its sound event plays
	virtual bool IsSoundStillPlaying() = 0;
	virtual void SetAudioStateEnabled( bool bEnabled ) = 0;
	virtual bool IsAudioStateEnabled() = 0;
	virtual bool IsAudioStateMuted() = 0;
	// Plays a wave file through the operating system
	virtual void PlaySoundAtOSLevel( const char *pWavFile ) = 0;
	// "Addon unloaded, unloading sound resources."
	virtual void OnAddonsChanged( bool bUnloadResources, bool bResetVoiceStreams ) = 0;
	virtual CSfxTable *GetSoundSfx( SoundGuid_t guid ) = 0;
	virtual void RegisterExternalSource( void *pSource, void *pContext ) = 0;
	virtual void UnregisterExternalSource( void *pSource ) = 0;
	virtual bool DisableAudioMuting( float flDuration ) = 0;
	virtual void ResetCurrentVoiceParams() = 0;
	virtual int GetLoadedVSndCount() = 0;
	virtual int64 GetLoadedVSndBytes() = 0;
	virtual CUtlString GetSoundName( SoundGuid_t guid ) = 0;
	virtual void GetRecentSounds( CUtlVector< void * > &sounds ) = 0;
	virtual void ResetMixState() = 0;
	virtual void UpdateMixState() = 0;
	virtual void GetCurrentVoiceChildren( void *pGuidList ) = 0;
	virtual SoundGuid_t GetGuidForLastSoundEmitted() = 0;
	virtual void AttachSoundData( SoundGuid_t guid, void *pData ) = 0;
	virtual void CopyVoiceState( void *pFrom, void *pTo ) = 0;
	virtual void FlushVoiceState() = 0;
	virtual void GetMixBufferInfo( void *pInfo ) = 0;
	virtual CVoiceTraceKV3 *CreateVoiceTrace( void *pTrace ) = 0;
	virtual void QueueRestart() = 0;
	virtual void OutputDebugInfo( CUtlBuffer &buf ) = 0;
	virtual float GetSoundEventElapsedTime( SoundEventGuid_t guid ) = 0;
	virtual void SetDebugOverlayEnabled( bool bEnabled ) = 0;
	virtual void ResetPeakVoiceCount() = 0;
	virtual void EnableMixSnapshot() = 0;
	virtual void DisableMixSnapshot() = 0;
	virtual int GetDeviceState() = 0;
	virtual AudioObjectRef_t GetObjectHandle( void *pObject ) = 0;
	virtual bool ProcessSubmixCommands( void *pCommands ) = 0;
	virtual void ClearSubmixCommands() = 0;
	// Voice recording for voice chat
	virtual void SetVoiceRecordingEnabled( bool bEnabled ) = 0;
	// The engine passes a float buffer of 1024 samples
	virtual int ReadVoiceRecordData( float *pBuffer, int nCount ) = 0;
	virtual int GetVoiceRecordSampleRate() = 0;
	virtual AudioObjectRef_t CreateAudioSource( CSfxTable *pSfx, void *pParams ) = 0;
	virtual AudioObjectRef_t CreateAudioCacheHandle( CSfxTable *pSfx ) = 0;
	virtual CAudioDecoderStretch *CreateStretchDecoder( CAudioSource *pSource, float flStretch ) = 0;
	virtual int GetSfxSampleRate( CSfxTable *pSfx ) = 0;
	virtual const void *GetSfxData( CSfxTable *pSfx, CBufferString *pName ) = 0;
	virtual void *GetVoiceStreamMutex() = 0;
	virtual VoiceContainerParamTableRef_t CreateVoiceContainerParamTable() = 0;
	virtual void PreloadSoundEventVSnds( CSoundEvent *pSoundEvent ) = 0;
	virtual void ReleaseSfxPreload( CSfxTable *pSfx ) = 0;
	virtual AudioObjectRef_t FindVSndResource( const char *pVSndName, void *pContext ) = 0;
	// Runs pFunction (a std::function< void() >) on the audio thread
	virtual void QueueAudioThreadFunction( void *pFunction ) = 0;
};



#endif // ISOUNDSYSTEM_H
