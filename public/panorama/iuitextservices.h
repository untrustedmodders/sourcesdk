//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Text layout and font services used by the panorama UI engine
//
//===========================================================================//

#ifndef IUITEXTSERVICES_H
#define IUITEXTSERVICES_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlvector.h"
#include "tier0/utlstring.h"
#include "appframework/iappsystem.h"
#include "mathlib/vector2d.h"

namespace panorama
{

class IUITextLayout;
class IUITextTextureCache;
class IUITextLayoutDrawCache;

// Creates and destroys the atlas textures the text texture cache places glyphs in (the UI surface implements it)
class IUITextTextureProvider;

// Places glyph bitmaps in atlas textures and uploads them while text is drawn (the UI surface implements it)
class IUITextTextureStorage;

// Glyph quad the layout appends while it draws (48 bytes: atlas texture, atlas rectangle, screen rectangle, color range)
struct TextGlyphQuad_t;

// Character range with draw settings the layout looks up while it draws (44 bytes: first and last character, ...)
struct TextDrawRange_t;

enum EFontWeight : int8
{
	k_EFontWeightUnset = -1,
	k_EFontWeightNormal = 0,
	k_EFontWeightMedium = 1,
	k_EFontWeightBold = 2,
	k_EFontWeightBlack = 3,
	k_EFontWeightThin = 4,
	k_EFontWeightLight = 5,
	k_EFontWeightSemiBold = 6,
};

// Only the values the text layout handles are listed: every other value draws upright
enum EFontStyle : int8
{
	k_EFontStyleUnset = -1,
	k_EFontStyleNormal = 0,
	k_EFontStyleItalic = 2,
};

// Named by what the text layout does with them: 1 condensed, 2 expanded, anything else normal width
enum EFontStretch : int8
{
	k_EFontStretchNormal = 0,
	k_EFontStretchCondensed = 1,
	k_EFontStretchExpanded = 2,
};

// Space in an atlas texture handed out for one glyph bitmap
// Named by what it holds: the texture cache and the text texture storage return it by value
struct TextTextureAllocation_t
{
	// Atlas texture the space belongs to (made by IUITextTextureProvider::CreateTexture)
	void *m_pTexture;

	// Rectangle in the atlas: left, top, right, bottom in texels
	int32 m_nLeft;
	int32 m_nTop;
	int32 m_nRight;
	int32 m_nBottom;

	// Set to 1 when space was handed out
	int32 m_nAllocated;

