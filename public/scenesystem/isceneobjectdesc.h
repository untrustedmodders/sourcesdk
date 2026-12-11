//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A type of scene object ("renderable type"): ISceneSystem::AddSceneObjectType
//
//===========================================================================//

#ifndef ISCENEOBJECTDESC_H
#define ISCENEOBJECTDESC_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/utlstringtoken.h>
#include <tier1/utlvector.h>
#include <materialsystem2/imaterial2.h>

class CSceneObject;
class ISceneView;
class ISceneLayer;
class ISceneViewDebugOverlays;
class IRenderContext;
class CMeshPrimitiveOutputBuffer;
struct CMeshDrawPrimitive_t;
struct VisibleSceneObject_t;
struct SceneSystemPerFrameStats_t;

enum EGpuCullPhase : int;

// The scene system keeps one instance per type and calls it for every object of the type.
// No virtual destructor. Methods named by what they do say so in their comment
abstract_class ISceneObjectDesc
{
public:
	// The parameters of the primitive generation of one object in one view and layer
	struct GeneratePrimitivesArgs_t;

	virtual const char *GetTypeName() = 0;
	virtual void DrawArray( IRenderContext *pRenderContext, CMeshDrawPrimitive_t *pPrimitives, int nCount, const ISceneView *pView, ISceneLayer *pLayer, SceneSystemPerFrameStats_t &stats ) = 0;
	virtual void DrawDebug( IRenderContext *pRenderContext, const CMeshDrawPrimitive_t *pPrimitive, const ISceneView *pView, ISceneLayer *pLayer, int nDebugLevel ) = 0;
	// Named by what it does: draws the object into the debug overlays of the view (DrawDebug calls it with the overlays
	// of pView)
	virtual void DrawDebugOverlays( const CSceneObject *pObject, ISceneViewDebugOverlays *pOverlays, const ISceneView *pView, int nDebugLevel ) = 0;
	virtual void GeneratePrimitives( CSceneObject *pObject, const GeneratePrimitivesArgs_t &args, CMeshPrimitiveOutputBuffer &outBuffer ) = 0;
	virtual void DeleteNonPooledObject( CSceneObject *pObject ) = 0;
	virtual bool OnSceneObjectVisibleInView( const ISceneView *pView, VisibleSceneObject_t *pVisibleObject ) = 0;
	// Named by what it does: called again for every visible object of the view from the parallel jobs that follow the
	// culling
	virtual void ProcessVisibleSceneObject( const ISceneView *pView, VisibleSceneObject_t *pVisibleObject ) = 0;
	virtual void OnBeginRenderingFrame() = 0;
	// Named by what it does: the indirect meshlet dispatch (and recull) of the type for one view
	virtual void DispatchMeshletCulling( IRenderContext *pRenderContext, const ISceneView *pView ) = 0;
	virtual void OnBeginSubmitDisplayLists( IRenderContext *pRenderContext ) = 0;
	// Per view, after its display lists were submitted
	virtual void OnFinishingSubmissionOfDisplayLists( IRenderContext *pRenderContext, const ISceneView *pView ) = 0;
	// Returns nSortKey when the type keeps it
	virtual uint32 ModifySortKey( const ISceneView *pView, const CSceneObject *pObject, uint32 nSortKey ) = 0;
	virtual bool HasProperty( CUtlStringToken property ) const = 0;
	virtual void UpdateBoundingBoxToMatchTransform( CSceneObject *pObject ) = 0;
	virtual void OnAddedToSceneSystem() = 0;
	virtual void OnRemovedFromSceneSystem() = 0;
	// Named by what it does: while the object fades between LODs, whether its primitives go to the layer of the view
	// (pbDrawInLayer) and to the fade layer that layer points to (pbDrawInFadeLayer)
	virtual void GetLODFadeLayers( CSceneObject *pObject, const GeneratePrimitivesArgs_t &args, bool *pbDrawInLayer, bool *pbDrawInFadeLayer ) = 0;
	// Named by what it does: the materials of the object and a 16-bit value per material
	// (ISceneSystem::SceneObject_GetMaterialsForObject asks the type first)
	virtual void GetMaterialsForObject( const CSceneObject *pObject, CUtlVector< HMaterialWeak > &outMaterials, CUtlVector< uint16 > &outMaterialLayers ) = 0;
	virtual void GpuCullPrimitivesInView( EGpuCullPhase nPhase, IRenderContext *pRenderContext, const ISceneView *pView, const ISceneLayer *pLayer, CMeshDrawPrimitive_t *pPrimitives, uint32 nCount, SceneSystemPerFrameStats_t *pStats ) = 0;
	// Named by what it does: adds the ray tracing geometry of the visible objects (pObjects, nCount entries) that
	// pFilter accepts to the two output lists; returns false when an object has more vertex buffers than ray tracing takes
	virtual bool GenerateRayTracingGeometry( void *pContext, CSceneObject *pObject, const void *pObjects, int nCount, const void *pFilter, void *pOutGeometry, void *pOutBuffers, void *pOutInstances ) = 0;
	// Named by what it does: the debugger window of the type in the debug overlays of pView
	virtual void DrawDebuggerWindow( ISceneView *pView ) = 0;
	// Named by what it does: one deferred update of the object (ISceneSystem::ProcessDeferredObjectUpdates);
	// returns false while the object still waits for its resources
	virtual bool ProcessDeferredUpdate( IRenderContext *pRenderContext, CSceneObject *pObject, SceneSystemPerFrameStats_t &stats ) = 0;
	virtual CSceneObject *Create() = 0;
};

#endif // ISCENEOBJECTDESC_H
