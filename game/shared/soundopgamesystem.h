//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Queues the server's sound event messages and sends them after the entities think.
//
//=============================================================================//

#ifndef SOUNDOPGAMESYSTEM_H
#define SOUNDOPGAMESYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "igamesystem.h"

#include <tier0/threadtools.h>
#include <tier0/utlsignalslot.h>
#include <tier0/utlvector.h>
#include <tier0/utlleanvector.h>
#include <tier0/utlbuffer.h>
#include <tier0/utlstringtoken.h>
#include <tier0/convar.h>
#include <soundsystem/isoundopsystem.h>
#include "entity2/entityindex.h"
#include "recipientfilter.h"

// The kind of a queued sound event message
enum SosMessageQueueInfoType_t
{
	SOSMSGQ_START = 0,
	SOSMSGQ_STOP,
	SOSMSGQ_STOP_HASH,
	SOSMSGQ_SOUND_FIELDS,
	SOSMSGQ_LIBRARY_FIELDS,
};

//-----------------------------------------------------------------------------
// The base of the sound event messages the system queues (CSosStartSoundEventInfo_t,
// CSosStopSoundEventInfo_t, CSosStopSoundEventHashInfo_t, CSosSetSoundEventFieldsInfo_t,
// CSosSetLibraryStackFieldsInfo_t and their filtered versions, through
// CSosEventInfoWithFieldData_t for the ones that carry field data), 16 bytes. It declares its
// destructor only; the derived classes add no virtual method.
//-----------------------------------------------------------------------------
abstract_class CSosEventInfo_t
{
public:
	virtual ~CSosEventInfo_t() = 0;

public:
	// Set by the constructor of each derived message
	SosMessageQueueInfoType_t m_msgType;
};

//-----------------------------------------------------------------------------
// A message that carries packed sound operator fields: the packed_params /
// packed_fields bytes of the network message. 160 bytes on Windows, 176 on Linux
// (the overflow member function pointers of CUtlBuffer are 8 bytes in MSVC, 16 in
// the Itanium ABI).
//-----------------------------------------------------------------------------
class CSosEventInfoWithFieldData_t : public CSosEventInfo_t
{
public:
	// Named by what it holds: where one field set by token sits in m_PackedData (12 bytes)
	struct PackedField_t
	{
		CUtlStringToken m_nFieldToken;
		// The index argument of the field (SetLibraryStackFieldByToken)
		int16 m_nIndex;
		// Put offset in m_PackedData where the field starts, and its packed size
		uint16 m_nOffset;
		uint16 m_nSize;
	};

	virtual ~CSosEventInfoWithFieldData_t();

public:
	// Named by what they hold: the fields packed so far (a field set again replaces its old bytes), the
	// fixed storage m_PackedData starts with (CUtlBuffer::SetExternalBuffer, 32 bytes, growable) and
	// the packed bytes themselves (token, field data type, size, index, value per field), or the bytes
	// handed over whole when the caller passes packed data
	CUtlLeanVectorFixedGrowable< PackedField_t, 3 > m_PackedFields;
	uint8 m_PackedDataFixedMemory[ 32 ];
	CUtlBuffer m_PackedData;
};

// SOSMSGQ_START: CMsgSosStartSoundEvent. 208 bytes on Windows, 224 on Linux.
class CSosStartSoundEventInfo_t : public CSosEventInfoWithFieldData_t
{
public:
	// Sent only when not zero
	double m_flStartTime;
	SoundEventGuid_t m_nSoundEventGuid;
	uint32 m_nSoundEventHash;
	CEntityIndex m_nSourceEntityIndex;
	// Named by what the code does with them: set by the constructor (zero, zero, zero, -1, -1), read
	// nowhere
	int32 m_nZeroedAtConstruction[ 3 ];
	int32 m_nMinusOneAtConstruction[ 2 ];
	// -1 until the caller sets it
	int16 m_nSeed;
	// Named by what the code does with them: set by the constructor (zero, -1), read nowhere
	int16 m_nZeroedAfterSeed;
	int32 m_nMinusOneAfterSeed;
};

// SOSMSGQ_STOP: CMsgSosStopSoundEvent. 24 bytes on Windows, 16 on Linux (the Itanium ABI places the
// member in the tail padding of CSosEventInfo_t).
class CSosStopSoundEventInfo_t : public CSosEventInfo_t
{
public:
	SoundEventGuid_t m_nSoundEventGuid;
};

// SOSMSGQ_STOP_HASH: CMsgSosStopSoundEventHash. 24 bytes on both platforms.
class CSosStopSoundEventHashInfo_t : public CSosEventInfo_t
{
public:
	uint32 m_nSoundEventHash;
	CEntityIndex m_nSourceEntityIndex;
};

// SOSMSGQ_SOUND_FIELDS: CMsgSosSetSoundEventParams. 168 bytes on Windows, 184 on Linux.
class CSosSetSoundEventFieldsInfo_t : public CSosEventInfoWithFieldData_t
{
public:
	SoundEventGuid_t m_nSoundEventGuid;
};

