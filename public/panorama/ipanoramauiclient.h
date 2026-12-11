//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Game-side panorama client: engine setup, root panels and engine console
//
//===========================================================================//

#ifndef IPANORAMAUICLIENT_H
#define IPANORAMAUICLIENT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/platwindow.h"
#include "tier0/utlvector.h"
#include "appframework/iappsystem.h"
#include "inputsystem/inputenums.h"

namespace panorama
{
	class IUIEngine;
	class IUIWindow;
	class CPanel2D;
};

struct LoggingContext_t;

// The panorama engine console: a panel in its own window that shows the log
abstract_class IEngineConsoleUI
{
public:
	virtual ~IEngineConsoleUI() {}

	// Destroys the console window
	// Named by what it does
	virtual void Shutdown() = 0;

	virtual bool IsVisible() = 0;
	virtual void SetVisible( bool bVisible ) = 0;

	// The engine calls it with true right after SetVisible( true ); empty in the game
	// Named by how the engine calls it
	virtual void Activate( bool bActivate ) = 0;

	// Appends a message; messages of a channel get the "[channel] " prefix and the color of the context
	virtual void Log( const LoggingContext_t *pContext, const char *pszMessage ) = 0;

	// Empty in the game
	// Named by its place after Log, as in the logging listener
	virtual void Flush() = 0;

	// Clears the console output
	virtual void Clear() = 0;
};

// The debugger panel on a window; destroying it deletes the panel
abstract_class IPanoramaClientDebugger
{
public:
	virtual ~IPanoramaClientDebugger() {}

	// Starts picking the inspected panel with the mouse; selects the hovered panel of the focused window
	virtual void BeginInspect() = 0;

	// Fraction of the debugger taken by the panel tree, kept between 0.1 and 0.9
	virtual float GetSplitterPosition() = 0;
	virtual void SetSplitterPosition( float flPosition ) = 0;
};

abstract_class IPanoramaUIClient : public IAppSystem
{
public:
	virtual panorama::IUIEngine *SetupUIEngine( const char *pszLanguage, PlatWindow_t hWindow, bool bAllowDebugger, bool bAsyncFontRegistration ) = 0;

	virtual void WaitForFontRegistration() = 0;

	virtual void ShutdownUIEngine() = 0;

	virtual bool HandleInputEvent( const InputEvent_t &event, const CUtlVector< panorama::IUIWindow * > &vecWindows, bool bRequireFocus ) = 0;

	// Creates a root panel on the window
	virtual panorama::CPanel2D *CreatePanel2D( panorama::IUIWindow *pWindow, const char *pszID ) = 0;
	virtual IPanoramaClientDebugger *CreateDebugger( panorama::IUIWindow *pWindow, const char *pszID ) = 0;

	virtual IEngineConsoleUI *CreateEngineConsole() = 0;
};

#endif // IPANORAMAUICLIENT_H
