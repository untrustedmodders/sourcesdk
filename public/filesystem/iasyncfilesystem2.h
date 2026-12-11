//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Threaded asynchronous file reads and writes
//
//===========================================================================//

#ifndef FILESYSTEM_IASYNCFILESYSTEM2_H
#define FILESYSTEM_IASYNCFILESYSTEM2_H
#ifdef _WIN32
#pragma once
#endif

#include <functional>
#include <memory>

#include "appframework/iappsystem.h"
#include "tier0/bufferstring.h"
#include "filesystem/imemorymappedfile.h"

typedef CBufferStringN< 200 > CPathBufferString;

enum AsyncRequestStatus_t
{
	ASYNC_REQUEST_ERROR_BADREQUEST = -7,
	ASYNC_REQUEST_ERROR_READING = -6,
	ASYNC_REQUEST_ERROR_NOMEMORY = -5,
	ASYNC_REQUEST_ERROR_FILEOPEN = -4,
	ASYNC_REQUEST_STATUS_ABORTED = -3,
	ASYNC_REQUEST_STATUS_PENDING = -2,
	ASYNC_REQUEST_STATUS_UNDEFINED = -1,
	ASYNC_REQUEST_OK = 0,
};

enum AsyncRequestPriority_t
{
	ASYNC_REQUEST_PRIORITY_INVALID = -1,
	ASYNC_REQUEST_PRIORITY_LOW = 0,
	ASYNC_REQUEST_PRIORITY_MEDIUM = 1,
	ASYNC_REQUEST_PRIORITY_HIGH = 2,
	ASYNC_REQUEST_PRIORITY_IMMEDIATE = 3,
	ASYNC_REQUEST_PRIORITY_COUNT = 4,
	ASYNC_REQUEST_PRIORITY_DEFAULT = ASYNC_REQUEST_PRIORITY_MEDIUM,
};

// A queued read, built by IAsyncFileSystem2::IReadRequestBuilder::Build
abstract_class IAsyncReadRequest2
{
public:
	virtual ~IAsyncReadRequest2() {}

	virtual void *GetResultBuffer() const = 0;
	virtual size_t GetResultSize() const = 0;
	// The result buffer stays with the caller when the request is destroyed
	virtual void KeepResultBuffer() = 0;
	virtual void Submit() = 0;
	virtual bool IsComplete() const = 0;
	virtual void Cancel( bool bRunCallback ) = 0;
	virtual bool WasCanceled() const = 0;
	virtual AsyncRequestPriority_t GetPriority() const = 0;
	virtual bool SetPriority( AsyncRequestPriority_t priority ) = 0;
	// Zeroes five timings and returns false in this build
	virtual bool GetProfilingInfo( uint64 *pTimes, int nCount ) = 0;

	const char *GetFileName() const { return m_fileName.Get(); }
	const char *GetPathId() const { return m_szPathID; }

protected:
	const CPathBufferString m_fileName;
	const char *const m_szPathID;
};

// A queued write, built by IAsyncFileSystem2::IWriteRequestBuilder::Build
abstract_class IAsyncWriteRequest2
{
public:
	virtual ~IAsyncWriteRequest2() {}

	virtual void Submit() = 0;
	virtual bool IsComplete() const = 0;
	virtual AsyncRequestStatus_t GetStatus() const = 0;
	virtual AsyncRequestPriority_t GetPriority() const = 0;
	virtual bool SetPriority( AsyncRequestPriority_t priority ) = 0;
	// Zeroes five timings and returns false in this build
	virtual bool GetProfilingInfo( uint64 *pTimes, int nCount ) = 0;

	const char *GetFileName() const { return m_fileName.Get(); }
	const char *GetPathId() const { return m_szPathID; }

protected:
	const CPathBufferString m_fileName;
	const char *const m_szPathID;
};

// Runs the callbacks of the requests built with it, on the thread that calls ProcessResults
abstract_class IIOCompletionQueue
{
public:
	virtual ~IIOCompletionQueue() {}

	// Runs the callbacks of at most nMaxResults finished requests; nothing for nMaxResults <= 0
	virtual void ProcessResults( int nMaxResults ) = 0;
};