// SOSMSGQ_LIBRARY_FIELDS: CMsgSosSetLibraryStackFields. 168 bytes on Windows, 184 on Linux.
class CSosSetLibraryStackFieldsInfo_t : public CSosEventInfoWithFieldData_t
{
public:
	HSOSLIBSTACKHASH m_hStackHash;
};

//-----------------------------------------------------------------------------
// The messages the system queues: each one with a copy of the recipient filter
// of the call (the filter the message is sent with).
//-----------------------------------------------------------------------------

// 232 bytes on Windows, 248 on Linux
class CSosFilterStartSoundEventInfo_t : public CSosStartSoundEventInfo_t
{
public:
	CSosCopyRecipientFilter m_Filter;
};

// 48 bytes on Windows, 40 on Linux
class CSosFilterStopSoundEventInfo_t : public CSosStopSoundEventInfo_t
{
public:
	CSosCopyRecipientFilter m_Filter;
};

// 48 bytes on both platforms
class CSosFilterStopSoundEventHashInfo_t : public CSosStopSoundEventHashInfo_t
{
public:
	CSosCopyRecipientFilter m_Filter;
};

// 192 bytes on Windows, 208 on Linux
class CSosFilterSetSoundEventFieldsInfo_t : public CSosSetSoundEventFieldsInfo_t
{
public:
	CSosCopyRecipientFilter m_Filter;
};

// 192 bytes on Windows, 208 on Linux
class CSosFilterSetLibraryStackFieldsInfo_t : public CSosSetLibraryStackFieldsInfo_t
{
public:
	CSosCopyRecipientFilter m_Filter;
};

// Named by what it does: the objects of m_MessageListeners, whose first virtual method gets every
// message the system sends
class ISoundOpMessageListener;

// A queue of messages keyed by T
template < class T >
class CSosMessageQueue
{
public:
	struct Entry_t
	{
		T key;
		CSosEventInfo_t *pMessage;
	};

	CUtlVector< Entry_t > m_messages;
};

//-----------------------------------------------------------------------------
// Registered as "SoundOpGameSystem" (static factory). 520 bytes on Windows, 528 on Linux (the
// owner thread ID of CThreadFastMutex is 4 bytes on Windows, 8 on Linux).
//-----------------------------------------------------------------------------
class CSoundOpGameSystem : public CAutoGameSystem, public CUtlSlot
{
public:
	DECLARE_GAME_SYSTEM();

	virtual ~CSoundOpGameSystem();

	// Returns true
	virtual bool Init() override;
	// Empty
	GS_EVENT( GameInit );
	GS_EVENT( GameActivate );
	GS_EVENT( GameDeactivate );
	// Sends the queued messages to the clients and to m_MessageListeners ("FrameUpdatePostEntityThink")
	GS_EVENT( ServerPostEntityThink );

	// Forward to the game system factory
	virtual void SetGameSystemGlobalPtrs( void *pValue ) override;
	virtual bool DoesGameSystemReallocate() override;

	// Console command handlers
	void snd_sos_sv_soundevent_start( const CCommandContext &context, const CCommand &args );
	void snd_sos_sv_soundevent_stop_last( const CCommandContext &context, const CCommand &args );
	void snd_sos_sv_test_gender( const CCommandContext &context, const CCommand &args );
	void snd_sos_sv_soundevent_pause_last( const CCommandContext &context, const CCommand &args );
	void snd_sos_sv_soundevent_unpause_last( const CCommandContext &context, const CCommand &args );

public:
	// Named by what the code does with them: zeroed by the constructor, read nowhere
	int m_nZeroedAtConstruction[ 3 ];
	CSosMessageQueue< SoundEventGuid_t > m_serverGuidMessageQueue;
	CSosMessageQueue< uint32 > m_serverLibraryStackMessageQueue;
	CSosMessageQueue< uint32 > m_serverSoundEventHashQueue;
	// Named by what it does: guards the three queues
	CThreadFastMutex m_MessageQueueMutex;
	// The event snd_sos_sv_soundevent_start started last: the whole StartSoundEventInfo_t (packed,
	// 20 bytes)
	StartSoundEventInfo_t m_nLastGuidStarted;
	CConCommandMemberAccessor< CSoundOpGameSystem > m_snd_sos_sv_soundevent_start_register;
	CConCommandMemberAccessor< CSoundOpGameSystem > m_snd_sos_sv_soundevent_stop_last_register;
	CConCommandMemberAccessor< CSoundOpGameSystem > m_snd_sos_sv_test_gender_register;
	CConCommandMemberAccessor< CSoundOpGameSystem > m_snd_sos_sv_soundevent_pause_last_register;
	CConCommandMemberAccessor< CSoundOpGameSystem > m_snd_sos_sv_soundevent_unpause_last_register;
	// Named by what it holds
	CUtlVector< ISoundOpMessageListener * > m_MessageListeners;
};

#endif // SOUNDOPGAMESYSTEM_H
