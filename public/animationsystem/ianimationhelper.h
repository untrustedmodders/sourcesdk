//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Standalone animation of a model outside of an entity ( sequences, an animgraph or
//          an animation clip ), created by IAnimationSystemUtils
//
//===========================================================================//

#ifndef IANIMATIONHELPER_H
#define IANIMATIONHELPER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/smartptr.h"
#include "resourcesystem/resourcehandle.h"
#include "resourcesystem/resourcehandletypes.h"

class CAnimationDecodeOp;
class CAnimationState;
class CTransform;
class IAnimationGraphInstance;
class matrix3x4_t;
class matrix3x4a_t;
struct AnimationEventOccurrences_t;
struct BoneMergeOverlay_t;
struct HSequence;
struct PhysicsBonesOverlay_t;

enum SequenceMovementType_t
{
	SEQUENCE_MOVEMENT_NONE = 0,
	SEQUENCE_MOVEMENT_TREADMILL = 1,
	SEQUENCE_MOVEMENT_CONTINUOUS = 2,
};

enum AnimationHelperLoopBehavior_t
{
	ANIMATION_HELPER_LOOP_ALWAYS = 0,
	ANIMATION_HELPER_LOOP_AUTO = 1,
	ANIMATION_HELPER_LOOP_NEVER = 2,
};

abstract_class IAnimationHelper
{
public:
	virtual void SetModel( CWeakHandle< InfoForResourceTypeCModel > hModel ) = 0;
	virtual CWeakHandle< InfoForResourceTypeCModel > GetModel() const = 0;
	virtual void SetModelContext( void *pModelContext ) = 0;
	virtual int GetPoseParameterCount() const = 0;
	virtual float *GetPoseParameters() = 0;

	// Sequences are played as a list of decode ops, one per slot
	virtual int GetSequenceCount() const = 0;
	virtual void SetSequence( HSequence hSequence ) = 0;
	// bOpFlag is named by what the code does: it is copied into the decode op of the slot.
	// Both overloads stop the animation clip
	virtual void SetSequence( int nIndex, HSequence hSequence, float flWeight, bool bOpFlag ) = 0;
	virtual void SetSequences( int nCount, CAnimationDecodeOp *pOps ) = 0;
	virtual CAnimationDecodeOp &GetSequence( int nIndex ) = 0;
	virtual void SetSequenceMovementType( SequenceMovementType_t moveType ) = 0;
	virtual SequenceMovementType_t GetSequenceMovementType() const = 0;
	virtual void SetAutoplayEnabled( bool bEnabled ) = 0;
	virtual bool GetAutoplayEnabled() const = 0;
	virtual void JumpToFrame( int nIndex, float flFrame ) = 0;
	// Named by what they do: set the cycle of the slot ( clamped to 0..1 ), and return the cycle
	// it reaches after the time of one update ( wrapped for a looping sequence, else clamped )
	virtual void SetSequenceCycle( int nIndex, float flCycle ) = 0;
	virtual float GetNextSequenceCycle( int nIndex ) = 0;

	virtual void Update( matrix3x4a_t &modelToWorld, float flDeltaTime, const PhysicsBonesOverlay_t *pPhysicsBones, const BoneMergeOverlay_t *pBoneMerge, int nBoneMergeCount,
		AnimationEventOccurrences_t *pEvents, bool bFlag, CTransform *pRootMotion ) = 0;

	virtual CAnimationState &GetAnimationState() = 0;
	virtual void SetBlendSequenceTransitions( bool bBlend ) = 0;
	virtual bool IsBlendingSequenceTransitions() const = 0;
	virtual void ResetSequenceTransitioner() = 0;

	virtual const CSmartPtr< IAnimationGraphInstance > &GetAnimationGraphInstance() const = 0;
	virtual CSmartPtr< IAnimationGraphInstance > &GetAnimationGraphInstanceForModify() = 0;
	virtual void SetAnimationGraphInstance( const CSmartPtr< IAnimationGraphInstance > &pInstance ) = 0;
	// Named by what it does: SetAnimationGraphInstance passes the new instance to the first virtual
	// method of this object
	virtual void SetAnimationGraphInstanceListener( void *pListener ) = 0;

	virtual void RestartAnimations() = 0;
	virtual void ResetTransformsToBindPose() = 0;
	virtual const matrix3x4_t &GetAnimGraphLocalToWorldMatrix() const = 0;
	virtual void SetAnimGraphLocalToWorldMatrix( const matrix3x4_t &mat ) = 0;
	virtual void SetLoopBehavior( AnimationHelperLoopBehavior_t loopBehavior ) = 0;

	// Named by what they do: when set, the bones the bone remap table of the model leaves
	// unmapped take the bind pose
	virtual void SetBindPoseForUnmappedBones( bool bEnable ) = 0;
	virtual bool GetBindPoseForUnmappedBones() const = 0;
	// Named by what they do: a list of ( bone index, scale ) pairs Update applies to the scale of
	// the bone transforms
	virtual void SetBoneScaleOverrides( const void *pOverrides ) = 0;
	virtual const void *GetBoneScaleOverrides() const = 0;

	// Animation clip ( .vnmclip ) playback, named by what the methods do. A clip replaces the
	// sequences; SetSequence stops it
	virtual bool ClearAnimClip() = 0;
	// False when the clip does not load
	virtual bool SetAnimClip( const char *pszClipName ) = 0;
	// Empty while there is no clip
	virtual const char *GetAnimClipName() const = 0;
	virtual bool HasAnimClip() const = 0;
	// Each pointer may be NULL. pflCycle is the playback time over the clip duration,
	// pnLastFrame the frame count of the clip minus one
	virtual void GetAnimClipPlayback( float *pflPlaybackRate, bool *pbLoop, float *pflCycle, int *pnLastFrame ) const = 0;
	virtual void SetAnimClipPlayback( const float *pflPlaybackRate, const bool *pbLoop, const float *pflCycle ) = 0;

	virtual ~IAnimationHelper() {}
};

#endif // IANIMATIONHELPER_H
