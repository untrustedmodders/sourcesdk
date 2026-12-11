#ifndef MESHBUILDERBUFFERS_H
#define MESHBUILDERBUFFERS_H

#ifdef _WIN32
	#pragma once
#endif

#include <mathlib/vector.h>
#include <tier0/platform.h>

struct RenderInputLayout_t__;
typedef RenderInputLayout_t__ *RenderInputLayout_t;

enum MaterialPrimitiveType2_t : int
{
	MATERIAL2_POINTS = 0,
	MATERIAL2_LINES = 1,
	MATERIAL2_TRIANGLES = 2,
	MATERIAL2_TRIANGLE_STRIP = 3,
	MATERIAL2_LINE_STRIP = 4,
	MATERIAL2_LINE_LOOP = 5,
	MATERIAL2_POLYGON = 6,
	MATERIAL2_QUADS = 7,
	MATERIAL2_SUBD_QUADS = 8,
	MATERIAL2_INSTANCED_QUADS = 9,
	MATERIAL2_HETEROGENOUS = 10,
};

//-----------------------------------------------------------------------------
// CPU side vertex and 16-bit index data of a mesh to draw or to build a scene
// object from. The queued draw functions copy both arrays.
//-----------------------------------------------------------------------------
struct MeshBuilderBuffers_t
{
	void *pVB;
	uint16 *pIB;
	int nVertices;
	int nVertSize;
	RenderInputLayout_t hVertInputLayout;
	int nIndices;
	MaterialPrimitiveType2_t materialPrimType;
	Vector vMinLocalBounds;
	Vector vMaxLocalBounds;
};

#endif // MESHBUILDERBUFFERS_H
