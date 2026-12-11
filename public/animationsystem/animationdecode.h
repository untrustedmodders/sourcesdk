//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Batches of animation decodes handed to IAnimationSystem::BatchAnimationDecode
//
//===========================================================================//

#ifndef ANIMATIONDECODE_H
#define ANIMATIONDECODE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

#include "schemacompiler/schemaon.h"

class CUtlScratchMemoryPool;
struct AnimationDecodeDesc_t;

// What the animations of a batch are evaluated for
schema enum AnimationProcessingType_t : uint32
{
	ANIMATION_PROCESSING_SERVER_SIMULATION = 0,
	ANIMATION_PROCESSING_CLIENT_SIMULATION = 1,
	ANIMATION_PROCESSING_CLIENT_PREDICTION = 2,
	ANIMATION_PROCESSING_CLIENT_INTERPOLATION = 3,
	ANIMATION_PROCESSING_CLIENT_RENDER = 4,
	ANIMATION_PROCESSING_MAX = 5,
};

//-----------------------------------------------------------------------------
// A list of animation decodes allocated from a scratch pool. Init without a pool creates one
// of its own ( 8 KB pages ) that the context frees on destruction.
//-----------------------------------------------------------------------------
class CAnimationDecodeContext
{
public:
	AnimationDecodeDesc_t *GetFirstActiveAnimationDecode() const { return m_pFirstActiveAnimationDecode; }
	int GetAnimationDecodeCount() const { return m_nAnimationDecodes; }
	AnimationProcessingType_t GetAnimationProcessingType() const { return m_processingType; }
	CUtlScratchMemoryPool *GetMemoryStack() const { return m_pAllocator; }
	void SetAnimationDecodeRealTimeBase( float flRealTimeBase ) { m_flRealTimeBase = flRealTimeBase; }

	float m_flRealTimeBase;
	AnimationProcessingType_t m_processingType;
	int m_nAnimationDecodes;
	// The decodes are chained through their own next pointers
	AnimationDecodeDesc_t *m_pFirstActiveAnimationDecode;
	AnimationDecodeDesc_t *m_pLastActiveAnimationDecode;
	CUtlScratchMemoryPool *m_pAllocator;
	bool m_bOwnsAllocator;
};

#include "schemacompiler/schemaoff.h"

#endif // ANIMATIONDECODE_H
