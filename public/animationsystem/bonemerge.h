//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Bone merge: posing the bones of a model from the bones of another one
//
//===========================================================================//

#ifndef BONEMERGE_H
#define BONEMERGE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/transform.h"

// One merged bone. IAnimationSystem::PerformBoneMerge takes an array of them
struct bone_merge_list_t
{
	// Index into the source transforms
	int m_nSourceIndex;
	// Index into the destination transforms
	int m_nDestIndex;
	CTransform m_mSourceToDestTransform;
};

#endif // BONEMERGE_H
