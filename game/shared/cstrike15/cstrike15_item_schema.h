//========= Copyright (c), Valve Corporation, All rights reserved. ============//
//
// Purpose:
//
// $NoKeywords: $
//=============================================================================//

#ifndef CSTRIKE15_ITEM_SCHEMA_H
#define CSTRIKE15_ITEM_SCHEMA_H
#ifdef _WIN32
#pragma once
#endif

#include "econ/econ_item_schema.h"
#include "cstrike15_item_constants.h"

#include "tier0/bitvec.h"
#include "tier0/utlmap.h"
#include "tier0/utlsymbollarge.h"

#include <string.h>

// The names the schema itself gives the loadout positions. IEconItemSchema::GetLoadoutSlotCount,
// ::GetLoadoutSlotName and ::GetLoadoutSlot are `return 0` stubs in the CS2 server, so asking
// the schema what a slot is called answers nothing and this table is what a definition's slot
// reads through. It is the table the schema's constructor registers, in its own order.
inline const char *LoadoutPositionName( int iPosition )
{
	static const char *const s_pszLoadoutPositionNames[ LOADOUT_SLOT_COUNT ] =
	{
		"melee",
		"c4",
		"secondary0",
		"secondary1",
		"secondary2",
		"secondary3",
		"secondary4",
		"secondary5",
		"smg0",
		"smg1",
		"smg2",
		"smg3",
		"smg4",
		"smg5",
		"rifle0",
		"rifle1",
		"rifle2",
		"rifle3",
		"rifle4",
		"rifle5",
		"heavy0",
		"heavy1",
		"heavy2",
		"heavy3",
		"heavy4",
		"heavy5",
		"grenade0",
		"grenade1",
		"grenade2",
		"grenade3",
		"grenade4",
		"grenade5",
		"equipment0",
		"equipment1",
		"equipment2",
		"equipment3",
		"equipment4",
		"equipment5",
		"customplayer",
		"clothing1",
		"clothing2",
		"clothing_hands",
		"clothing4",
		"clothing5",
		"clothing6",
		"clothing7",
		"clothing8",
		"misc0",
		"misc1",
		"misc2",
		"misc3",
		"misc4",
		"misc5",
		"misc6",
		"musickit",
		"flair0",
		"spray0",
		"pet",
	};

	if ( iPosition < 0 || iPosition >= LOADOUT_SLOT_COUNT )
	{
		return NULL;
	}

	return s_pszLoadoutPositionNames[ iPosition ];
}

inline int LoadoutPositionByName( const char *pszName )
{
	if ( !pszName )
	{
		return LOADOUT_SLOT_INVALID;
	}

	for ( int iPosition = 0; iPosition < LOADOUT_SLOT_COUNT; ++iPosition )
	{
		if ( !strcmp( LoadoutPositionName( iPosition ), pszName ) )
		{
			return iPosition;
		}
	}

	return LOADOUT_SLOT_INVALID;
}

class CCStrike15ItemDefinition : public CEconItemDefinition
{
public:
	bool CanBeUsedByTeam( int iTeam ) const { return m_vbClassUsability.IsBitSet( iTeam ); }
	int GetDefaultLoadoutSlot() const { return m_iDefaultLoadoutSlot; }

	// The one team the definition is limited to, or 0 when both teams or neither can use it.
	int GetUsedByTeam() const
	{
		if ( CanBeUsedByTeam( 2 ) && CanBeUsedByTeam( 3 ) )
		{
			return 0;
		}

		if ( CanBeUsedByTeam( 2 ) )
		{
			return 2;
		}

		if ( CanBeUsedByTeam( 3 ) )
		{
			return 3;
		}

		return 0;
	}

public:
	CUtlSymbolLarge m_pszLoadoutCategory;

	int m_iDefaultLoadoutSlot;
	int m_iGearSlot;
	int m_iGearSlotPosition;
	int m_iAnimationSlot;

	// The .mdl file used for this item when it's being carried by a player.
	const char *m_pszPlayerDisplayModel[ LOADOUT_COUNT ];

	// Specifies which class can use this item.
	CBitVec< LOADOUT_COUNT > m_vbClassUsability;

	int m_iLoadoutSlots[ LOADOUT_COUNT ]; // Slot that each class places the item into.
	bool m_bIsSupplyCrate : 1;
	bool m_bItemSharesEquipSlot : 1;

	CUtlMap< const char *, void *, int > m_mapPaintData;

	const char *m_pszVoPrefix;
	const char *m_pszDefCheer;
	const char *m_pszDefDefeat;
	const char *m_pszAnimClass;
};
COMPILE_TIME_ASSERT( sizeof( CCStrike15ItemDefinition ) == 0x3C8 );

//-----------------------------------------------------------------------------
// The item schema of the game: 2384 bytes, created together with the item system that owns it.
// The constructor fills the string tables that the definitions' keys are looked up in.
//-----------------------------------------------------------------------------
class CCStrike15ItemSchema : public CEconItemSchema
{
public:
	// An item definition whose default loadout slot is "customplayer". Named by what it holds.
	struct CustomPlayerDefinition_t
	{
		item_definition_index_t m_unDefIndex;

		// "legacy_character" of the definition
		bool m_bLegacyCharacter;

		// The one team of "used_by_classes" (2 or 3), or 0 when both teams or neither
		int m_iTeam;
	};

public:
	virtual ~CCStrike15ItemSchema();

	// Creates a CCStrike15ItemDefinition
	virtual CEconItemDefinition *CreateEconItemDefinition() override;

	virtual bool BInitSchema( KeyValues *pKVRawDefinition, CUtlVector< CUtlString > *pVecErrors ) override;

public:
	// The "customplayer" definitions by definition index, added by CCStrike15ItemDefinition::BInitFromKV.
	// Named by what it holds.
	CUtlMap< int, CustomPlayerDefinition_t *, int > m_mapCustomPlayerDefinitions;

	// Team names of "used_by_classes": "noteam", "undefined", "terrorists", "counter-terrorists"
	CUtlVector< const char * > m_vecClassUsabilityStrings;

	// Loadout slot names of "used_by_classes" values, one per loadout position ("melee", "c4",
	// "secondary", ...)
	CUtlVector< const char * > m_vecLoadoutStrings;

	// The same positions by their own names ("secondary0", "smg3", ...): "flexible_loadout_slot"
	CUtlVector< const char * > m_vecLoadoutStringsSubPositions;

	// Localization tokens of the positions ("#LoadoutSlot_Melee", ...)
	CUtlVector< const char * > m_vecLoadoutStringsForDisplay;

	// Looked up for "anim_slot"; the schema never fills it
	CUtlVector< const char * > m_vecWeaponTypeSubstrings;

	// Gear slot names for "item_gear_slot", one per gear_slot_t ("primary", "secondary", "melee",
	// "grenade", "item", "reserved_slot6".."reserved_slot11", "boost", "utility"). Named by what it
	// holds.
	CUtlVector< const char * > m_vecGearSlotStrings;
};

#endif // CSTRIKE15_ITEM_SCHEMA_H
