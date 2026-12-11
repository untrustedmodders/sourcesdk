//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Particle snapshot interface: a grid of particles ( columns x rows x
//          slices ) with per particle attribute streams
//
//===========================================================================//

#ifndef IPARTICLESNAPSHOT_H
#define IPARTICLESNAPSHOT_H
#ifdef _WIN32
#pragma once
#endif

#include <tier0/platform.h>
#include <tier0/utlstring.h>
#include <tier0/utlvector.h>

class FourVectors;
class Vector;

//-----------------------------------------------------------------------------
// Named by what it is: per attribute source arrays for InitFromData and
// AddParticles. Every non-NULL array holds one value per particle and fills
// the particle attribute the field is named after; NULL fields are skipped.
// The field indices argument of AddParticles is an int array in the same
// order ( the snapshot stream of each attribute ).
//-----------------------------------------------------------------------------
struct ParticleSnapshotAttributeData_t
{
	const Vector *m_pXYZ;
	const Vector *m_pPrevXYZ;
	const Vector *m_pNormal;
	const Vector *m_pTintRGB;
	const Vector *m_pBoxMins;
	const Vector *m_pBoxMaxs;
	const Vector *m_pBoxAngles;
	const Vector *m_pHitboxRelativeXYZ;
	const Vector *m_pScratchVec;
	const Vector *m_pScratchVec2;
	const float *m_pRadius;
	const float *m_pForceScale;
	const float *m_pAlpha;
	const float *m_pAlpha2;
	const float *m_pScratchFloat;
	const float *m_pScratchFloat1;
	const float *m_pScratchFloat2;
	const float *m_pCreationTime;
	const float *m_pLifeDuration;
	const float *m_pGlowAlpha;
	const int *m_pSequenceNumber;
	const int *m_pBoxFlags;
	const int *m_pHitboxIndex;
	const int *m_pRopeSegmentID;
};

//-----------------------------------------------------------------------------
// CParticleSnapshot in particles. No virtual destructor before the last slot.
//-----------------------------------------------------------------------------
abstract_class IParticleSnapshot
{
public:
	// One entry per snapshot stream; the mapping must be one-to-one
	struct AttributeMap
	{
		int m_nField;		// snapshot stream index
		int m_nAttribute;	// particle attribute index
	};
	typedef CUtlVector< AttributeMap > AttributeMapVector;

	// Allocates nColumns x nRows x nSlices particles with the mapped streams and sets the
	// particle count to nColumns; false (and an empty snapshot) for a bad mapping
	virtual bool Init( int nColumns, int nRows, int nSlices, const AttributeMapVector &attributeMap ) = 0;
	// Named by what it does: creates one stream for every non-NULL array of data and copies nCount particles
	virtual bool InitFromData( int nCount, const ParticleSnapshotAttributeData_t &data ) = 0;
	// Named by what it does: sets the particle count to zero
	virtual void Clear() = 0;
	// Named by what it does: appends up to nCount particles ( clamped to the free columns ),
	// copying each non-NULL array of data into the stream pFieldIndices gives for it
	virtual int AddParticles( int nCount, const ParticleSnapshotAttributeData_t &data, const int *pFieldIndices ) = 0;

	// Named by what they do: both return the particle count
	virtual int GetParticleCount() = 0;
	virtual int GetNumParticles() = 0;
	virtual int GetNumRows() = 0;
	virtual int GetNumSlices() = 0;

	virtual bool HasAttributeOfType( int nAttribute, int nDataType ) = 0;

	virtual float *ElementPointer( int nAttribute, int nX, int nY, int nZ ) = 0;
	virtual FourVectors *ElementPointer4V( int nAttribute, int nX, int nY, int nZ ) = 0;

	virtual CUtlVector< CUtlString > &GetBoneNameList() = 0;

	// Named by what it does: a counter every change of the snapshot increments
	virtual int GetChangeCount() = 0;

	virtual ~IParticleSnapshot() {}
};

#endif // IPARTICLESNAPSHOT_H
