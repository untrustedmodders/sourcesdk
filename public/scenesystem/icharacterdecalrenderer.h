//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Decals projected onto animated characters (ISceneUtils::CreateCharacterDecalRenderer)
//
//===========================================================================//

#ifndef ICHARACTERDECALRENDERER_H
#define ICHARACTERDECALRENDERER_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <mathlib/vector.h>
#include <resourcesystem/resourcehandle.h>

class CSceneObject;
class ISceneWorld;

// One decal on a character (ICharacterDecalRenderer::AddDecal). Members named by what they hold
struct CharacterDecal_t
{
	// The scene object the decal is projected onto
	CSceneObject *m_pSceneObject;
	// World-space centre of the decal
	Vector m_vPosition;
	// Projection direction: the negated world-space surface normal
	Vector m_vDirection;
	// Entity handle of the owner; RemoveDecalsForOwner removes by it
	uint32 m_hOwner;
	// Type 1 with m_bReplacePendingForOwner set keeps one pending decal per owner
	uint8 m_nDecalType;
	// Set by ApplyMaterialFlags from a boolean attribute of the decal material
	bool m_bReplacePendingForOwner;
	// Set by ApplyMaterialFlags from a second boolean attribute of the decal material
	bool m_bSecondMaterialFlag;
	// Copied from the client decal instance; the renderer only stores it
	uint8 m_nClientFlags;
};

// Methods named by what they do
abstract_class ICharacterDecalRenderer
{
public:
	virtual ~ICharacterDecalRenderer() {}

	virtual void AddDecal( ISceneWorld *pWorld, const CharacterDecal_t *pDecal ) = 0;
	// Removes the decals added with this owner id
	virtual void RemoveDecalsForOwner( uint32 nOwnerId ) = 0;
	virtual void RemoveAllDecals() = 0;
	virtual void RemoveDecalsForObject( CSceneObject *pObject ) = 0;
	// Copies two flags of the decal material into the decal; called before AddDecal
	virtual void ApplyMaterialFlags( CharacterDecal_t *pDecal, ResourceHandle_t hMaterial ) = 0;
};

#endif // ICHARACTERDECALRENDERER_H
