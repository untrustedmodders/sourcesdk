//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The per-object data a scene world keeps for culling
//
//===========================================================================//

#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <mathlib/vector.h>

class CSceneObject;

// One entry of a world's object list (SceneWorldObjectList_t). The world allocates it when the object first gets
// bounds; the object points back to it. Bounds and flags are copies the culling reads without touching the object
class CSceneObjectReference_t
{
public:
	VectorAligned m_vecAABBMins;
	VectorAligned m_vecAABBMaxes;
	// The object's renderable flags, mirrored on every flags update
	uint64 m_nRenderableFlags;
	CSceneObject *m_pObject;
};

#endif // SCENEOBJECT_H
