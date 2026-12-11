#ifndef RESOURCESYSTEM_H
#define RESOURCESYSTEM_H

#pragma once

#include "appframework/iappsystem.h"
#include "resourcefile/resourcetype.h"
#include "tier1/utldelegate.h"
#include "tier0/utlvector.h"
#include "tier0/utlstring.h"
#include "resourcesystem/resourcename.h"
#include "filesystem/iasyncfilesystem2.h"

#include <functional>
#include <memory>

class IResourceUpdater;
class IResourceTypeManager;
class IResourceDataProvider;
class ICodeResourceManifestManager;
class CVDataTypeManager;
class CResourceSystemProfiler;
class IResourceSystemLeakTracker;
class IToolsResourceListener;
class IToolsResourcePreReloadListener;

typedef void ( *FnResourceLoadCompleteCallback_t )( HGameResourceManifest hManifest, void *pUserData );

class IResourceSystem : public IAppSystem
{
public:
	virtual void InstallTypeManager( ResourceType_t nResourceType, IResourceTypeManager *pResourceTypeMgr, const char *pszResourceType, const char *pszPreloadManifest = nullptr ) = 0;
	virtual void InstallNullTypeManager( ResourceType_t nResourceType, const char *pszResourceType ) = 0;
	virtual void Update( int nTimeBudgetNs, ResourceSystemUpdateMode_t nMode ) = 0;
	// Update with a 10 ms budget and mode 0.
	virtual void UpdateSimple() = 0;
	virtual bool HasPendingWork() = 0;
	virtual void RemoveNullTypeManager( ResourceType_t nResourceType ) = 0;
	virtual void RemoveResourceTypeManager( IResourceTypeManager *pResourceTypeMgr ) = 0;
	virtual IResourceTypeManager *GetTypeManager( ResourceType_t nResourceType ) = 0;
	virtual HGameResourceManifest CreateResourceManifest( const char *pszResourceName, ResourceManifestLoadBehavior_t nManifestLoadBehavior, const char *pszManifestName, ResourceManifestLoadPriority_t nLoadPriority ) = 0;
	virtual HGameResourceManifest CreateResourceGroupManifest( const char *pszResourceGroupName, ResourceManifestLoadBehavior_t nManifestLoadBehavior, const char *pszManifestName, ResourceManifestLoadPriority_t nLoadPriority ) = 0;
	virtual HGameResourceManifest CreateResourceRnmdManifest( const char *pszResourceGroupName, ResourceManifestLoadBehavior_t nManifestLoadBehavior, const char *pszManifestName, ResourceManifestLoadPriority_t nLoadPriority ) = 0;
	virtual HGameResourceManifest CreateResourceManifestInternal( const void *pCreateInfo ) = 0;
	virtual void SetManifestCompletionCallback( HGameResourceManifest pGameResourceManifest, FnResourceLoadCompleteCallback_t pfnCallback, void *pUserData ) = 0;
	virtual bool IsManifestLoaded( HGameResourceManifest pGameResourceManifest ) = 0;
	virtual void DestroyResourceManifest( HGameResourceManifest pGameResourceManifest ) = 0;
	virtual const char *GetResourceManifestDebugName( HGameResourceManifest pGameResourceManifest ) = 0;
	virtual void ForceSynchronizationAndBlockUntilManifestLoaded( HGameResourceManifest pGameResourceManifest ) = 0;
	virtual ResourceHandle_t FindOrCreateProceduralResource( CResourceString &pResourceName, const void *pPermanentData, size_t nDataSize ) = 0;
	virtual ResourceHandle_t FindResourceById( ResourceId_t nResourceId, ResourceType_t nType ) = 0;
	virtual void GetAllNamedResourcesByTypeDefault( ResourceType_t nType, CUtlVector< ResourceHandle_t > &pVector, ResourceSystemGetNamedResourcesFlags_t nFlags ) = 0;
	virtual void GetAllNamedResources( CUtlVector< ResourceHandle_t > &pVector, ResourceSystemGetNamedResourcesFlags_t nFlags ) = 0;
	virtual void GetAllNamedResourcesByType( ResourceType_t nType, CUtlVector< ResourceHandle_t > &pVector, ResourceSystemGetNamedResourcesFlags_t nFlags ) = 0;
	// Returns 0 for anonymous and error bindings.
	virtual ResourceId_t ResourceHandleToResourceId( ResourceHandle_t pResourceHandle ) = 0;
	virtual void GetResourceName( ResourceHandle_t pResourceHandle, CBufferString &pResult, bool bAllowHeapAllocation ) = 0;
	virtual void GetResourceName( ResourceHandle_t pResourceHandle, CResourceString &pResult ) = 0;
	virtual ResourceType_t GetResourceType( ResourceHandle_t pResourceHandle ) = 0;
	virtual ResourceHandle_t GetErrorResource( ResourceType_t nResourceType ) = 0;
	virtual const char *GetResourceTypeName( ResourceType_t nResourceType ) = 0;
	virtual void MarkErrorResourcesReloaded() = 0;
	virtual ResourceHandle_t BlockingLoadResourceByName( CResourceString &pResourceName, const char *pszManifestName ) = 0;
	virtual ResourceHandle_t BlockingLoadResourceByNameIntoJustInTimeManifest( CResourceString &pResourceName, const char *pszManifestName ) = 0;
	virtual void FreeJustInTimeManifests() = 0;
	virtual uint32 GetJustInTimeManifestCount() = 0;
	virtual void GetJustInTimeManifestResources( CUtlVector< ResourceHandle_t > &pVector ) = 0;
	virtual bool IsInFrameUpdate() = 0;
	virtual void InstallResourceUpdater( IResourceUpdater *pUpdater ) = 0;
	virtual void UninstallResourceUpdater() = 0;
	virtual const char *GetActualFileName( ResourceHandle_t pResourceHdl, CBufferString &pResult, bool bAllowHeapAllocation ) = 0;
	virtual ResourceStatus_t GetResourceStatus( CResourceString &pResourceName ) = 0;
	virtual ResourceStatus_t GetResourceStatus( ResourceId_t nResourceId ) = 0;
	virtual ResourceStatus_t GetResourceStatus( ResourceHandle_t pResourceHdl ) = 0;
	virtual void RegisterForcedSynchronizationCallback( void *pCallback, void *pParam ) = 0;
	virtual void UnregisterForcedSynchronizationCallback( void *pCallback, void *pParam ) = 0;
	virtual void GetResourcesNamesInManifest( HGameResourceManifest pGameResourceManifest, CUtlVector< CUtlString > &pVector ) = 0;
	virtual void GetAllResourcesInManifestTree( HGameResourceManifest pGameResourceManifest, CUtlVector< ResourceHandle_t > &pVector ) = 0;
	// Slots 56 and 57. Act only in tools mode (IApplication::IsInToolsMode): the listener goes on the
	// list that is told at once or on the one told in the next Update, by its
	// GetResourceNotificationMode; both lists get NotifyResourceStatusChange. Named by the type
	// the game passes (the IToolsResourceListener base of CBodyGameSystem and CAnimGraphGameSystem)
	virtual void RegisterToolsResourceListener( IToolsResourceListener *pListener ) = 0;
	virtual void UnregisterToolsResourceListener( IToolsResourceListener *pListener ) = 0;
	virtual void RegisterAsyncResourceListener( void *pListener ) = 0;
	virtual void UnregisterAsyncResourceListener( void *pListener ) = 0;
	virtual ICodeResourceManifestManager *GetCodeResourceManifestManager() = 0;
	virtual CResourceSystemProfiler *GetResourceSystemProfiler() = 0;
	virtual IResourceSystemLeakTracker *GetLeakTracker() = 0;
	virtual void SetResourceTypeManifestPriority( ResourceType_t nResourceType, ResourceManifestLoadPriority_t nResourceManifestLoadPriority ) = 0;
	virtual void BlockingFinishAllCurrentlyLoadingManifests() = 0;
	virtual bool IsBlockingOnManifestLoad() = 0;
	virtual void SetDebugFlag( int nFlag, bool bValue ) = 0;
	virtual ResourceManifestLoadPriority_t ResolveManifestLoadPriority( ResourceManifestLoadPriority_t nPriority ) = 0;
	virtual CVDataTypeManager *GetVDataTypeManager() = 0;
	virtual bool IsShuttingDown() = 0;
	virtual bool GetDebugFlag( int nFlag ) = 0;
	// Slots 71 and 72. Act only in tools mode; the listeners get NotifyResourcePreReload before a
	// resource is reloaded (the CS2 game passes
	// the IToolsResourcePreReloadListener base of CBodyGameSystem and CAnimGraphGameSystem)
	virtual void RegisterToolsResourcePreReloadListener( IToolsResourcePreReloadListener *pListener ) = 0;
	virtual void UnregisterToolsResourcePreReloadListener( IToolsResourcePreReloadListener *pListener ) = 0;
	virtual void InstallTestFilesystem( void *pTestFS ) = 0;
	virtual void UninstallTestFilesystem( void *pTestFS ) = 0;
	virtual void Lock() = 0;
	virtual void Unlock() = 0;
	virtual bool IsLockedByCurrentThread() = 0;
	virtual void QueueCallbackForNextUpdate( const CUtlDelegate< void () > &callback ) = 0;
	virtual ResourceHandle_t FindOrRegisterResourceByName_Internal( CResourceString &pResourceName, bool bCheckValid ) = 0;
};

