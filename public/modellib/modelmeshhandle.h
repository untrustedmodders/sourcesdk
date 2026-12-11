//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Handle of one mesh of a model resource
//
//===========================================================================//

#ifndef MODELMESHHANDLE_H
#define MODELMESHHANDLE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "resourcesystem/resourcehandle.h"
#include "resourcesystem/resourcehandletypes.h"

// The model and the index of the mesh in it; THandle is a weak or strong model handle
template < class THandle >
class CModelMeshHandleBase
{
public:
	THandle m_hModel;
	int m_iMesh;
};

class CModelMeshHandle : public CModelMeshHandleBase< CWeakHandle< InfoForResourceTypeCModel > >
{
};

class CModelMeshHandleStrong : public CModelMeshHandleBase< CStrongHandle< InfoForResourceTypeCModel > >
{
};

#endif // MODELMESHHANDLE_H
