//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Debug overlay list of a scene view (ISceneViewDebugOverlays) and its listener
//
//=============================================================================//

#ifndef ISCENEVIEWDEBUGOVERLAYS_H
#define ISCENEVIEWDEBUGOVERLAYS_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/utlstringtoken.h>
#include <tier0/utlvector.h>
#include <color.h>
#include <resourcesystem/resourcehandle.h>
#include <resourcesystem/resourcehandletypes.h>

#include "scenesystem/isceneview.h"

#include "schemacompiler/schemaon.h"

class ISceneViewDebugOverlays;
class ISceneView;
class ISceneWorld;
class CSceneObject;
class CFrustum;
class CTransform;
class Vector;
class VectorWS;
class Vector2D;
class QAngle;
class Quaternion;
class matrix3x4_t;
struct AABB_t;
struct Rect_t;
class IImGui;
class IImPlot;
class IImNeoSeq;

// The kind of overlay a listener is told about (a schema enum of the client and the scene system)
schema enum ESceneViewDebugOverlaysListenerDataType_t : uint32
{
	k_ESceneViewDebugOverlaysListenerDataType_Unknown = 0,
	k_ESceneViewDebugOverlaysListenerDataType_Sphere = 1,
	k_ESceneViewDebugOverlaysListenerDataType_Capsule = 2,
	k_ESceneViewDebugOverlaysListenerDataType_BoxAngles = 3,
	k_ESceneViewDebugOverlaysListenerDataType_Line = 4,
	k_ESceneViewDebugOverlaysListenerDataType_SolidBoxAngles = 5,
	k_ESceneViewDebugOverlaysListenerDataType_Text3D = 6,
};

//-----------------------------------------------------------------------------
// Told about every sphere, capsule, box, line and 3D text added to an overlay list it is
// registered with (ISceneViewDebugOverlays::SetListenerRegistered). The record starts with an
// ESceneViewDebugOverlaysListenerDataType_t; the game's own listeners have an empty body, so the
// rest of the record is kept opaque. The record can be fed back with
// ISceneViewDebugOverlays::ReplayListenerData.
//-----------------------------------------------------------------------------
abstract_class ISceneViewDebugOverlaysListener
{
public:
	virtual void OnDebugOverlayData( const void *pData ) = 0;
};

// Which side's overlays a list draws (stored as a byte)
enum DebugRenderType_t
{
	DEBUG_RENDER_TYPE_INVALID = -1,
	DEBUG_RENDER_TYPE_CLIENT = 0,
	DEBUG_RENDER_TYPE_SERVER = 1,
	DEBUG_RENDER_TYPE_INTERPOLATED = 2,
	DEBUG_RENDER_TYPE_COUNT = 3,
};

// Timing of an overlay list (ISceneSystem::CreateSceneViewDebugOverlayList)
enum SceneViewDebugOverlayTimingType_t
{
	SCENE_VIEW_DEBUG_OVERLAY_TYPE_RELATIVE_TIMING = 0,
	SCENE_VIEW_DEBUG_OVERLAY_TYPE_ABSOLUTE_TIMING = 1,
};

// Common draw settings of the newer overlay calls (passed by reference)
struct DebugOverlayDrawParams_t
{
	// Negative means "until cleared"; a positive time is raised to the list's minimum lifetime
	float m_flDuration = 0.0f;

	// Line width; anything above 1 goes to the thick-line batches
	float m_flThickness = 1.0f;

	bool m_bNoDepthTest = false;

	// SolidBoxAngles: draw the box edges on top of the faces
	bool m_bDrawEdges = false;
};

