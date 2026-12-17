#ifndef FILTERS_H
#define FILTERS_H

#pragma once

#include "baseentity.h"

class CTakeDamageInfo;

//-----------------------------------------------------------------------------
// CBaseFilter adds 2 methods to CLogicalEntity (through CLogicalEntity and CServerOnlyEntity, which add no method): Linux slots 239-240, Windows 238-239.
//
// The filter entities (filter_activator_name, filter_multi, filter_damage_type, ...) derive from it,
// add no virtual method and override only these two, PassesDamageFilter of CBaseEntity and, in
// filter_multi, Activate. Test an entity with PassesFilterImpl( pCaller, pEntity ) != m_bNegated,
// which is what the non-virtual PassesFilter of the game does; test a damage with PassesDamageFilter,
// which applies m_bNegated to PassesDamageFilterImpl.
//-----------------------------------------------------------------------------
template < class TBase = CBaseEntityVTable >
abstract_class CBaseFilterVTable : public TBase
{
public:
	// Whether pEntity passes, before m_bNegated is applied; pCaller is the entity that asks (the trigger, the caller of the input), null on the damage path. Returns true here; every filter class overrides it. The non-virtual PassesFilter( pCaller, pEntity ) returns this result exclusive-ored with m_bNegated; the TestActivator input asks it for the caller and the activator and fires m_OnPass or m_OnFail with the activator
	virtual bool PassesFilterImpl( CBaseEntity *pCaller, CBaseEntity *pEntity ) = 0;
	// Whether a damage passes, before m_bNegated is applied: here PassesFilterImpl( nullptr, the entity of m_hAttacker of the info ). The override of the CBaseEntity method PassesDamageFilter returns this result exclusive-ored with m_bNegated; the PassesDamageFilter of an entity asks it of the filter in its m_hDamageFilter. Overridden by FilterDamageType (a bit of m_iDamageType set in m_bitsDamageType of the info), FilterHealth and CFilterEnemy (false) and CFilterMultiple
	virtual bool PassesDamageFilterImpl( const CTakeDamageInfo &info ) = 0;
};

#endif // FILTERS_H
