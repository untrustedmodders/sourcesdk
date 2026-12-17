//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Asset browser widgets other tools embed: the asset picker, the asset browser widget, the
//			semi-modal asset picker window, and the selection callbacks they report to
//
//===========================================================================//

#ifndef IEMBEDDEDASSETBROWSER_H
#define IEMBEDDEDASSETBROWSER_H
#ifdef _WIN32
#pragma once
#endif

#include <functional>

#include "tier0/platform.h"
#include "tier1/utlvector.h"
#include "tier0/utlstring.h"

class QWidget;
class IAsset;
class IAssetType;
class IWorkingSet;

// Why a selection is reported ( named by what sends it )
enum AssetSelectionReason_t : int
{
	// The asset picker's asset was set
	ASSET_SELECTION_SET = 0,
	// An asset of a page was accepted ( double click, "Accept" )
	ASSET_SELECTION_ACCEPTED = 1,
	// The selection of a page changed
	ASSET_SELECTION_CHANGED = 2,
};

// What a selection callback receives
struct AssetSelectionInfo_t
{
	CUtlVector< IAsset * > m_Assets;
	AssetSelectionReason_t m_nReason;
	// The search text of the page the selection was made in
	CUtlString m_SearchText;
	// Index of the view mode button checked on that page
	int m_nViewMode;
};

abstract_class IAssetSelectionListener
{
public:
	virtual void OnAssetSelected( const AssetSelectionInfo_t &info ) = 0;
};

// A selection callback; the asset browser calls m_Callback only while m_bActive is set
class CAssetSelectionListenerHelper
{
public:
	CAssetSelectionListenerHelper() : m_bActive( false ) {}

	CAssetSelectionListenerHelper( IAssetSelectionListener *pListener ) :
		m_Callback( [ pListener ]( const AssetSelectionInfo_t &info ) { pListener->OnAssetSelected( info ); } ),
		m_bActive( true )
	{
	}

	CAssetSelectionListenerHelper( std::function< void( const AssetSelectionInfo_t & ) > callback ) :
		m_Callback( std::move( callback ) ),
		m_bActive( true )
	{
	}

	std::function< void( const AssetSelectionInfo_t & ) > m_Callback;
	bool m_bActive;
};

// What a browser page or an asset picker shows. The default values are the ones the tools start from.
struct AssetBrowseRequest_t
{
	AssetBrowseRequest_t() :
		m_nViewMode( 1 ),
		m_bExtraOption( false ),
		m_pSelectAsset( nullptr ),
		m_pWorkingSet( nullptr ),
		m_pModAsset( nullptr ),
		m_bShowLivePreview( false ),
		m_bExtraDisplayOption( false ),
		m_bPageOption( false ),
		m_nPageIndex( -1 ),
		m_pPreviewContext( nullptr )
	{
	}

	// Name of the page the request opens
	CUtlString m_PageName;
	// Named by what it is: copied with the request, not read by the asset browser
	CUtlString m_ExtraText;
	// Filter expression of the page's filtered working set ( empty: no filter )
	CUtlString m_WorkingSetFilter;
	// Index of the view mode button the page starts with
	int m_nViewMode;
	// The asset types the page and the picker accept ( empty: every type )
	CUtlVector< IAssetType * > m_AssetTypes;
	// Named by what it is: copied with the request, not read by the asset browser
	bool m_bExtraOption;
	// Asset selected once the window is open
	IAsset *m_pSelectAsset;
	// Working set the page shows ( NULL: all assets )
	IWorkingSet *m_pWorkingSet;
	// Initial search text of the page
	CUtlString m_SearchText;
	// The page shows the mod of this asset ( NULL: no mod )
	IAsset *m_pModAsset;
	// The picker window gets a live preview
	bool m_bShowLivePreview;
	// Named by what it is: copied with the request, not read by the asset browser
	bool m_bExtraDisplayOption;
	// Named by what it does: given to the page when it is created; turns off several of the page's options
	bool m_bPageOption;
	// Named by what it does: stored in the page as an index, -1 when unset
	int m_nPageIndex;
	// Context of the embedded preview the asset picker creates ( IAssetPreviewSystem::CreateEmbeddedPreview )
	void *m_pPreviewContext;
};

