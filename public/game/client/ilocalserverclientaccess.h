//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Access to the client module of the same process, for the server
//			module of a listen server
//
//===========================================================================//

#ifndef ILOCALSERVERCLIENTACCESS_H
#define ILOCALSERVERCLIENTACCESS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "appframework/iappsystem.h"

// Provided by the client module and added as an app system only when the game info asks
// for it ( "LocalServerClientAccess" ) and the process is not a dedicated server; the server
// module reaches it through its connect table. The interface adds nothing to IAppSystem:
// a game derives its own interface from it and puts the methods there.
abstract_class ILocalServerClientAccess : public IAppSystem
{
};

#endif // ILOCALSERVERCLIENTACCESS_H
