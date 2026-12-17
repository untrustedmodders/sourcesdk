//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The debug drawing of the navigation mesh (CNavDraw, CNavDrawArea, CNavDrawMesh
//          implement it on the debug overlay of the game).
//
//=============================================================================//

#ifndef NAV_DRAW_H
#define NAV_DRAW_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "color.h"

class CNavArea;
class CNavMesh;
class CNavPoly;
class Vector;
class QAngle;

//-----------------------------------------------------------------------------
// The drawing primitives. Every method draws through the debug overlay when there is one;
// the colour components are bytes packed into one overlay colour. bZTest is passed on to the
// overlay. No virtual destructor.
//-----------------------------------------------------------------------------
abstract_class INavDraw
{
public:
	// Line with a packed colour and thickness, straight to the debug overlay line. Named by what it does
	virtual void DrawLineColor_Internal( const Vector &vecStart, const Vector &vecEnd, const Color &color, bool bZTest, float flDuration, float flThickness ) = 0;
	virtual void DrawLine_Internal( const Vector &vecStart, const Vector &vecEnd, int r, int g, int b, int a, float flDuration ) = 0;
	virtual void DrawSphere_Internal( const Vector &vecCenter, float flRadius, int r, int g, int b, int a, bool bZTest, float flDuration ) = 0;
	// An axis-aligned box between two corners
	virtual void DrawBox_Internal( const Vector &vecMins, const Vector &vecMaxs, int r, int g, int b, int a, bool bZTest, float flDuration ) = 0;
	// Oriented box: builds a matrix from angles and origin and draws mins/maxs in it. Named by what it does
	virtual void DrawBoxAngles_Internal( const Vector &vecOrigin, const Vector &vecMins, const Vector &vecMaxs, const QAngle &angAngles, int r, int g, int b, int a, bool bZTest, float flDuration ) = 0;
	virtual void DrawText_Internal( const Vector &vecOrigin, int nLine, float flDuration, int r, int g, int b, int a, const char *pszText ) = 0;
	// Forwards its arguments to a text helper of the overlay
	virtual void Stub_6() = 0;
	// Arc between two angles in degrees; when it is not a full circle it also draws the two radii. vecAxis: the only caller passes a constant vector. Named by what it does
	virtual void DrawArc_Internal( const Vector &vecCenter, float flRadius, const Vector &vecAxis, float flStartAngle, float flEndAngle, const Color &color, bool bZTest, float flDuration ) = 0;
	// Horizontal arrow straight to the overlay arrow call. The place of flWidth among the parameters is not confirmed on Windows. Named by what it does
	virtual void DrawHorzArrow_Internal( const Vector &vecStart, const Vector &vecEnd, float flWidth, int r, int g, int b, int a, bool bZTest, float flDuration ) = 0;
	// Four lines from a point along a direction, scaled by the golden ratio
	virtual void Stub_9( const Vector &vecPos, const Vector &vecDir, float flSize, const Color &color, bool bZTest, float flDuration ) = 0;
	// Two lines offset sideways by the radius plus a half circle at each end, drawn through slot 7. The second float is not identified. Named by what it does
	virtual void DrawCapsule_Internal( const Vector &vecStart, const Vector &vecEnd, float flRadius, float flArg, const Color &color, bool bZTest, float flDuration ) = 0;
	// Outline through three lines when bOutline is set; filled through the overlay triangle when nFillAlpha is not zero, with that alpha. Named by what it does
	virtual void DrawTriangle_Internal( const Vector &vecPoint1, const Vector &vecPoint2, const Vector &vecPoint3, const Color &color, bool bOutline, uint8 nFillAlpha, bool bZTest, float flDuration ) = 0;
	// Three axis lines through a point, flSize each way. Named by what it does
	virtual void DrawCross_Internal( const Vector &vecPos, float flSize, const Color &color, bool bZTest, float flDuration ) = 0;
	// Overlay 3D cross with mins/maxs of -flSize/+flSize. Named by what it does
	virtual void DrawCross3D_Internal( const Vector &vecPos, float flSize, const Color &color, bool bZTest, float flDuration ) = 0;
	// Forwards its arguments to a helper that draws a computed outline
	virtual void Stub_14() = 0;
};

//-----------------------------------------------------------------------------
// Draws polygons and areas. The z-test mode and the edit colour are enumerations of the
// navlib, passed as int here. No virtual destructor.
//-----------------------------------------------------------------------------
abstract_class INavDrawArea
{
public:
	virtual void DrawPolyFilled_Internal( const CNavPoly &poly, Color color, float flDuration, int nZTest, const Vector &vecOffset, float flInset ) const = 0;
	virtual void DrawPolyOutline_Internal( const CNavPoly &poly, Color color, float flDuration, int nZTest, const Vector &vecOffset, float flInset ) const = 0;
	virtual void DrawArea_Internal( const CNavArea &area, float flDuration, int nColor ) const = 0;
	virtual void DrawGetColor_Internal( const CNavArea &area, int *pnColor, bool *pbOverride ) const = 0;
};

//-----------------------------------------------------------------------------
// Draws the whole mesh. No virtual destructor.
//-----------------------------------------------------------------------------
abstract_class INavDrawMesh
{
public:
	virtual void DrawPlayerCounts_Internal( const CNavMesh &mesh ) = 0;
};

#endif // NAV_DRAW_H
