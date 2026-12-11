//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Access to the server module of a listen server, for the client
//			module of the same process
//
//===========================================================================//

#ifndef ICLIENTLOCALSERVERACCESS_H
#define ICLIENTLOCALSERVERACCESS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "appframework/iappsystem.h"

// Provided by the server module and added as an app system of a client process only when
// the game info asks for it ( "ClientLocalServerAccess" ); the client module reaches it
// through its connect table. The interface adds nothing to IAppSystem: a game derives its
// own interface from it and puts the methods there.
abstract_class IClientLocalServerAccess : public IAppSystem
{
};

#endif // ICLIENTLOCALSERVERACCESS_H
