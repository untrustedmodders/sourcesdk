//===== Copyright (c) 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: Animation groups: the resource that collects the animations and sequence groups
//          of a model
//
//===========================================================================//

#ifndef ANIMATIONGROUP_H
#define ANIMATIONGROUP_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "tier0/refcount.h"
#include "tier0/smartptr.h"
#include "tier0/bufferstring.h"
#include "tier0/utlstring.h"
#include "tier0/utlvector.h"
#include "tier0/utlhashtable.h"
#include "resourcefile/resourcetype.h"
#include "resourcesystem/resourcehandle.h"
#include "schemasystem/schematypes.h"

#include "schemacompiler/schemaon.h"

class CAnimBone;
class CAnimData;
class CAnimDataChannelDesc;
class CAnimUser;
class CAnimationGroup;
class CAnimationGroupResource;
class CAnimationResource;
class CSequenceGroupData;
class CSequenceGroupResource;
class CStrongHandleVoid;
struct ResourceFileHeader_t;

template < class T > class CEmbeddedIntrospectedOrKV3BlockHelper;

class InfoForResourceTypeCAnimData
{
public:
	using RuntimeClass_t = CAnimData;
};

class InfoForResourceTypeCAnimationGroup
{
public:
	using RuntimeClass_t = CAnimationGroup;
};

class InfoForResourceTypeCSequenceGroupData
{
public:
	using RuntimeClass_t = CSequenceGroupData;
};

// The bones, users, morphs and data channels the animations of a group are keyed on
schema class CAnimKeyData
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	CBufferString m_name;
	CUtlVector< CAnimBone > m_boneArray;
	CUtlVector< CAnimUser > m_userArray;
	CUtlVector< CBufferString > m_morphArray;
	int32 m_nChannelElements;
	CUtlVector< CAnimDataChannelDesc > m_dataChannelArray;
};

//-----------------------------------------------------------------------------
// The data of an animation group resource. The *_Handle members are what the resource holds;
// the members without the suffix are built from them when the group is initialised.
//-----------------------------------------------------------------------------
schema class CAnimationGroup : public CRefCounted<>
{
public:
	TYPEMETA( MGetKV3ClassDefaults );

	virtual SchemaMetaInfoHandle_t< CSchemaClassInfo > Schema_DynamicBinding();

	uint32 m_nFlags;
	CBufferString m_name;
	// Owned, one per entry of m_localHAnimArray_Handle
	noschema CUtlVector< CAnimationResource * > m_localHAnimArray;
	// Owned, one per entry of m_includedGroupArray_Handle
	noschema CUtlVector< CAnimationGroupResource * > m_includedGroupArray;
	// Owned
	noschema CSequenceGroupResource *m_directHSeqGroup;
	CUtlVector< CStrongHandle< InfoForResourceTypeCAnimData > > m_localHAnimArray_Handle; META( MKV3TransferName = "m_localHAnimArray" );
	CUtlVector< CStrongHandle< InfoForResourceTypeCAnimationGroup > > m_includedGroupArray_Handle; META( MKV3TransferName = "m_includedGroupArray" );
	CStrongHandle< InfoForResourceTypeCSequenceGroupData > m_directHSeqGroup_Handle; META( MKV3TransferName = "m_directHSeqGroup" );
	CAnimKeyData m_decodeKey;
	CUtlVector< CBufferString > m_szScripts;
	CUtlVector< CStrongHandleVoid > m_AdditionalExtRefs;
	// Set once the members without the _Handle suffix are built
	noschema bool m_bInitialized;
};

//-----------------------------------------------------------------------------
// The runtime object IAnimationSystem hands out for an animation group: a reference counted
// wrapper of the group data and its name
//-----------------------------------------------------------------------------
class CAnimationGroupResource : public CRefCounted<>
{
public:
	CSmartPtr< CAnimationGroup > m_pAnimationGroupResourceData;
	CUtlString m_Name;
};

// Context of converting old resource data into animation groups: remembers the sub-resources
// already registered so that each is registered once
struct CConvertOldDiskCtx
{
	CUtlHashtable< const ResourceBindingBase_t * > m_HandledSubResources;
};

// The animation blocks embedded in a model resource, passed to
// IAnimationSystem::CreateAnimationGroupFromEmbeddedBlocks
struct EmbeddedAnimInfo_t
{
	ResourceHandle_t m_hRootResource;
	ResourceId_t m_RootResourceId;
	const ResourceFileHeader_t *m_pResourceHeader;
	const char *m_pAnimDebugName;
	CConvertOldDiskCtx *m_pConvertCtx;
	CEmbeddedIntrospectedOrKV3BlockHelper< CAnimationGroup > *m_pAnimGroupHandler;
	CEmbeddedIntrospectedOrKV3BlockHelper< CAnimData > *m_pAnimDataHandler;
	CEmbeddedIntrospectedOrKV3BlockHelper< CSequenceGroupData > *m_pSeqGroupHandler;
};

#include "schemacompiler/schemaoff.h"

#endif // ANIMATIONGROUP_H
