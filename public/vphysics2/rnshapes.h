//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Rubikon collision geometry: spheres, capsules, convex hulls and
// triangle meshes
//
//=============================================================================//

#ifndef RNSHAPES_H
#define RNSHAPES_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/utlvector.h"
#include "tier0/utlleanvector.h"
#include "mathlib/vector.h"
#include "mathlib/mathlib.h"
#include "mathlib/aabb.h"

#include "schemacompiler/schemaon.h"

//-----------------------------------------------------------------------------
// Sphere shape: center and radius.
//-----------------------------------------------------------------------------
struct RnSphere_t
{
	Vector m_vCenter;
	float32 m_flRadius;
};

//-----------------------------------------------------------------------------
// Capsule shape: the two centers of the end spheres and their radius.
//-----------------------------------------------------------------------------
schema struct RnCapsule_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vCenter[ 2 ];
	float32 m_flRadius;
};

//-----------------------------------------------------------------------------
// Plane: unit normal and distance from the origin along it.
//-----------------------------------------------------------------------------
schema struct RnPlane_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vNormal;
	float32 m_flOffset;
};

//-----------------------------------------------------------------------------
// Half-edge structure of a convex hull (at most 255 vertices, edges and faces).
//-----------------------------------------------------------------------------
schema struct RnVertex_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	// One outgoing half-edge of the vertex
	uint8 m_nEdge;
};

schema struct RnHalfEdge_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	uint8 m_nNext;
	uint8 m_nTwin;
	uint8 m_nOrigin;
	uint8 m_nFace;
};

schema struct RnFace_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	// One half-edge of the face
	uint8 m_nEdge;
};

//-----------------------------------------------------------------------------
// Region classifier of a hull: a tree of separating planes.
//-----------------------------------------------------------------------------
schema class CRegionSVM
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlVector< RnPlane_t > m_Planes;
	CUtlVector< uint32 > m_Nodes;
};

//-----------------------------------------------------------------------------
// Convex hull shape.
//-----------------------------------------------------------------------------
schema struct RnHull_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vCentroid;
	float32 m_flMaxAngularRadius;
	float32 m_flMinCentroidRadius;
	AABB_t m_Bounds;
	Vector m_vOrthographicAreas;
	matrix3x4_t m_MassProperties;
	float32 m_flVolume;
	float32 m_flSurfaceArea;
	CUtlVector< Vector > m_VertexPositions;
	CUtlVector< RnPlane_t > m_FacePlanes;
	uint32 m_nFlags;
	CRegionSVM *m_pRegionSVM;
	CUtlVector< RnVertex_t > m_Vertices;
	CUtlVector< RnHalfEdge_t > m_Edges;
	CUtlVector< RnFace_t > m_Faces;
};

//-----------------------------------------------------------------------------
// Node of the AABB tree of a mesh.
//-----------------------------------------------------------------------------
schema struct ALIGN16 RnNode_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vMin;
	uint32 m_nChildren;
	Vector m_vMax;
	uint32 m_nTriangleOffset;
} ALIGN16_POST;

//-----------------------------------------------------------------------------
// Vertex indices of a mesh triangle, and the indices of its three neighbours.
//-----------------------------------------------------------------------------
schema struct RnTriangle_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	int32 m_nIndex[ 3 ];
};

schema struct RnWing_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	int32 m_nIndex[ 3 ];
};

//-----------------------------------------------------------------------------
// The vertex positions of a mesh; a schema atomic of 24 bytes. The positions
// are read with SIMD loads, so the allocation is padded past the last one.
//-----------------------------------------------------------------------------
class CUtlVectorSIMDPaddedVector : public CUtlVector< Vector >
{
};

//-----------------------------------------------------------------------------
// Triangle mesh shape.
//-----------------------------------------------------------------------------
schema struct RnMesh_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vMin;
	Vector m_vMax;
	CUtlVector< RnNode_t > m_Nodes;
	CUtlVectorSIMDPaddedVector m_Vertices;
	CUtlVector< RnTriangle_t > m_Triangles;
	CUtlVector< RnWing_t > m_Wings;
	CUtlVector< uint8 > m_TriangleEdgeFlags;
	CUtlVector< uint8 > m_Materials;
	Vector m_vOrthographicAreas;
	uint32 m_nFlags;
	uint32 m_nDebugFlags;
	float32 m_flSurfaceArea;
};

//-----------------------------------------------------------------------------
// Node of the AABB tree of a compound shape. The node type and the subtree
// end (or the child shape id) share the 32-bit word after the bounds.
//-----------------------------------------------------------------------------
schema struct RnCompoundTreeNode_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	Vector m_vMin;
	Vector m_vMax;
	uint32 m_nType : 3;
	uint32 m_nSubtreeEndOrCompoundId : 29;
};

schema struct RnCompoundTree_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	CUtlLeanVector< RnCompoundTreeNode_t > m_Nodes;
	uint32 m_nStartIterationIndex;
};

//-----------------------------------------------------------------------------
// Compound shape: child spheres, capsules, hulls and meshes under one AABB
// tree.
//-----------------------------------------------------------------------------
schema struct RnCompound_t
{
	TYPEMETA( MGetKV3ClassDefaults );

	RnCompoundTree_t m_Tree;
	int32 m_nHullBaseIndex;
	int32 m_nMeshBaseIndex;
	int32 m_nShapeCount;
	CUtlLeanVectorFixedGrowable< RnMesh_t, 1 > m_Meshes;
	CUtlLeanVector< RnHull_t > m_Hulls;
	CUtlLeanVector< RnCapsule_t > m_Capsules;
	CUtlLeanVector< RnSphere_t > m_Spheres;
	CUtlLeanVector< uint8 > m_CompoundMaterialIndices;
	AABB_t m_Bounds;
	Vector m_vOrthographicAreas;
	float32 m_flSurfaceArea;
	float32 m_flVolume;
};

#include "schemacompiler/schemaoff.h"

#endif // RNSHAPES_H
