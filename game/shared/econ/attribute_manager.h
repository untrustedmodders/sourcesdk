#ifndef ATTRIBUTE_MANAGER_H
#define ATTRIBUTE_MANAGER_H

#pragma once

#include "tier0/platform.h"
#include "tier0/utlvector.h"
#include "tier0/utlstringtoken.h"
#include "schemasystem/schematypes.h"
#include "networksystem/networkvar_vtable.h"
#include "econ/econ_item_interface.h"
#include "string_t.h"

class CBaseEntity;
class CNetworkSerializerClassInfo;
struct NetworkStateChanged_t;
struct NetworkStateChangedRemove_t;

//-----------------------------------------------------------------------------
// Virtual table of CAttributeManager, which applies the attributes of an entity's items to
// its values, and of CAttributeContainer derived from it (the manager of an item entity,
// CEconEntity::m_AttributeManager; it overrides methods only). The classes carry a VTable
// suffix and declare virtual methods only: the game classes of the same names are schema
// classes, so a module declares its own class with the members it needs and derives it from
// these:
//
//   class CAttributeManager : public CAttributeManagerVTable {};
//   class CAttributeContainer : public CAttributeContainerVTable< CAttributeManager > {};
//
// Windows slots 0-8; on Linux the destructor takes two slots, so every slot after it is one
// further.
//-----------------------------------------------------------------------------
abstract_class CAttributeManagerVTable
{
public:
	// The network variable wrapper of an embedded manager forwards the first and the last to
	// the owning entity
	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding() = 0;
	DECLARE_EMBEDDED_NETWORKVAR_NOTFLATTENED()

	virtual ~CAttributeManagerVTable() = 0;

	virtual void InitializeAttributes( CBaseEntity *pEntity ) = 0;
	// The parameters after the third are not confirmed
	virtual float ApplyAttributeFloat( float flValue, CBaseEntity *pInitiator, CUtlStringToken nAttribHookName, CUtlVector< CBaseEntity * > *pItemList ) = 0;
	virtual void OnAttributeValuesChanged() = 0;
};

template < class TBase = CAttributeManagerVTable >
abstract_class CAttributeContainerVTable : public TBase
{
};

//-----------------------------------------------------------------------------
// The iterator CAttributeContainer::ApplyAttributeFloat runs over the attributes of its item
// (a local object, 40 bytes): every float or integer attribute whose cached class equals the
// hook name is applied to m_flValue by the attribute's description format (multiply, add,
// bitwise or, replace), and the outer entity is added once to the item list. String and vector
// attributes are skipped.
//-----------------------------------------------------------------------------
class CEconItemAttributeIterator_ApplyAttributeFloat : public IEconItemAttributeIterator
{
public:
	virtual ~CEconItemAttributeIterator_ApplyAttributeFloat();

	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, attrib_value_t value ) override;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, float value ) override;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const CAttribute_String &value ) override { return true; }
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const Vector &value ) override { return true; }

public:
	// The entity that owns the item, resolved from the container's outer handle
	CBaseEntity *m_pOuter;
	float m_flValue;
	string_t m_iszAttribHook;
	CUtlVector< CBaseEntity * > *m_pItemList;
};

#endif // ATTRIBUTE_MANAGER_H