DECLARE_TIER2_INTERFACE( IResourceSystem, g_pResourceSystem );

abstract_class IResourceManifestRegistry
{
public:
	virtual void RegisterResourceSystemUser( uint32 *pnFinishedFrameCounter ) = 0;
	virtual void UnregisterResourceSystemUser( uint32 *pnFinishedFrameCounter ) = 0;
	virtual void RegisterNamedManifest( ResourceManifestDesc_t *pDesc ) = 0;
	virtual void UnregisterNamedManifest( ResourceManifestDesc_t *pDesc ) = 0;
};

DECLARE_TIER2_INTERFACE( IResourceManifestRegistry, g_pResourceManifestRegistry );

// Result of IResourceTypeManager::AsyncProcessData or of the async process callback of a data request,
// handed back through IRD_RegisterResourceDataUtils::GetAsyncProcessedResult
abstract_class IAsyncProcessedDataResult
{
public:
	virtual ~IAsyncProcessedDataResult() {}
};

// A read of part of a resource file (IResourceSystemUtils::CreateAsyncResourceDataRequest), shared between the
// type manager and the resource system. Forwards to its IAsyncReadRequest2 while the read exists. No virtual destructor.
abstract_class IAsyncResourceDataRequest
{
public:
	// ASYNC_REQUEST_STATUS_ABORTED once the request was canceled
	virtual AsyncRequestStatus_t GetStatus() const = 0;
	// Named by what it does: the name of the file the data is read from
	virtual const char *GetFileName() const = 0;
	virtual void *GetResultBuffer() const = 0;
	virtual size_t GetResultSize() const = 0;
	// The result buffer stays with the caller when the request is destroyed
	virtual void KeepResultBuffer() = 0;
	// Named by what it does: called once the data is read (and processed), with the request and the processed result
	virtual void SetCompletionCallback( std::function< void( IAsyncResourceDataRequest *, std::unique_ptr< IAsyncProcessedDataResult > ) > &&fnCallback ) = 0;
	// Named by what it does: runs on a job thread before the completion callback; returns whether a function is set
	virtual bool SetAsyncProcessCallback( std::function< std::unique_ptr< IAsyncProcessedDataResult >( IAsyncResourceDataRequest * ) > &&fnProcess ) = 0;
	// Zeroes five timings and returns false when there is no read
	virtual bool GetProfilingInfo( uint64 *pTimes, int nCount ) = 0;
	virtual void Submit() = 0;
	// Named by what it does: the status as text ("STATUS_ABORTED: Request canceled", ...)
	virtual const char *GetStatusString() const = 0;
};

