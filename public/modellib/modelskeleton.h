//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Bone hierarchy of a model resource
//
//===========================================================================//

#ifndef MODELSKELETON_H
#define MODELSKELETON_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/utlhashtable.h"
#include "mathlib/vector.h"
#include "mathlib/mathlib.h"
#include "mathlib/transform.h"

// The skeleton a model builds from its skeleton data when it loads. The per-bone vectors are
// indexed by bone, parents come before their children.
class CModelSkeleton
{
public:
	enum BoneFlags_t : uint32
	{
		FLAG_NO_BONE_FLAGS = 0x0,
		FLAG_BONEFLEXDRIVER = 0x4,
		FLAG_CLOTH = 0x8,
		FLAG_PHYSICS = 0x10,
		FLAG_ATTACHMENT = 0x20,
		FLAG_ANIMATION = 0x40,
		FLAG_MESH = 0x80,
		FLAG_HITBOX = 0x100,
		FLAG_BONE_USED_BY_VERTEX_LOD0 = 0x400,
		FLAG_BONE_USED_BY_VERTEX_LOD1 = 0x800,
		FLAG_BONE_USED_BY_VERTEX_LOD2 = 0x1000,
		FLAG_BONE_USED_BY_VERTEX_LOD3 = 0x2000,
		FLAG_BONE_USED_BY_VERTEX_LOD4 = 0x4000,
		FLAG_BONE_USED_BY_VERTEX_LOD5 = 0x8000,
		FLAG_BONE_USED_BY_VERTEX_LOD6 = 0x10000,
		FLAG_BONE_USED_BY_VERTEX_LOD7 = 0x20000,
		FLAG_BONE_MERGE_READ = 0x40000,
		FLAG_BONE_MERGE_WRITE = 0x80000,
		FLAG_ALL_BONE_FLAGS = 0xFFFFF,
		BLEND_PREALIGNED = 0x100000,
		FLAG_RIGIDLENGTH = 0x200000,
		FLAG_PROCEDURAL = 0x400000,
	};

	// Hash of the lower-case bone name -> bone index
	class BoneDict_t : public CUtlHashtable< uint32, uint16, IdentityHashFunctor >
	{
	};

	int NumBones() const { return m_boneName.Count(); }
	const char *GetBoneName( int nBone ) const { return m_boneName[ nBone ].Get(); }
	int GetBoneParent( int nBone ) const { return m_nParent[ nBone ]; }
	uint32 GetBoneFlags( int nBone ) const { return m_nFlag[ nBone ]; }

public:
	BoneDict_t m_boneDict;

	// Number of bones with FLAG_BONE_USED_BY_VERTEX_LOD0 << n set; every entry is the bone count
	// when no bone has any of those flags
	uint16 m_pBonesPerLod[ 8 ];

	CUtlVector< CUtlString > m_boneName;
	CUtlVector< int16 > m_nParent;
	CUtlVector< float > m_boneSphere;
	CUtlVector< BoneFlags_t > m_nFlag;
	CUtlVector< Vector > m_bonePosParent;
	CUtlVector< Quaternion > m_boneRotParent;
	// 1.0 for every bone when the skeleton data has no scales
	CUtlVector< float > m_boneScaleParent;
	// Inverse of the model space transform of every bone in the bind pose
	CUtlVector< CTransform > m_invBindPose;
};

#endif // MODELSKELETON_H
