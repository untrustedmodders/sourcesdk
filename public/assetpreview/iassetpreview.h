//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: The asset previews IAssetPreviewSystem creates, its settings listener and the factories of the
//			tool scene node controllers it shows next to a live preview
//
//===========================================================================//

#ifndef IASSETPREVIEW_H
#define IASSETPREVIEW_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"

class QWidget;
class QObject;
class IAsset;
class CToolSceneNode;

abstract_class IAssetPreviewBase
{
public:
	// The preview's widget ( NULL for an external preview )
	virtual QWidget *GetWidget() = 0;
	virtual IAsset *GetAsset() = 0;
	virtual void SetAsset( IAsset *pAsset ) = 0;
	virtual ~IAssetPreviewBase() {}
};

// A thumbnail widget
abstract_class IAssetPreviewEmbedded : public IAssetPreviewBase
{
public:
	// Dragging the thumbnail starts a drag of the asset
	virtual void SetDragEnabled( bool bEnabled ) = 0;
};

// A tool scene that renders the asset
abstract_class IAssetPreviewLive : public IAssetPreviewBase
{
public:
	virtual QWidget *GetToolSceneWidget() = 0;
};

// A preview shown by the engine instead of a widget
abstract_class IAssetPreviewExternal : public IAssetPreviewBase
{
public:
};

abstract_class IAssetPreviewSettingsChangedListener
{
public:
	virtual void OnPreviewSettingsChanged() = 0;
};

// Registered with IAssetPreviewSystem::RegisterToolSceneNodeControllerFactory under the tool scene node class
// name it handles ( "CToolSceneModel", ... )
abstract_class IToolSceneNodeControllerFactory
{
public:
	// pSceneWidget is the tool scene widget the controller works on
	virtual QWidget *CreateController( QWidget *pParent, QObject *pSceneWidget ) = 0;
	virtual void SetControllerNode( QWidget *pController, CToolSceneNode *pNode ) = 0;
};

#endif // IASSETPREVIEW_H