// Hands the resource system's services to the type managers (IResourceTypeManager::Init, LoadStreamingData).
// No virtual destructor.
abstract_class IResourceSystemUtils
{
public:
	virtual void MarkLoadingWorkPending( ResourceHandle_t hResource, bool bPending ) = 0;
	// nMode 1 reads the data from the resource file; pszDebugName names the request in the async spew
	virtual std::shared_ptr< IAsyncResourceDataRequest > CreateAsyncResourceDataRequest( ResourceHandle_t hResource, int64 nDataOffset, int64 nDataSize, int nMode, const char *pszDebugName ) = 0;
	virtual void SubmitAsyncResourceDataRequest( IAsyncResourceDataRequest *pRequest ) = 0;
	virtual bool IsBlockingOnManifestLoad() = 0;
	// Named by what it does: matches each of the nCount pointers against the installed type managers and processes the matches
	virtual void ProcessTypeManagerResources( void *pContext, int nCount, void **ppResources ) = 0;
};

// Manifests declared in code (ResourceManifestDesc_t). No virtual destructor.
abstract_class ICodeResourceManifestManager
{
public:
	virtual bool IsResourceManifestGroupKnown( const char *pszGroupName ) = 0;
	virtual bool IsResourceManifestNamedKnown( const char *pszManifestName ) = 0;
	// Both return the manifest symbol, 0xFFFF when it is unknown
	virtual uint16 GetNamedManifestResources( const char *pszManifestName, CUtlVector< CUtlString > &resources ) = 0;
	virtual uint16 GetGroupManifestResources( const char *pszGroupName, CUtlVector< CUtlString > &resources ) = 0;
	virtual void DisconnectResourceManifestHandles( uint16 nManifest ) = 0;
	virtual void RegisterNamedManifest( ResourceManifestDesc_t *pDesc ) = 0;
	virtual void UnregisterNamedManifest( ResourceManifestDesc_t *pDesc ) = 0;
};

