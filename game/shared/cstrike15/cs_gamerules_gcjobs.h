#ifndef CS_GAMERULES_GCJOBS_H
#define CS_GAMERULES_GCJOBS_H

#pragma once

#include <cstrike15_gcmessages.pb.h>
#include "gcsdk/gcclient.h"
#include "gcsdk/gcclientjob.h"

//-----------------------------------------------------------------------------
// The GC message jobs of the game rules. None of them has data of its own: each
// is allocated with the size of GCSDK::CGCClientJob.
//-----------------------------------------------------------------------------

// k_EMsgGCCStrike15_v2_ServerNotificationForUserPenalty: records the GC ban of an account
// ("Notification about user penalty: %u/%u (%u sec)")
class ClientJob_EMsgGCCStrike15_v2_ServerNotificationForUserPenalty : public GCSDK::CGCClientProtoJob< CMsgGCCStrike15_v2_ServerNotificationForUserPenalty >
{
public:
	ClientJob_EMsgGCCStrike15_v2_ServerNotificationForUserPenalty( GCSDK::CGCClient *pGCClient ) : GCSDK::CGCClientProtoJob< CMsgGCCStrike15_v2_ServerNotificationForUserPenalty >( pGCClient ) {}

	virtual bool BYieldingRunGCJobWithMsg( GCSDK::CProtoBufMsg< CMsgGCCStrike15_v2_ServerNotificationForUserPenalty > &msg ) override;
};

// k_EMsgGCCStrike15_v2_MatchEndRewardDropsNotification: records a player's item drop
// ("Notification about user drop: %u %llu (%u-%u-%u)")
class ClientJob_EMsgGCCStrike15_v2_MatchEndRewardDropsNotification : public GCSDK::CGCClientProtoJob< CMsgGCCStrike15_v2_MatchEndRewardDropsNotification >
{
public:
	ClientJob_EMsgGCCStrike15_v2_MatchEndRewardDropsNotification( GCSDK::CGCClient *pGCClient ) : GCSDK::CGCClientProtoJob< CMsgGCCStrike15_v2_MatchEndRewardDropsNotification >( pGCClient ) {}

	virtual bool BYieldingRunGCJobWithMsg( GCSDK::CProtoBufMsg< CMsgGCCStrike15_v2_MatchEndRewardDropsNotification > &msg ) override;
};

#endif // CS_GAMERULES_GCJOBS_H
