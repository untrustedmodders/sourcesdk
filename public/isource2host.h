//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Host interface exposed to the engine, client and server
//
//===========================================================================//

#ifndef ISOURCE2HOST_H
#define ISOURCE2HOST_H

#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlstring.h"
#include "tier0/uniqueid.h"
#include "tier0/globalsymbol.h"
#include "appframework/iappsystem.h"

// A C++ anim script created by ISource2Host::CreateAnimScript. Methods are named by what they do.
// The anim graph contexts the scripts receive are opaque here: the script looks its parameters up by
// name through the bind context and reads and writes them through the update context.
abstract_class IAnimCPPScript
{
public:
	// Runs Update when every parameter was bound with the right type
	virtual void Execute( void *pUpdateContext ) = 0;
	// Unbinds the parameters and deletes the script
	virtual void Release( void ) = 0;
	virtual CGlobalSymbol GetScriptName( void ) = 0;
	virtual ~IAnimCPPScript() {}
	virtual void BindParameters( void *pBindContext ) = 0;
	virtual void UnbindParameters( void ) = 0;
	virtual void Update( void *pUpdateContext ) = 0;
};

abstract_class ISource2Host : public IAppSystem
{
public:
	virtual void OutOfGameFrameBoundary( float flFrameTime ) = 0;

	virtual void GetDemoVersion( CUtlString &sVersionName, UniqueId_t &versionGuid ) = 0;

	// Registered C++ anim scripts, sorted by name symbol
	virtual int GetAnimScriptCount() = 0;

	virtual CGlobalSymbol GetAnimScriptName( int nIndex ) = 0;

	virtual IAnimCPPScript *CreateAnimScript( const CGlobalSymbol &scriptName, void *pBindContext ) = 0;
};

#endif // ISOURCE2HOST_H