abstract_class IAsyncFileSystem2 : public IAppSystem
{
public:
	typedef std::function< void( IAsyncReadRequest2 *, AsyncRequestStatus_t ) > ReadCallback_t;
	typedef std::function< void( IAsyncWriteRequest2 *, AsyncRequestStatus_t ) > WriteCallback_t;

	// Collects the parameters of a read; Build queues nothing until the request is submitted
	class IReadRequestBuilder
	{
	public:
		typedef IReadRequestBuilder This;

		virtual ~IReadRequestBuilder() {}
		virtual std::shared_ptr< IAsyncReadRequest2 > Build() = 0;

		This *SetReadBytes( size_t nBytes ) { m_nReadBytes = nBytes; return this; }
		size_t GetReadBytes() const { return m_nReadBytes; }
		This *SetReadOffset( int64 nOffset ) { m_nReadOffset = nOffset; return this; }
		int64 GetReadOffset() const { return m_nReadOffset; }
		This *SetAllowMemoryMap( bool bAllow ) { m_bAllowMemoryMap = bAllow; return this; }
		bool GetAllowMemoryMap() const { return m_bAllowMemoryMap; }
		This *SetPreferMemoryMap( bool bPrefer ) { m_bPreferMemoryMap = bPrefer; return this; }
		bool GetPreferMemoryMap() const { return m_bPreferMemoryMap; }
		This *SetPriority( AsyncRequestPriority_t priority ) { m_priority = priority; return this; }
		AsyncRequestPriority_t GetPriority() const { return m_priority; }
		This *SetMoveToFrontOfQueue( bool bFront ) { m_bFrontOfQueue = bFront; return this; }
		bool GetMoveToFrontOfQueue() const { return m_bFrontOfQueue; }
		This *SetTextMode( bool bTextMode ) { m_bTextMode = bTextMode; return this; }
		bool GetTextMode() const { return m_bTextMode; }
		bool GetProfilingForRequest() const { return m_bProfile; }
		This *SetResultBuffer( void *pBuffer, size_t nSize ) { m_pResultBuffer = pBuffer; m_nResultBufferSize = nSize; return this; }
		void *GetResultBuffer() const { return m_pResultBuffer; }
		size_t GetResultBufferSize() const { return m_nResultBufferSize; }
		This *SetCompletionQueue( IIOCompletionQueue *pQueue ) { m_pCompletionQueue = pQueue; return this; }
		IIOCompletionQueue *GetCompletionQueue() const { return m_pCompletionQueue; }
		This *SetCallback( const ReadCallback_t &callback ) { m_callback = callback; return this; }

	protected:
		bool m_bProfile;
		bool m_bAllowMemoryMap;
		bool m_bPreferMemoryMap;
		bool m_bTextMode;
		bool m_bFrontOfQueue;
		int64 m_nReadOffset;
		size_t m_nReadBytes;
		void *m_pResultBuffer;
		size_t m_nResultBufferSize;
		AsyncRequestPriority_t m_priority;
		IIOCompletionQueue *m_pCompletionQueue;
		ReadCallback_t m_callback;
	};

	// Collects the parameters of a write
	class IWriteRequestBuilder
	{
	public:
		typedef IWriteRequestBuilder This;

		virtual ~IWriteRequestBuilder() {}
		virtual std::shared_ptr< IAsyncWriteRequest2 > Build() = 0;

		This *SetPriority( AsyncRequestPriority_t priority ) { m_priority = priority; return this; }
		AsyncRequestPriority_t GetPriority() const { return m_priority; }
		This *SetProfilingForRequest( bool bProfile ) { m_bProfile = bProfile; return this; }
		bool GetProfilingForRequest() const { return m_bProfile; }
		This *SetTextMode( bool bTextMode ) { m_bTextMode = bTextMode; return this; }
		bool GetTextMode() const { return m_bTextMode; }
		This *SetAppend( bool bAppend ) { m_bAppend = bAppend; return this; }
		bool GetAppend() const { return m_bAppend; }
		// Called with the data pointer when the write no longer needs it
		This *SetFreeBufferCallback( const std::function< void( const void * ) > &freeBuffer ) { m_freeBuffer = freeBuffer; return this; }
		This *SetCallback( const WriteCallback_t &callback ) { m_callback = callback; return this; }

	protected:
		bool m_bProfile;
		bool m_bTextMode;
		bool m_bAppend;
		AsyncRequestPriority_t m_priority;
		WriteCallback_t m_callback;
		std::function< void( const void * ) > m_freeBuffer;
	};

	// Wakes, joins and destroys the I/O service threads.
	virtual void SuspendAsyncIO() = 0;

	// Starts the I/O service threads again.
	virtual void ResumeAsyncIO() = 0;

	// Waits until every I/O service thread has finished the requests queued before the call.
	virtual void FinishAsyncIO() = 0;

	// Named by what it does: like FinishAsyncIO for the requests under pFullPathPrefix, then calls fnCallback.
	virtual void BarrierForPath( const char *pFullPathPrefix, const std::function< void() > &fnCallback ) = 0;

	// FinishAsyncIO in this implementation.
	virtual void FinishAsyncWrites() = 0;

	virtual void AbortAllAsyncIO() = 0;

	// Blocks until the request has completed.
	virtual void BlockUntilComplete( std::shared_ptr< IAsyncReadRequest2 > pRequest ) = 0;
	virtual void BlockUntilComplete( std::shared_ptr< IAsyncWriteRequest2 > pRequest ) = 0;

	virtual std::unique_ptr< IReadRequestBuilder > NewReadRequest( const char *pFileName, const char *pPathID ) = 0;
	virtual std::unique_ptr< IWriteRequestBuilder > NewWriteRequest( const char *pFileName, const char *pPathID, const void *pData, size_t nDataSize ) = 0;
	virtual std::unique_ptr< IIOCompletionQueue > CreateCompletionQueue() = 0;

	// Request buffer allocation through the global allocator.
	virtual void *AllocateBuffer( size_t nSize ) = 0;
	virtual void ReleaseBuffer( void *pBuffer ) = 0;
};

#endif // FILESYSTEM_IASYNCFILESYSTEM2_H
