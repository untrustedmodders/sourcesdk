//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The quaternion of the physics interfaces.
//
//=============================================================================//

#ifndef VPHYSICS2_QUAT_H
#define VPHYSICS2_QUAT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "mathlib/fltx4.h"

//-----------------------------------------------------------------------------
// Four packed floats (x, y, z, w) in one SIMD register, 16-byte aligned. The
// bodies, joints and shadow controllers take and return their orientations
// in this form; it converts to and from Quaternion.
//
// It has to stay trivially copyable: that decides how it is returned by value.
//-----------------------------------------------------------------------------
class Quat
{
public:
	Quat() = default;
	Quat( fltx4 q ) : m_q( q ) {}
	Quat( const Quaternion &q ) : m_q( _mm_loadu_ps( q.Base() ) ) {}

	operator Quaternion() const
	{
		Quaternion q;
		_mm_storeu_ps( q.Base(), m_q );
		return q;
	}

	fltx4 m_q;
};

#endif // VPHYSICS2_QUAT_H