// No virtual destructor
abstract_class IRD_ResourceExtrefUtils
{
public:
	virtual void RegisterResourceExternalReference( ResourceHandle_t hResource, const CResourceName &name, CStrongHandleVoid *pHandle ) = 0;
};

// Passed to IResourceTypeManager::AllocateResource
abstract_class IRD_RegisterResourceDataUtils : public IRD_ResourceExtrefUtils
{
public:
	virtual void SetDataRegistrationFailed() = 0;
	virtual bool IsReloading() = 0;
	virtual void SetFinalResourceData( void *pData ) = 0;
	virtual bool GetDataRegistrationFailed() = 0;
	virtual void *GetFinalResourceData() = 0;
	virtual size_t GetResultBufferSize() = 0;
	virtual IAsyncProcessedDataResult *GetAsyncProcessedResult() = 0;
	// Named by what it does: IAsyncResourceDataRequest::KeepResultBuffer of the data request the resource was read with
	virtual void KeepResultBuffer() = 0;
	// Named by what it does: on a reload, the manager updated the old data in place; the resource keeps its
	// data pointer and the reload is not counted
	virtual void SetDataUpdatedInPlace() = 0;
};

enum ResourceDeallocationType_t : int
{
	RESOURCE_DATA_IS_ERROR = 0,
	RESOURCE_DATA_IS_FALLBACK,
	RESOURCE_DATA_IS_ACTUAL_DATA,
};

// Passed to IResourceTypeManager::DeallocateResource. No virtual destructor.
abstract_class IResourceDeallocatorUtils
{
public:
	virtual void ReleaseControl( const void *pData ) = 0;
	virtual ResourceDeallocationType_t GetDeallocationType() = 0;
	virtual ResourceHandle_t GetResourceHandle() = 0;
	virtual bool IsQueuedReloadDeallocate() = 0;
	virtual const void *GetReleasedData() = 0;
	virtual ResourceId_t GetResourceId() = 0;
	// Named by what it does: true when the data being released was registered by a load that failed (the
	// resource falls back to the error resource)
	virtual bool IsFailedLoadDeallocate() = 0;
};

// IResourceSystem::GetLeakTracker. No virtual destructor.
abstract_class IResourceSystemLeakTracker
{
public:
	virtual void ResourceReferenceLeakTracking_AddRef( ResourceHandle_t hResource, ResourceLeakTrackingGroup_t eGroup, uintp nContext ) = 0;
	virtual void ResourceReferenceLeakTracking_Release( ResourceHandle_t hResource, ResourceLeakTrackingGroup_t eGroup, uintp nContext ) = 0;
	virtual void ResourceReferenceLeakTracking_ReportReferences( ResourceHandle_t hResource ) = 0; // "not supported in this build"
	// Named by what it does: always false in the shipped build
	virtual bool IsLeakTrackingEnabled() = 0;
};