//-----------------------------------------------------------------------------
// A list of debug overlays drawn into a scene view (ISceneSystem::CreateSceneViewDebugOverlayList,
// ISceneView::GetDebugOverlayList).
// Durations are in seconds; a negative duration keeps the overlay until the list is cleared.
//
// The non-virtual forms below only forward to the virtual calls. They are declared where they are
// because the MSVC vtable places a name's overloads together at the name's first declaration.
//-----------------------------------------------------------------------------
abstract_class ISceneViewDebugOverlays
{
public:
	virtual ~ISceneViewDebugOverlays() {}

	virtual bool IsEmpty() const = 0;
	virtual void Clear() = 0;

	virtual void SetOverlayStartTime( float flTime ) = 0;
	virtual float GetOverlayStartTime() = 0;

	// AddToView, then AgeList
	virtual void AddToViewAndAgeList( ISceneView *pView, float flCurTime, float flFrameTime ) = 0;

	virtual void SetMinimumOverlayLifetime( float flLifetime ) = 0;
	virtual float GetMinimumOverlayLifetime() = 0;

	virtual void SetDefaultColor( Color color ) = 0;
	virtual Color GetDefaultColor() = 0;

	virtual void SetDebugOverlayRenderType( DebugRenderType_t nType ) = 0;
	virtual DebugRenderType_t GetDebugOverlayRenderType() = 0;

	void Line( const Vector &vStart, const Vector &vEnd, int r, int g, int b, bool bNoDepthTest, double flDuration )
	{
		Line( vStart, vEnd, Color( r, g, b, 255 ), bNoDepthTest, flDuration, 1.0f );
	}

	void Sphere( const matrix3x4_t &transform, float flRadius, int r, int g, int b, bool bNoDepthTest, double flDuration )
	{
		Sphere( transform, flRadius, Color( r, g, b, 255 ), bNoDepthTest, flDuration );
	}

	// Faces of a rotated box (the translation's w is a uniform scale); edges too with m_bDrawEdges
	virtual void SolidBoxAngles( const CTransform &transform, const AABB_t &bounds, Color color, const DebugOverlayDrawParams_t &params ) = 0;

	// Box swept from vStart to vEnd
	virtual void SweptBox( const Vector &vStart, const Vector &vEnd, const AABB_t &bounds, const Quaternion &orientation, Color color, const DebugOverlayDrawParams_t &params ) = 0;

	void Capsule( const Vector &vStart, const Vector &vEnd, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, double flDuration )
	{
		Capsule( vStart, vEnd, flRadius, Color( r, g, b, a ), bNoDepthTest, flDuration );
	}

	void SolidCone( const Vector &vApex, const Vector &vDirection, float flLength, float flAngle, int r, int g, int b, int a, bool bNoDepthTest, double flDuration )
	{
		SolidCone( vApex, vDirection, flLength, flAngle, Color( r, g, b, a ), bNoDepthTest, flDuration );
	}

	void Cross( const Vector &vPos, float flSize, int r, int g, int b, bool bNoDepthTest, double flDuration )
	{
		Cross( vPos, flSize, Color( r, g, b, 255 ), bNoDepthTest, flDuration, 1.0f );
	}

	virtual void Axis( const matrix3x4_t &transform, float flScale, const DebugOverlayDrawParams_t &params ) = 0;

	virtual void Line( const Vector &vStart, const Vector &vEnd, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;

	void Text( const Vector &vPos, int nLineOffset, const char *pszText, int r, int g, int b, int a, double flDuration )
	{
		Text( vPos, nLineOffset, pszText, 0.0f, Color( r, g, b, a ), flDuration, 1.0f );
	}

	virtual void Line2D( const Vector2D &vStart, const Vector2D &vEnd, Color color, double flDuration ) = 0;

	virtual void BoxAngles( const Vector &vOrigin, const Vector &vMins, const Vector &vMaxs, const Quaternion &orientation, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void BoxAngles( const Vector &vMins, const Vector &vMaxs, const matrix3x4_t &transform, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;

	// SolidBoxAngles with the box edges drawn
	virtual void SolidBoxAnglesWithEdges( const Vector &vOrigin, const Vector &vMins, const Vector &vMaxs, const Quaternion &orientation, Color color, bool bNoDepthTest, double flDuration ) = 0;

	// Frustum edges; SolidFrustum draws its faces
	virtual void Frustum( const CFrustum &frustum, Color color, double flDuration, float flThickness ) = 0;
	virtual void SolidFrustum( const CFrustum &frustum, Color color, double flDuration ) = 0;

	// Sphere into its own batch; the thick capsules draw their ends with it, the light radius and the client's spheres
	// use it too
	virtual void SphereThick( const matrix3x4_t &transform, float flRadius, Color color, bool bNoDepthTest, double flDuration ) = 0;
	virtual void Sphere( const matrix3x4_t &transform, float flRadius, Color color, bool bNoDepthTest, double flDuration ) = 0;

	virtual void Capsule( const matrix3x4_t &transform, float flHeight, float flRadius, Color color, bool bNoDepthTest, double flDuration ) = 0;
	virtual void Capsule( const Vector &vStart, const Vector &vEnd, float flRadius, Color color, bool bNoDepthTest, double flDuration ) = 0;

	// Capsule with a line width
	virtual void CapsuleThick( const matrix3x4_t &transform, float flHeight, float flRadius, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void CapsuleThick( const Vector &vStart, const Vector &vEnd, float flRadius, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;

	// Screen-space textured rectangle
	virtual void Texture( CWeakHandle< InfoForResourceTypeCTextureBase > hTexture, const Rect_t &rect, Color color, const Vector2D &vUV0, const Vector2D &vUV1, double flDuration ) = 0;

	virtual void VectorText3D( const Vector &vPos, const Vector &vForward, const Vector &vUp, const char *pszText, Color color, bool bNoDepthTest, double flDuration ) = 0;

	// Screen text; nLine is the line below the position
	virtual void Text( const Vector2D &vPos, int nLine, const char *pszText, float flScale, Color color, double flDuration ) = 0;

	virtual void TextWithFont( const Vector2D &vPos, int nLine, const char *pszText, float flScale, Color color, bool bShadow, bool bCentered, uint32 nFlags, double flDuration ) = 0;
	virtual void TextWithFont( const Vector2D &vPos, int nLine, const char *pszText, float flScale, Color color, bool bShadow, bool bCentered, const char *pszFont, uint32 nFlags, int nFontSize, double flDuration ) = 0;

	// World text; hidden beyond flMaxDistance (0 = always), flScale <= 0 means 1
	virtual void Text( const Vector &vPos, int nLineOffset, const char *pszText, float flMaxDistance, Color color, double flDuration, float flScale ) = 0;

	virtual void TextPretty( const Vector &vPos, int nLineOffset, const char *pszText, float flMaxDistance, Color color, double flDuration, const char *pszFont, uint32 nFlags, int nFontSize, bool bNoDepthTest ) = 0;

	virtual void FilledRect2D( const Rect_t &rect, Color color, double flDuration ) = 0;

	virtual void Cross( const Vector &vPos, float flSize, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void Cross3D( const Vector &vPos, const Vector &vMins, const Vector &vMaxs, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;

	virtual void Triangle( const Vector &v1, const Vector &v2, const Vector &v3, Color color, bool bNoDepthTest, double flDuration ) = 0;

	virtual void Circle( const Vector &vCenter, float flRadius, Color color, bool bNoDepthTest, double flDuration ) = 0;
	virtual void Circle( const Vector &vCenter, const QAngle &angles, float flRadius, Color color, bool bNoDepthTest, double flDuration ) = 0;

	virtual void HorzArrow( const Vector &vStart, const Vector &vEnd, float flWidth, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void YawArrow( const Vector &vStart, float flYaw, float flLength, float flWidth, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void VertArrow( const Vector &vStart, const Vector &vEnd, float flWidth, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void TwistArrow( const Vector &vPos, const Vector &vForward, const Vector &vUp, float flRadius, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;

	virtual void Cone( const Vector &vApex, const Vector &vDirection, float flLength, float flAngle, Color color, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void SolidCone( const Vector &vApex, const Vector &vDirection, float flLength, float flAngle, Color color, bool bNoDepthTest, double flDuration ) = 0;

	virtual void ScreenMessage( const char *pszText, double flDuration, Color color ) = 0;

	virtual void DrawTickMarkedLine( const Vector &vStart, const Vector &vEnd, float flTickDist, int nTickTextFrequency, Color color, bool bNoDepthTest, double flDuration ) = 0;

	// Integer-colour forms
	virtual void AddBoxOverlay( const Vector &vOrigin, const Vector &vMins, const Vector &vMaxs, const QAngle &angles, int r, int g, int b, int a, bool bWireframe, double flDuration, float flThickness ) = 0;
	virtual void AddSphereOverlay( const Vector &vCenter, float flRadius, int nTheta, int nPhi, int r, int g, int b, int a, double flDuration, bool bNoDepthTest, bool bWireframe ) = 0;
	virtual void AddTriangleOverlay( const Vector &v1, const Vector &v2, const Vector &v3, int r, int g, int b, int a, bool bNoDepthTest, double flDuration ) = 0;
	virtual void AddLineOverlay( const Vector &vStart, const Vector &vEnd, int r, int g, int b, bool bNoDepthTest, double flDuration ) = 0;
	// The alpha is ignored
	virtual void AddLineOverlay( const Vector &vStart, const Vector &vEnd, int r, int g, int b, int a, bool bNoDepthTest, double flDuration ) = 0;
	virtual void AddLineOverlayAlpha( const Vector &vStart, const Vector &vEnd, int r, int g, int b, int a, bool bNoDepthTest, double flDuration, float flThickness ) = 0;
	virtual void AddTextOverlay( const Vector &vPos, double flDuration, PRINTF_FORMAT_STRING const char *pszFormat, ... ) = 0;
	virtual void AddTextOverlay( const Vector &vPos, int nLineOffset, double flDuration, PRINTF_FORMAT_STRING const char *pszFormat, ... ) = 0;
	virtual void AddTextOverlay( const Vector &vPos, double flDuration, float flAlpha, const char *pszText ) = 0;
	virtual void AddTextOverlay( const Vector &vPos, int nLineOffset, double flDuration, float flAlpha, const char *pszText ) = 0;
	virtual void AddTextOverlay( const Vector &vPos, int nLineOffset, double flDuration, float r, float g, float b, float a, const char *pszText ) = 0;
	virtual void AddCircleOverlay( const Vector &vCenter, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, double flDuration ) = 0;

	virtual void AddDebugSceneObject( CSceneObject *pSceneObject, double flDuration ) = 0;

	// Overlays added between Push and Pop belong to the scope and can be removed together
	virtual void PushDebugOverlayScope( CUtlStringToken scope ) = 0;
	virtual void PopDebugOverlayScope() = 0;
	virtual void RemoveAllInScope( CUtlStringToken scope ) = 0;

	// The list is drawn only into views with the same user value (ISceneView::GetUserValue);
	// the value is passed on to the child lists
	virtual void SetSceneViewUserValue( SceneViewUserValue_t value ) = 0;
	virtual SceneViewUserValue_t GetSceneViewUserValue() = 0;

	virtual ISceneWorld *GetDebugSceneWorld() = 0;

	virtual void AddToView( ISceneView *pView, float flCurTime ) = 0;
	virtual void AgeList( float flCurTime, float flFrameTime ) = 0;

	virtual void RecordSnapshot( CUtlVector< uint8 > *pBuffer, CUtlStringToken scope ) = 0;
	virtual void RestoreSnapshot( const CUtlVector< uint8 > &buffer ) = 0;

	// Immediate-mode UI drawn with the list's view
	virtual IImGui *GetImGui() = 0;
	virtual IImPlot *GetImPlot() = 0;
	virtual IImNeoSeq *GetImNeoSeq() = 0;
	virtual void BeginImGuiFrame( float flFrameTime, int nWidth, int nHeight ) = 0;
	virtual void SetImGuiEnabled( bool bEnabled ) = 0;
	virtual bool IsInImGuiFrame() = 0;
	virtual void EndImGuiFrame() = 0;
	// Bit 0: UI wants the mouse, bit 1: UI wants the keyboard (0 before the first frame)
	virtual uint32 GetImGuiInputCapture( int *pOutState ) = 0;
	virtual void PushImGuiFontStyle( int nStyle ) = 0;
	virtual void PopImGuiFontStyle() = 0;
	virtual void *GetImGuiViewportData() = 0;

	virtual void SetListenerRegistered( ISceneViewDebugOverlaysListener *pListener, bool bRegistered ) = 0;

	// Draws an overlay from a record a listener received
	virtual void ReplayListenerData( const void *pData ) = 0;

	// Named child list ("<list>.<name>") sharing the debug scene world
	virtual ISceneViewDebugOverlays *FindOrCreateChildList( const char *pszName, bool bCreate ) = 0;
	virtual bool DestroyChildList( const char *pszName ) = 0;

	virtual void PushImGuiFont( int nFont ) = 0;
	virtual void PopImGuiFont() = 0;

	// Lets an object draw its own debug geometry into the list
	virtual void DrawObjectDebugOverlay( void *pObject, int nFlags, float flDuration ) = 0;

	// World-space position forms
	virtual void AddLineOverlay( const VectorWS &vStart, const VectorWS &vEnd, int r, int g, int b, int a, bool bNoDepthTest, double flDuration ) = 0;
	virtual void AddLineOverlay( const VectorWS &vStart, const VectorWS &vEnd, int r, int g, int b, bool bNoDepthTest, double flDuration ) = 0;
	virtual void AddSphereOverlay( const VectorWS &vCenter, float flRadius, int nTheta, int nPhi, int r, int g, int b, int a, double flDuration, bool bNoDepthTest, bool bWireframe ) = 0;
};

#include "schemacompiler/schemaoff.h"

#endif // ISCENEVIEWDEBUGOVERLAYS_H
