//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Pathfinding helpers of the game side of the navigation mesh: the recorder of a
//          pathfind and the search wrapper. The pathfind test interface (IPathfindTest) is in
//          navlib/nav_pathfind.h. The include guard carries a prefix: navlib/nav_pathfind.h uses
//          NAV_PATHFIND_H.
//
//=============================================================================//

#ifndef SERVER_NAV_PATHFIND_H
#define SERVER_NAV_PATHFIND_H
#ifdef _WIN32
#pragma once
#endif

#include <functional>

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "navlib/nav_area.h"
#include "navlib/nav_pathfind.h"
#include "mathlib/vectorws.h"
#include "nav_search_bfs.h"

class CNavArea;
class CNavBlock;
class INavSearchNodeProcessor;

namespace NavRecorder
{

//-----------------------------------------------------------------------------
// Records the steps of a pathfind; the only implementation of the game is an empty one. No
// virtual destructor.
//-----------------------------------------------------------------------------
abstract_class IPathfindRecorder
{
public:
	// Start record: start and goal keys (kind byte plus id) and positions, two floats
	virtual void Stub_0( const void *pStart, const void *pStartPos, const void *pGoal, const void *pGoalPos, float flArg1, float flArg2 ) = 0;
	// One pointer
	virtual void Stub_1( const void *pArg ) = 0;
	// One pointer
	virtual void Stub_2( const void *pArg ) = 0;
	// One float, before the search loop
	virtual void Stub_3( float flArg ) = 0;
	// Pointer and float
	virtual void Stub_4( const void *pArg, float flArg ) = 0;
	// Start area rejected by the cost check
	virtual void Stub_5( const void *pArea ) = 0;
	// Start area with a blocking flag
	virtual void Stub_6( const void *pArea ) = 0;
	// Two pointers
	virtual void Stub_7( const void *pArg1, const void *pArg2 ) = 0;
	// One float, at the end
	virtual void Stub_8( float flArg ) = 0;
	virtual void Stub_9() = 0;
	virtual void Stub_10() = 0;
	// Open list ran empty
	virtual void Stub_11( int *pArg1, uint64 nArg2 ) = 0;
	virtual void Stub_12() = 0;
	virtual void Stub_13() = 0;
	// Success or already in the goal area
	virtual void Stub_14( const void *pArg1, const void *pArg2 ) = 0;
	// Three pointers
	virtual void Stub_15( const void *pArg1, const void *pArg2, const void *pArg3 ) = 0;
};

} // namespace NavRecorder

//-----------------------------------------------------------------------------
// Runs a lattice search of the nav mesh with a node processor it owns (CNavBFSLattice creates
// it): for every visited node the processor generates the lattice points around it and the
// wrapper hands each point to the callback of the node's kind until one returns
// NAV_SEARCH_HALT. 176 bytes on Linux, 272 on Windows (the std::function members differ in size).
//-----------------------------------------------------------------------------
abstract_class CNavSearchWrapper
{
public:
	virtual ~CNavSearchWrapper() = 0;

public:
	// The point callbacks, the first one set for the node's kind wins: area, block, then elem (for
	// any node). m_fnOnAreaPoint is a copy of the function the lattice is created with. Named by
	// what they do
	std::function< NavSearchResult_t( const VectorWS &, const CNavArea & ) > m_fnOnAreaPoint;
	std::function< NavSearchResult_t( const VectorWS &, const CNavBlock & ) > m_fnOnBlockPoint;
	std::function< NavSearchResult_t( const VectorWS &, const NavElemBase_t< 1 > & ) > m_fnOnElemPoint;
	// Optional filters (pointers to the caller's functions; null after construction, in the same
	// order of precedence) run on the node before its lattice points: anything but
	// NAV_SEARCH_INCLUDE is returned to the search, and clearing the flag skips the points of the
	// node. No function of these signatures exists in this build. Named by what they do
	const std::function< NavSearchResult_t( const CNavArea &, bool * ) > *m_pfnAreaFilter;
	const std::function< NavSearchResult_t( const CNavBlock &, bool * ) > *m_pfnBlockFilter;
	const std::function< NavSearchResult_t( const NavElemBase_t< 1 > &, bool * ) > *m_pfnElemFilter;
	// The node the search starts from (copied from a constructor argument); when it is empty the
	// search starts from the position
	NavElemBase_t< 1 > m_StartNode;
	// The node processor of the search (CNavSearchNodeProcessor_BFSLattice< NavAreaAdj_t >);
	// the destructor deletes it
	INavSearchNodeProcessor *m_pProcessor;
	// The start position of the search, copied from the constructor argument; when it is not
	// valid the processor's GetStartPos is used
	Vector m_vecStart;
};

#endif // SERVER_NAV_PATHFIND_H
