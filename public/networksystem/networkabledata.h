#ifndef NETWORKABLEDATA_H
#define NETWORKABLEDATA_H

#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "networksystem/inetworkserializer.h"
#include "tier1/utldelegate.h"

class bf_read;
class bf_write;
class CUtlString;
class CSchemaClassInfo;
struct NetworkFieldSerializer_t;
struct NetworkUnserializerInfo_t;
struct FieldMetaInfo_t;

enum NetworkableDataType_t
{
	NET_DATA_TYPE_INVALID = 0,
	NET_DATA_TYPE_INT64,
	NET_DATA_TYPE_UINT64,
	NET_DATA_TYPE_FLOAT32,
	NET_DATA_TYPE_FLOAT64,
	NET_DATA_TYPE_STRING,
	NET_DATA_TYPE_BINARY_BLOCK,
	NET_DATA_TYPE_BOOL,
	NET_DATA_TYPE_COUNT
};

// Returned by the field serializer callbacks
enum NetworkFieldResult_t
{
	NET_FIELD_FAILED = 0,
	NET_FIELD_OK,
};

// A field value in its network form, between the field serializer and the encoder
struct NetworkableData_t
{
	union
	{
		bool m_bVal;
		int64 m_iVal64;
		uint64 m_uVal64;
		float m_flVal32[ 7 ]; // m_nNumComponents floats
		double m_flVal64;
		const char *m_pString;
		const void *m_pBuffer;
	};

	// Storage the string and binary block decoders read into
	void *m_pScratchBuf;
	int m_nNumComponents;
	NetworkableDataType_t m_nType;
};

// What a field serializer gets for one field of one object
struct NetworkSerializerInfo_t
{
	const NetworkFieldSerializer_t *m_pFieldInfo;
	const byte *m_pSerializerData; // The serializer's part of NetworkFieldSerializer_t::m_pSerializerData
	const void *m_pStructBase; // Object that owns the field
	const void *m_pFieldData; // The field itself
	NetworkSerializationMode_t m_nMode;
	int m_nObjectId;
};

typedef NetworkFieldResult_t ( *NetworkFieldSerializeCB )( const NetworkSerializerInfo_t &info, int nElement, NetworkableData_t *pData );
typedef NetworkFieldResult_t ( *NetworkFieldUnserializeCB )( const NetworkUnserializerInfo_t &info, int nElement, NetworkableData_t *pData );

typedef NetworkFieldResult_t ( *NetworkFieldSerializeBufferCB )( const NetworkSerializerInfo_t &info, bf_write &buf, int *pnCount, const void **ppData, bool bFlag );
// pfnDeallocateElement is set for arrays of pointers only: it frees an element through the class info of the field type
typedef NetworkFieldResult_t ( *NetworkFieldUnserializeBufferCB )( const NetworkUnserializerInfo_t &info, bf_read &buf, int *pnCount, void **ppData, bool bFlag, const CUtlDelegate< void ( void * ) > *pfnDeallocateElement );

// The field info the callbacks get is the networked field itself
typedef uint ( *NetworkFieldInfoCB )( const NetworkFieldSerializer_t &fieldInfo );
typedef bool ( *NetworkFieldMetaInfoCB )( const FieldMetaInfo_t &metaInfo, const CSchemaClassInfo *pClassInfo, const NetworkFieldSerializer_t &fieldInfo, void *pSerializerData );
typedef bool ( *NetworkableDataCB )( const NetworkableData_t *pData, CUtlString &out );
typedef const char *( *NetworkFieldSerializerNameCB )();

#endif // NETWORKABLEDATA_H
