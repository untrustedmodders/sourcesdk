//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The declaration macros of the classes with network variables that another class
// embeds: the three change notifications.
//
//=============================================================================//

#ifndef NETWORKVAR_VTABLE_H
#define NETWORKVAR_VTABLE_H
#ifdef _WIN32
#pragma once
#endif

class CNetworkSerializerClassInfo;
struct NetworkStateChanged_t;
struct NetworkStateChangedRemove_t;

//-----------------------------------------------------------------------------
// A class with network variables that another class embeds as a member: the three change
// notifications. They do nothing in the class itself. The owner declares the member through a
// class of its own derived from this one, which overrides the first and the last and hands the
// change on to the owner, with the offset of the member added.
//
// A class with a schema binding of its own declares Schema_DynamicBinding before them; not
// every embedded class has one.
//-----------------------------------------------------------------------------
#define DECLARE_EMBEDDED_NETWORKVAR() \
	virtual void NetworkStateChanged( const NetworkStateChanged_t &data ) {} \
	virtual void NetworkStateChangedRemove( const NetworkStateChangedRemove_t &data ) {} \
	virtual void NetworkStateChangedLog( const char *pszFieldName, const char *pszInfo ) {}

//-----------------------------------------------------------------------------
// A class that is networked through a serializer of its own instead of being flattened into
// the embedding class: the same methods and the getter of that serializer's class info, which
// the game defines.
//-----------------------------------------------------------------------------
#define DECLARE_EMBEDDED_NETWORKVAR_NOTFLATTENED() \
	DECLARE_EMBEDDED_NETWORKVAR() \
	virtual const CNetworkSerializerClassInfo *GetSerializerClassInfo() const;

#endif // NETWORKVAR_VTABLE_H
