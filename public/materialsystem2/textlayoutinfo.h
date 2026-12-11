#ifndef TEXTLAYOUTINFO_H
#define TEXTLAYOUTINFO_H

#ifdef _WIN32
	#pragma once
#endif

#include "ifontmanager.h"

#include <mathlib/vector.h>
#include <mathlib/vector2d.h>

#include <color.h>
#include <tier0/platform.h>
#include <tier0/wchartypes.h>
#include <tier0/tier0_unicode.h>

#include "schemacompiler/schemaon.h"

schema enum LayoutPositionType_e : uint32
{
	LAYOUTPOSITIONTYPE_VIEWPORT_RELATIVE = 0,
	LAYOUTPOSITIONTYPE_FRACTIONAL = 1,
	LAYOUTPOSITIONTYPE_NONE = 2,
};

schema enum HorizJustification_e : uint32
{
	HORIZ_JUSTIFICATION_LEFT = 0,
	HORIZ_JUSTIFICATION_CENTER = 1,
	HORIZ_JUSTIFICATION_RIGHT = 2,
	HORIZ_JUSTIFICATION_NONE = 3,
};

schema enum VertJustification_e : uint32
{
	VERT_JUSTIFICATION_TOP = 0,
	VERT_JUSTIFICATION_CENTER = 1,
	VERT_JUSTIFICATION_BOTTOM = 2,
	VERT_JUSTIFICATION_NONE = 3,
};

//-----------------------------------------------------------------------------
// One glyph quad of laid out text
//-----------------------------------------------------------------------------
struct CCharRenderGeometry
{
	Vector m_Positions[ 4 ];
	Vector2D m_TextureCoords[ 4 ];
	Color m_VertexColors[ 4 ];
	int m_FontTextureID;
};

//-----------------------------------------------------------------------------
// A text to lay out and render: position, justification, font, colors and the
// text itself. The default values are the ones the text layout uses for
// printed text.
//-----------------------------------------------------------------------------
class CTextLayoutInfo
{
public:
	Vector2D m_TextPos;
	LayoutPositionType_e m_PositionType;
	HorizJustification_e m_viewportHorizJust;
	VertJustification_e m_viewportVertJust;
	HFont m_FontID;
	bool m_bHorizGradient;
	Color m_TopColor;
	Color m_BottomColor;
	bool m_bAllCaps;
	HorizJustification_e m_HorizJust;
	bool m_bIsProportional;
	float m_flFontScaleFactor;
	matrix3x4_t m_RenderToScreen;
	CStrAutoEncode m_text;
};

#include "schemacompiler/schemaoff.h"

#endif // TEXTLAYOUTINFO_H