	// Size of the atlas texture
	float m_flTextureWidth;
	float m_flTextureHeight;
};

// Atlas of glyph bitmaps over textures made by an IUITextTextureProvider; pages are at least 1024 x 1024
abstract_class IUITextTextureCache
{
public:
	virtual ~IUITextTextureCache() {}

	// Finds space for a nWidth x nHeight bitmap (plus a one texel border), adding an atlas page when none has room
	virtual TextTextureAllocation_t Allocate( int nWidth, int nHeight ) = 0;

	// Returns the space to its page and merges it with free neighbours
	virtual void Free( const TextTextureAllocation_t &allocation ) = 0;

	// Empties every page and keeps the textures
	virtual void Clear() = 0;

	// Destroys every page texture through the provider and empties the cache
	virtual void ReleaseTextures() = 0;
};

// Cache of drawn text layouts, kept as glyph quads for a time and drawn again without laying the text out
abstract_class IUITextLayoutDrawCache
{
public:
	virtual ~IUITextLayoutDrawCache() {}

	// Creates an entry keyed by the CRC of pKey (keys up to 8 bytes are stored in the entry); the size is right - left x bottom - top
	// Named by what it does; the third and fourth arguments are not read
	// pnValue is copied into the entry, the three flags and nID are stored with it
	virtual void *CreateEntry( const void *pKey, int nKeyBytes, void *pNotRead, int nNotRead, float flLeft, float flTop, float flRight, float flBottom, const uint64 *pnValue, uint8 nFlags0, uint8 nFlags1, uint8 nFlags2, int nID ) = 0;

	// Frees an entry made by CreateEntry and its glyph quads
	virtual void FreeEntry( void *pEntry ) = 0;

	// Draws pLayout into the cache entry and hands its quads to the renderer
	// Named by what it does; argument types are taken from one platform and not confirmed on the other
	virtual bool DrawLayout( IUITextLayout *pLayout, uint32 nFirstChar, uint32 nLastChar, uint8 nFlags, int nFlags2, float flOffset, IUITextTextureStorage *pStorage, void *pEntry, void *pRenderer, float flTime, void *pContext ) = 0;

	// Returns the glyph quads of the oldest entry when it expired before flTime (a negative time expires every entry), otherwise NULL
	virtual CUtlVector< TextGlyphQuad_t > *GetOldestExpiredQuads( float flTime ) = 0;

	// Removes the oldest entry and frees its quads
	virtual void RemoveOldestEntry() = 0;

	// Hands the quads of every expired entry to pRenderer and removes the entries
	virtual void FlushExpired( float flTime, void *pRenderer ) = 0;

	// Removes every entry
	virtual void Clear() = 0;
};

// Text laid out with one set of layout parameters. Character positions count characters, not bytes
abstract_class IUITextLayout
{
public:
	// Rectangle of a character, line or inline object in layout space
	struct HitTestRegionRect_t
	{
		float m_flLeft;
		float m_flTop;
		float m_flRight;
		float m_flBottom;
	};

	virtual ~IUITextLayout() {}

	// Attributes of the characters nStart..nEnd (inclusive)
	virtual void SetFontFamily( int nStart, int nEnd, const char *pszFontFamily ) = 0;
	virtual void SetFontSize( int nStart, int nEnd, float flSize ) = 0;
	virtual void SetFontStyle( int nStart, int nEnd, EFontStyle eStyle ) = 0;
	virtual void SetFontWeight( int nStart, int nEnd, EFontWeight eWeight ) = 0;
	virtual void SetFontStretch( int nStart, int nEnd, EFontStretch eStretch ) = 0;
	virtual void SetUnderline( int nStart, int nEnd, bool bUnderline ) = 0;
	virtual void SetStrikethrough( int nStart, int nEnd, bool bStrikethrough ) = 0;

	// Line style of underline and strikethrough: 0 solid, 1 and 2 dashed, 4 dashed and translucent
	// Named by what it does
	virtual void SetTextDecorationStyle( int nStart, int nEnd, uint8 eStyle ) = 0;

	// Reserves an inline object of the given size at a character; eVerticalAlign places it against the line
	// Named by what it does
	virtual void SetInlineObjectSize( int nChar, float flWidth, float flHeight, uint8 eVerticalAlign ) = 0;

	// Marks a character range for the color range nColorRange (-1 does nothing)
	// Named by what it does
	virtual void MarkColorRange( int nStart, int nEnd, int nColorRange ) = 0;

	// Size of the laid out text, ellipsized and wrapped as the parameters ask
	// Named by what it does
	virtual void GetLayoutSize( float *pflWidth, float *pflHeight ) = 0;

	// Left bearing, width and right bearing of the first glyph of the text; false when there is no text or no font face
	// Named by what it does
	virtual bool GetFirstGlyphMetrics( float *pflLeftBearing, float *pflWidth, float *pflRightBearing ) = 0;

	// Kerning between the first two glyphs and the advance of the second one; false when there is no font face
	// Named by what it does
	virtual bool GetFirstGlyphPairKerning( float *pflKerning, float *pflAdvance ) = 0;

	// Rasterizes the text into the storage and appends a glyph quad for every run
	virtual void Draw( CUtlVector< TextGlyphQuad_t > *pQuadsOut, const TextDrawRange_t *pRanges, int nRanges, IUITextTextureStorage *pStorage ) = 0;

	// Character at a point; pbTrailing is set when the point is on the trailing half of it, pbInside when it is over text
	virtual void HitTestPoint( Vector2D vecPoint, int *pnChar, bool *pbTrailing, bool *pbInside ) = 0;

	virtual void GetCharacterCoordinates( int nChar, HitTestRegionRect_t *pRectOut ) = 0;
	virtual void GetCharacterRangeCoordinates( int nStart, int nEnd, CUtlVector< HitTestRegionRect_t > *pRectsOut ) = 0;
	virtual void GetLineRangeCoordinates( CUtlVector< HitTestRegionRect_t > *pRectsOut ) = 0;

	// Rectangle of the inline object at a character, empty when there is none
	// Named by what it does
	virtual void GetInlineObjectRect( int nChar, HitTestRegionRect_t *pRectOut ) = 0;

	// First character of every line
	// Named by what it does
	virtual void GetLineStartCharacters( CUtlVector< int > *pCharsOut ) = 0;
};

abstract_class IUITextServices : public IAppSystem
{
public:
	virtual ~IUITextServices() {}

	virtual void InitializeTextLayout() = 0;
	virtual void ShutdownTextLayout() = 0;

	virtual bool RegisterCustomFontPath( const char *pszSearchPath, const char *pszPath ) = 0;

	virtual bool RegisterCustomFontFile( const char *pszFullPath, const char *pszFileName ) = 0;

	// pLayoutInfoOut is optional: a 20 byte record the layout zeroes and then fills while it runs
	virtual IUITextLayout *CreateTextLayout( const void *pText, int nTextBytes, int nCharCount, uint8 nEncoding, const void *pLayoutParams, void *pLayoutInfoOut ) = 0;
	virtual void FreeTextLayout( IUITextLayout *pLayout ) = 0;

	virtual const CUtlVector< CUtlString > &GetSortedValidFontNames() = 0;

	virtual IUITextTextureCache *CreateTextTextureCache( IUITextTextureProvider *pProvider ) = 0;
	virtual void DestroyTextTextureCache( IUITextTextureCache *pCache ) = 0;

	virtual IUITextLayoutDrawCache *CreateTextLayoutDrawCache( void *pSurface ) = 0;
	virtual void DestroyTextLayoutDrawCache( IUITextLayoutDrawCache *pCache ) = 0;

	virtual void SetJapaneseLineBreaking( bool bEnabled ) = 0;
};

} // namespace panorama

#endif // IUITEXTSERVICES_H
