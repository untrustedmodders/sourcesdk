//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: A file mapped into memory (IFileSystem::CreateMemoryMap)
//
//===========================================================================//

#ifndef FILESYSTEM_IMEMORYMAPPEDFILE_H
#define FILESYSTEM_IMEMORYMAPPEDFILE_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/threadtools.h"

enum MemoryMappedFileFlags_t
{
	MMF_READ = 1,
	MMF_WRITE = 2,
};

// Reference counted; the last Release calls ReachedZeroReferences, which unmaps the view and deletes the object.
abstract_class IMemoryMappedFile
{
public:
	virtual ~IMemoryMappedFile() {}

	// Copies nSize bytes of pData to nOffset of the mapping; false when the file was not mapped with MMF_WRITE
	virtual bool WriteToContents( size_t nOffset, const void *pData, size_t nSize ) = 0;

	uint32 AddRef() { return ++m_nRefCount; }
	uint32 Release()
	{
		uint32 nRefCount = --m_nRefCount;
		if ( nRefCount == 0 )
			ReachedZeroReferences();
		return nRefCount;
	}

	const void *GetMappedMemory() const { return m_pMappedMemory; }
	size_t GetMappedSize() const { return m_nMappedSize; }
	MemoryMappedFileFlags_t GetFlags() const { return m_nFlags; }

protected:
	virtual void ReachedZeroReferences() = 0;

	void *m_pMappedMemory;
	size_t m_nMappedSize;
	MemoryMappedFileFlags_t m_nFlags;
	CInterlockedUInt m_nRefCount;
};

#endif // FILESYSTEM_IMEMORYMAPPEDFILE_H
