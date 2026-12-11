//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Callbacks of the asset context menu: brackets the asset changes a menu action makes
//
//===========================================================================//

#ifndef IASSETBROWSECALLBACKS_H
#define IASSETBROWSECALLBACKS_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

abstract_class IAssetBrowseCallbacks
{
public:
	virtual void InitIncrementalOperation() = 0;
	virtual void TermIncrementalOperation() = 0;
};

#endif // IASSETBROWSECALLBACKS_H