// A page of an embedded asset browser
struct AssetBrowserPageHandle_t
{
	QWidget *m_pPage;
};

// The asset picker: a line with the asset name and Browse / Remove / Pull / Push / Menu buttons
abstract_class IEmbeddedAssetPicker
{
public:
	virtual QWidget *GetWidget() = 0;
	virtual IAsset *GetAsset() = 0;
	// Ignores assets the request does not accept; bNotifyListener calls the selection listener
	virtual void SetAsset( IAsset *pAsset, bool bNotifyListener ) = 0;
	virtual void SetSelectionListener( CAssetSelectionListenerHelper &&listener ) = 0;
	virtual void SetAssetNameVisible( bool bVisible ) = 0;
	// Full path or file name only, with or without the extension ( both on by default )
	virtual void SetShowFullPath( bool bShow ) = 0;
	virtual void SetShowExtension( bool bShow ) = 0;
	// Opens the picker window ( the Browse button )
	virtual void OpenPickerDialog() = 0;
	// Named by what they do: shows the Remove button; turns off the auto-default state of the buttons
	virtual void ShowClearButton() = 0;
	virtual void DisableButtonsAutoDefault() = 0;
	// Named by what it does: the picker window opens with its search text selected
	virtual void SetSelectSearchTextOnOpen( bool bSelect ) = 0;
	virtual ~IEmbeddedAssetPicker() {}
};

// The asset browser as a widget: pages ( optionally in working set tabs ) of an asset list
abstract_class IEmbeddedAssetBrowser
{
public:
	virtual QWidget *GetWidget() = 0;
	// The selection of the current page
	virtual void GetSelectedAssets( CUtlVector< IAsset * > *pAssets ) = 0;
	// Shows the widget and selects the assets in every page ( bInEveryPage ) or in the all-assets page;
	// bClearSearch empties the search text first
	virtual void SelectAssets( IAsset *const *ppAssets, int nCount, bool bClearSearch, bool bInEveryPage ) = 0;
	virtual AssetBrowserPageHandle_t AddPage( const AssetBrowseRequest_t &request ) = 0;
	virtual void SetCurrentPage( QWidget *pPage ) = 0;
	virtual void RemovePage( QWidget *pPage ) = 0;
	virtual void RemoveAllPages() = 0;
	virtual void SelectAssetsInPage( QWidget *pPage, IAsset *const *ppAssets, int nCount ) = 0;
	// Named by what it does: keeps the list and copies it into the filter of every page
	virtual void SetAssetFilterList( void *const *ppEntries, int nCount ) = 0;
	// Named by what they do: focuses the search text of the current page; SelectAssetsInPage empties the
	// search text first ( on by default )
	virtual void FocusSearch() = 0;
	virtual void SetClearSearchOnSelect( bool bClear ) = 0;
	// Named by what they do: every page shows the mod of the asset ( NULL: none ), or only mod nMod
	virtual void SetModFromAsset( IAsset *pAsset ) = 0;
	virtual void ShowOnlyMod( int nMod ) = 0;
	// Pages created afterwards get an "Accept" button
	virtual void SetShowAcceptButton( bool bShow ) = 0;
	virtual void SetSelectionListener( CAssetSelectionListenerHelper &&listener ) = 0;
	virtual ~IEmbeddedAssetBrowser() {}
};

// The asset picker window ( OpenAssetPickerDialog ); its pages work on the current page
abstract_class ISemiModalAssetBrowser
{
public:
	virtual void SetSearchText( const char *pszText ) = 0;
	virtual void SelectSearchText() = 0;
	virtual void SelectAssets( IAsset *const *ppAssets, int nCount, bool bClearSearch, bool bInEveryPage ) = 0;
	virtual void SetViewMode( int nViewMode ) = 0;
	// Named by what it does: holds back the refresh of every page until it is called with false
	virtual void SetPageRefreshDeferred( bool bDeferred ) = 0;
};

#endif // IEMBEDDEDASSETBROWSER_H
