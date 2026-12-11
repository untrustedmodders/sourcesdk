//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Receipt of a registration: releasing the last reference undoes it
//
//===========================================================================//

#ifndef RECEIPT_H
#define RECEIPT_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/refcount.h"
#include "tier0/smartptr.h"

//-----------------------------------------------------------------------------
// Returned by the AddListener style methods. The concrete receipt keeps a reference to the
// object the listener was added to and removes the listener again in its destructor, so the
// listener stays registered as long as the caller holds the receipt.
//-----------------------------------------------------------------------------
class CReceipt : public CMutableRefCounted< CMutableRefCountBase< CRefMT > >
{
public:
	virtual ~CReceipt() {}
};

#endif // RECEIPT_H
