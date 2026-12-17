//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Inline helpers from an entity to its physics: the aggregate instance,
//			its bodies and the physics world of the entity's world group.
//
//=============================================================================//

#ifndef PHYSICS_ENTITY_H
#define PHYSICS_ENTITY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "entity2/entityidentity.h"
#include "entity2/entityinstance.h"
#include "vphysics2/iphysicsbody.h"
#include "vphysics2/iphysaggregateinstance.h"
#include "vphysics2/ivphysics2world.h"
#include "bodycomponent.h"
#include "physicsgamesystem.h"

//-----------------------------------------------------------------------------
// The aggregate instance of a body component (CBaseEntity::m_CBodyComponent):
// the one of the model state of its skeleton instance. nullptr when the scene
// node is no skeleton instance or the entity has no physics.
//-----------------------------------------------------------------------------
inline IPhysAggregateInstance *PhysicsGetAggregate( CBodyComponent *pBodyComponent )
{
	if ( pBodyComponent == nullptr || pBodyComponent->m_pSceneNode == nullptr )
		return nullptr;

	CSkeletonInstance *pSkeleton = pBodyComponent->m_pSceneNode->GetSkeletonInstance();
	if ( pSkeleton == nullptr )
		return nullptr;

	return pSkeleton->m_modelState.m_pVPhysicsAggregate;
}

// The number of bodies of the aggregate; 0 when there is none. An entity is a
// physics object when this is above 0.
inline int PhysicsGetBodyCount( CBodyComponent *pBodyComponent )
{
	IPhysAggregateInstance *pAggregate = PhysicsGetAggregate( pBodyComponent );
	return pAggregate != nullptr ? pAggregate->GetBodyCount() : 0;
}

// Body nIndex of the aggregate; nullptr when there is no aggregate or the index
// is out of range.
inline IPhysicsBody *PhysicsGetBody( CBodyComponent *pBodyComponent, int nIndex = 0 )
{
	IPhysAggregateInstance *pAggregate = PhysicsGetAggregate( pBodyComponent );
	if ( pAggregate == nullptr || nIndex < 0 || nIndex >= pAggregate->GetBodyCount() )
		return nullptr;

	return pAggregate->GetBodyHandle( nIndex );
}

//-----------------------------------------------------------------------------
// The world the physics game system keeps for a world group; nullptr when it
// has not been created. Group 0 is the world of the game, group 1 the world of
// the engine time.
//-----------------------------------------------------------------------------
inline IVPhysics2World *PhysicsGetWorld( CPhysicsGameSystem *pSystem, WorldGroupId_t worldGroupId )
{
	if ( pSystem == nullptr )
		return nullptr;

	auto nIndex = pSystem->m_mapLevelWorlds.Find( worldGroupId.m_nId );
	if ( !pSystem->m_mapLevelWorlds.IsValidIndex( nIndex ) )
		return nullptr;

	return pSystem->m_mapLevelWorlds.Element( nIndex ).pPhysicsWorld;
}

// The world of the entity's world group (CEntityIdentity::m_worldGroupId)
inline IVPhysics2World *PhysicsGetWorldForEntity( CPhysicsGameSystem *pSystem, CEntityInstance *pEntity )
{
	if ( pEntity == nullptr || pEntity->m_pEntity == nullptr )
		return nullptr;

	return PhysicsGetWorld( pSystem, pEntity->m_pEntity->m_worldGroupId );
}

#endif // PHYSICS_ENTITY_H
