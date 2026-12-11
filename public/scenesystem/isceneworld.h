//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A world of scene objects (ISceneSystem::CreateWorld)
//
//===========================================================================//

#ifndef ISCENEWORLD_H
#define ISCENEWORLD_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier1/utlvector.h>

class IPVS;
class CSceneObject;
class CSceneLightObject;
class CSceneObjectReference_t;

// Named by what it does: one object list of a world, appended by ISceneWorld::AddObjectListsToCullList.
// A world keeps two lists; an entry is added for a list that is not empty
struct SceneWorldObjectList_t
{
	int m_nObjectCount;
	// Cleared when the entry is added
	bool m_bProcessed;
	// The 48-byte object references of the list
	const CSceneObjectReference_t *m_pObjects;
	// The value the caller passed
	uint64 m_nUserData;
};

// The scene world has no virtual destructor; Release destroys it.
// Methods named by what they do say so in their comment
abstract_class ISceneWorld
{
public:
	virtual void DeleteAllObjects() = 0;
	virtual void Release() = 0;
	virtual IPVS *GetPVS() = 0;
	// Applies the PVS to every object of the world
	virtual void SetPVS( IPVS *pPVS ) = 0;

	// Named by what they do: a reference counted set of pointers the world keeps for its owner. Add returns false
	// for NULL and otherwise counts a reference (a new entry starts at 1); Remove drops one reference and the entry
	// with the last one; Get appends the pointers of the set. The type of the pointers is not established
	virtual bool AddReferencedObject( const void *pObject ) = 0;
	virtual void RemoveReferencedObject( const void *pObject ) = 0;
	virtual void GetReferencedObjects( CUtlVector< const void * > &outObjects ) = 0;

	virtual void GetAllSceneObjects( CUtlVector< CSceneObject * > &outObjects ) = 0;
	virtual int GetSceneObjectCount() = 0;
	virtual bool IsEmpty() = 0;
	// "" when the world has no name
	virtual const char *GetWorldDebugName() = 0;
	virtual void SetDeleteAtEndOfFrame( bool bDelete ) = 0;
	virtual bool GetDeleteAtEndOfFrame() = 0;
	virtual bool IsBusy() = 0;

	// Named by what it does: the first directional light of the world that is not disabled, NULL if none
	virtual CSceneLightObject *GetDirectionalLight() = 0;
	// Named by what it does: grows the first object list to hold nCount objects (in steps of 128)
	virtual void ReserveObjects( uint32 nCount ) = 0;
	// Named by what they do: a pointer the world keeps for its owner and does not use itself
	virtual void *GetOwnerData() = 0;
	virtual void SetOwnerData( void *pData ) = 0;

	// Named by what they do: append an entry per non-empty object list of the world, unless the exclude flags of that
	// list have bit 36 set. AddObjectListsToCullList has one more argument that the world does not read; its two
	// slots run the same code (MSVC orders them in reverse)
	virtual void AppendObjectLists( CUtlVector< SceneWorldObjectList_t > &outLists, uint64 nSecondListExcludeFlags, uint64 nFirstListExcludeFlags, uint64 nUserData ) = 0;
	virtual void AddObjectListsToCullList( CUtlVector< SceneWorldObjectList_t > &outLists, const void *pUnused, uint64 nSecondListExcludeFlags, uint64 nFirstListExcludeFlags, uint64 nUserData ) = 0;
	virtual void AddObjectListsToCullList( CUtlVector< SceneWorldObjectList_t > &outLists, uint64 nUnused, uint64 nSecondListExcludeFlags, uint64 nFirstListExcludeFlags, uint64 nUserData ) = 0;

	// Named by what it does: the scene world implements it empty
	virtual void DoNothing() = 0;
};

#endif // ISCENEWORLD_H
