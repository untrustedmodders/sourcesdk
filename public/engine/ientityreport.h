//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Receives what the networking does with each entity while the entity
// report is active (INetworkServerService::GetEntityReport,
// ISource2Client's entity report on the client).
//
//=============================================================================//

#ifndef IENTITYREPORT_H
#define IENTITYREPORT_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <entity2/entityindex.h>

abstract_class IEntityReport
{
public:
	virtual ~IEntityReport() {}

	// The entity was sent in the current packet with nBits bits and nFieldCount fields
	virtual void Record( const char *pszClassName, CEntityIndex nEntityIndex, int nBits, int nFieldCount ) = 0;
	// The entity entered the client's PVS
	virtual void Add( const char *pszClassName, CEntityIndex nEntityIndex ) = 0;
	virtual void LeavePVS( const char *pszClassName, CEntityIndex nEntityIndex ) = 0;
	virtual void DeleteEntity( const char *pszClassName, CEntityIndex nEntityIndex ) = 0;
	virtual void NetworkPacketFinished( void ) = 0;
};

#endif // IENTITYREPORT_H
