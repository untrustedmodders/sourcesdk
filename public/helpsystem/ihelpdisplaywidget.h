//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The help display widget and the listeners of help text changes
//
//===========================================================================//

#ifndef IHELPDISPLAYWIDGET_H
#define IHELPDISPLAYWIDGET_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

class QWidget;

// Shows a help entry as HTML, with the parent entries as links
abstract_class IHelpDisplayWidget
{
public:
	virtual QWidget *GetWidget() = 0;
	virtual void SetHelp( const char *pContextName, const char *pHelpId ) = 0;
	// SetHelp( nullptr, nullptr )
	virtual void ClearHelp() = 0;
	// Named by what it does: the help ids shown as the path above the entry
	virtual void SetHelpPath( const char **ppHelpIds, int nCount ) = 0;
	// Named by what it does: clears the search text and shows the entry again
	virtual void Refresh() = 0;
};

abstract_class IHelpChangeListener
{
public:
	virtual void OnHelpChanged( const char *pContextName, const char *pHelpId ) = 0;
};

#endif // IHELPDISPLAYWIDGET_H
