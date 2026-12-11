//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Reference counted array with its elements in the same allocation
//
//=============================================================================//

#ifndef UTLSHAREDARRAY_H
#define UTLSHAREDARRAY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/threadtools.h"

//-----------------------------------------------------------------------------
// A reference count and an element count, followed by the elements. The
// allocation belongs to the module that created the array: the holder of the
// last reference returns it there when Release() reaches zero.
//-----------------------------------------------------------------------------
template < class T >
class CUtlSharedArray
{
public:
	int32 AddRef() { return ThreadInterlockedIncrement( &m_nRefCount ); }
	int32 Release() { return ThreadInterlockedDecrement( &m_nRefCount ); }

	int Count() const { return m_nElementCount; }

	T *Base() { return reinterpret_cast< T * >( this + 1 ); }
	const T *Base() const { return reinterpret_cast< const T * >( this + 1 ); }

	T &operator[]( int i ) { return Base()[ i ]; }
	const T &operator[]( int i ) const { return Base()[ i ]; }

private:
	int32 volatile m_nRefCount;
	int32 m_nElementCount;
};

#endif // UTLSHAREDARRAY_H