// Installed by the asset system in tools mode (IResourceSystem::InstallResourceUpdater). No virtual destructor.
abstract_class IResourceUpdater
{
public:
	enum UpdateResult_t
	{
		RESOURCE_UP_TO_DATE = 0,
		RESOURCE_REPLACEMENT_DATA_PROVIDED, // *ppData and *pnSize receive a copy of the new data
		RESOURCE_UPDATE_ERROR,
		RESOURCE_UPDATE_ERROR_BUT_FALLBACK_TO_DISK,
	};

	// Named by what it does
	virtual UpdateResult_t UpdateResource( const CBufferString &resourceName, void **ppData, size_t *pnSize ) = 0;
};

enum ResourceLoadType_t : int
{
	RESOURCE_LOAD_INVALID = -1,
	RESOURCE_LOAD_SUCCESS = 0,
	RESOURCE_LOAD_FAIL,
	RESOURCE_LOAD_RELOAD,
	RESOURCE_LOAD_PRE_RELOAD,
};

enum ResourceStreamingType_t : int
{
	RESOURCE_STREAMING_TYPE_NO_DATA = 0,
	RESOURCE_STREAMING_TYPE_HAS_DATA,
	RESOURCE_STREAMING_TYPE_HAS_DATA_ALWAYS_LOAD,
	RESOURCE_STREAMING_TYPE_STREAM_DATA_FROM_ALLOCATE,
};

// Installed per resource type (IResourceSystem::InstallTypeManager). The defaults below are the ones the
// resource system relies on: a manager overrides only what its type needs. No virtual destructor.
class IResourceTypeManager
{
public:
	// Gets the resource system utils; false fails the install
	virtual bool Init( IResourceSystemUtils *pUtils ) { return true; }
	// Named by what it does: first thing RemoveResourceTypeManager calls, before the type's resources are released
	virtual void PrepareForShutdown() {}
	// Called by RemoveResourceTypeManager after the type's resources and its error resource are released
	virtual void Shutdown() {}
	// Asked once at install
	virtual void *GetErrorResource() { return nullptr; }
	// Asked once at install
	virtual bool NeedsFrameUpdate() const { return false; }
	virtual void FrameUpdate( int nFinishedFrameCount ) {}
	// Named by what it does: asked once at install; true makes the loader call ResourceLoaded for every
	// resource of the type as soon as its data is registered, before the finalize step
	virtual bool RequiresResourceLoadedCall() const { return false; }
	// Named by what it does
	virtual void ResourceLoaded( ResourceHandle_t hResource, ResourceLoadType_t nLoadType ) {}
	// Asked once at install
	virtual bool RequiresFinalizeResourceCall() const { return false; }
	virtual void FinalizeResource( ResourceHandle_t hResource, ResourceLoadType_t nLoadType ) {}
	virtual ResourceStreamingType_t GetStreamingType() const { return RESOURCE_STREAMING_TYPE_NO_DATA; }
	virtual int GetNonStreamingDataLoadSize( ResourceHandle_t hResource, bool bIsReloading ) const { return -1; }
	virtual void LoadStreamingData( ResourceHandle_t hResource, IResourceSystemUtils *pUtils ) {}
	virtual void AllocateResource( ResourceHandle_t hResource, ResourceId_t nId, const ResourceFileHeader_t *pHeader, IRD_RegisterResourceDataUtils *pUtils ) {}
	virtual void DeallocateResource( void *pData, IResourceDeallocatorUtils *pUtils ) {}
	virtual void NotifyResourceWithWorkPendingLoadCancelled( ResourceHandle_t hResource, void *pData ) {}
	// Asked once at install
	virtual bool UsesData() const { return true; }
	virtual bool MemoryMappedFileDataIsAcceptable() const { return true; }
	virtual bool WantsAsyncProcessData() const { return false; }
	virtual std::unique_ptr< IAsyncProcessedDataResult > AsyncProcessData( ResourceHandle_t hResource, const ResourceFileHeader_t *pHeader ) { return nullptr; }
	// Named by what it does: asked at install and before every PostUpdate call; the resource system makes
	// that call to the vdata type manager only, when it flushes its queues
	virtual bool RequiresPostUpdateCall() const { return false; }
	// Named by what it does: the vdata type manager sends the change notifications it has queued
	virtual void PostUpdate() {}
	// Named by what they do: called on every installed manager before and after the resource system
	// releases the resources whose last reference went away
	virtual void OnBeginReleaseResources() {}
	virtual void OnEndReleaseResources() {}
};

#endif // RESOURCESYSTEM_H
