//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Notified by the server's navigation system (registered through
// ISource2Server::RegisterNavListener / IToolService).
//
//=============================================================================//

#ifndef INAVLISTENER_H
#define INAVLISTENER_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>

// No virtual destructor: the server only stores the pointer (up to 16 listeners) and calls the one method.
abstract_class INavListener
{
public:
	// Called after the nav mesh of a loading spawn group was created; named by what it does
	virtual void OnNavMeshLoaded( void ) = 0;
};

#endif // INAVLISTENER_H
