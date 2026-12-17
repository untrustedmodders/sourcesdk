//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: A list of physics bodies.
//
//=============================================================================//

#ifndef IPHYSICSBODYLIST_H
#define IPHYSICSBODYLIST_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "schemasystem/schematypes.h"

class IPhysicsBody;

//-----------------------------------------------------------------------------
// A list of physics bodies (CEmptyPhysicsBodyList is the empty one).
//-----------------------------------------------------------------------------
abstract_class IPhysicsBodyList
{
public:
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	virtual ~IPhysicsBodyList() {}

	// Named by what it does: the number of bodies in the list; 0 in the empty list. CBaseEntity::SetTimeScale loops over it.
	virtual int GetBodyCount() = 0;

	// Named by what it does: the body at the index, null when the index is out of range; null in the empty list.
	virtual IPhysicsBody *GetBody( int nIndex ) = 0;

	// The body at the index like GetBody, null in the empty list; the ragdoll also answers a special negative index (-3) through another object. No call through the slot was found.
	virtual IPhysicsBody *Stub_5( int nIndex ) = 0;
};

#endif // IPHYSICSBODYLIST_H
