//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The surface property list of the physics system.
//
//=============================================================================//

#ifndef IPHYSSURFACEPROPERTYCONTROLLER_H
#define IPHYSSURFACEPROPERTYCONTROLLER_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlvector.h"

class CPhysSurfaceProperties;
struct RnMaterial_t;

//-----------------------------------------------------------------------------
// The surface properties loaded from "surfaceproperties/surfaceproperties.vsurf", returned by
// IVPhysics2::GetSurfacePropertyController(). Every entry is found by the CUtlStringToken of its
// name (MakeStringToken( "ladder" )) or by its position in the list, which the entry keeps in
// CPhysSurfaceProperties::m_nListIndex and which indexes the game's surface property list.
//-----------------------------------------------------------------------------
abstract_class IPhysSurfacePropertyController
{
public:
	virtual ~IPhysSurfacePropertyController() {}

	// The entry with the name hash; the default entry when there is none. *pFound, when given, tells
	// whether the hash was found.
	virtual const CPhysSurfaceProperties *FindSurfaceProperties( CUtlStringToken nameHash, bool *pFound = nullptr ) const = 0;

	// The number of entries; 0 when the list is not loaded.
	virtual int GetSurfacePropCount() const = 0;

	// The entry at the list position; null when the position is out of range or the list is not loaded.
	virtual const CPhysSurfaceProperties *GetSurfaceProperty( int nIndex ) const = 0;

	// Appends the name of every entry to pNames and, when pDescriptions is given, its description to
	// pDescriptions; hidden entries are skipped unless bIncludeHidden is set.
	virtual void GetSurfacePropertiesNames( CUtlVector< CUtlString > *pNames, CUtlVector< CUtlString > *pDescriptions, bool bIncludeHidden ) const = 0;

	// The entry named "default".
	virtual const CPhysSurfaceProperties *GetDefaultSurfaceProperties() const = 0;

	// Named by what it does: a number that grows every time the surface property list is loaded, so
	// a table built from the list can tell that it must be built again.
	virtual uint32 GetChangeNumber() const = 0;

	// Fills pMaterial from the physics values of pProperties (the default entry when null): density
	// per cubic inch, friction, restitution, thickness, soft contact, wheel values, the name hash and
	// the entry itself.
	virtual void InitializeRnMaterialFromSurfaceProperty( const CPhysSurfaceProperties *pProperties, RnMaterial_t *pMaterial ) const = 0;
};

#endif // IPHYSSURFACEPROPERTYCONTROLLER_H
