//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The query interface the particle system calls back into the game with.
//
//=============================================================================//

#ifndef IPARTICLESYSTEMQUERY_H
#define IPARTICLESYSTEMQUERY_H
#ifdef _WIN32
#pragma once
#endif

#include "tier0/platform.h"
#include "mathlib/fltx4.h"

class Vector;
class Color;
class CUtlString;
struct matrix3x4_t;
class CTransform;
class CEntityHandle;
class CGameTrace;
class CUtlStringToken;
class IParticleCollection;
class ISceneWorld;
class CHitBoxSet;
class FourRays;
class FourVectors;
struct LightDesc_t;
struct AABB_t;
struct RayTracingResult;
struct ModelHitBoxInfo_t;
struct ParticleModelQueryInfo_t;
struct ParticleProjectedTextureInfo_t;
struct HProjectedTexture__;
struct HDeferredLight__;

//-----------------------------------------------------------------------------
// What the particle system asks the game: the game module hands one query object per world to the particle
// systems of that world (CParticleSystemQueryGameSystem). 101 methods; the server's implementation answers
// almost every query with a constant, the client's does the work. The particle library has a default
// implementation of its own that the operators compare against before calling. The Stub_ methods are named
// by their slot; what the server and the client do with each, and which operators call it, is noted.
//-----------------------------------------------------------------------------
abstract_class IParticleSystemQuery
{
public:
	// Named by what it does: the transform of the entity behind the handle (an identity transform without one, and in the server).
	virtual CTransform GetEntityTransform( CEntityHandle hEntity ) = 0;

	// The client writes a pointer it finds through the entity of a scene object (null when there is none);
	// the server writes null to its pointer argument.
	virtual void Stub_1() = 0;

	// Named by what it does: the token of the query's world (the member at offset 8), in the server and in the
	// client.
	virtual uint32 GetWorldToken() const = 0;

	// The light colour at a point (the client samples the lighting of the query's world; white in the server
	// and in the editor worlds).
	virtual void GetLightingAtPoint( const Vector &vecOrigin, Color &tint ) = 0;

	// A line trace for the particle operators that collide with or snap to the world. nCollisionGroup is
	// what GetCollisionGroupFromName returned; nFilterFlags is a byte the trace filter keeps next to it.
	virtual void TraceLine( const Vector &vecAbsStart, const Vector &vecAbsEnd, CEntityHandle hIgnoreEntity, uint64 nInteractsWith,
		uint8 nCollisionGroup, uint8 nFilterFlags, CGameTrace *pTrace ) = 0;

	// Writes one bool per point: inside a hitbox of the model at a control point. pHitBoxes describes the
	// boxes (the model's own, or a list of 80-byte box entries); pPointQuery is { control point, number of
	// points, bounding box only }. The server returns false.
	virtual bool ArePointsInControllingObjectHitBoxes( IParticleCollection *pParticles, const void *pHitBoxes, const void *pPointQuery,
		const Vector *pPoints, bool *pResults ) = 0;

	// 0 for "PRECIPITATION", 1 for "PRECIPITATIONBLOCKER" (case-insensitive), 0 for anything else.
	virtual int GetRayTraceEnvironmentFromName( const char *pszRtEnvName ) = 0;

	// The client returns the bounds of one object of a ray trace environment (the precipitation entities, the
	// blockers, or the environments the client builds), drawing them when debugging; the server returns
	// Named by what it does: the bounds of object nObject of ray trace environment nEnvironment (0 the precipitation entities), drawn when debugging; empty bounds in the server. Called by the ray trace environment cull initializer.
	virtual AABB_t GetRayTraceEnvironmentObjectBounds( int nEnvironment, int nObject ) = 0;

	// NONE, DEBRIS, INTERACTIVE, NPC, ACTOR and PASSABLE to their collision group; 4 for anything else.
	virtual int GetCollisionGroupFromName( const char *pszName ) = 0;

	// For each input point the closest hitbox of the model at a control point: its index and the point
	// relative to it. The server clears the outputs.
	virtual void GetClosestControllingObjectHitBox( IParticleCollection *pParticles, int nControlPointNumber, int nNumPtsIn, float flBBoxScale,
		Vector *pPntsIn, Vector *pHitBoxRelativeCoordOut, int *pHitBoxIndexOut, int nDesiredHitbox, const char *pszHitboxSetName ) = 0;

	// The transforms of the hitboxes of a hitbox set of the model at a control point; returns how many were
	// written. The server returns 0.
	virtual int GetControllingObjectHitBoxTransforms( IParticleCollection *pParticles, int nControlPointNumber, const CHitBoxSet *pHitBoxSet,
		int nBufSize, CTransform *pTransformsOut ) = 0;

	// The client does what GetControllingObjectHitBoxTransforms does for the entity behind a handle instead
	// Named by what it does: what GetControllingObjectHitBoxTransforms does, for the entity behind a handle; returns how many were written. The server returns 0.
	virtual int GetEntityHitBoxTransforms( CEntityHandle hEntity, const CHitBoxSet *pHitBoxSet, int nBufSize, CTransform *pTransformsOut ) = 0;

	// One box entry per bone of the model at a control point (a box of +-8 units at the bone); returns how
	// many were written. The server returns 0.
	virtual int GetControllingObjectBoneInfo( IParticleCollection *pParticles, int nControlPointNumber, int nBufSize,
		ModelHitBoxInfo_t *pHitBoxOutputBuffer ) = 0;

	// The client does what GetControllingObjectBoneInfo does for the entity behind a handle; the server
	// Named by what it does: what GetControllingObjectBoneInfo does, for the entity behind a handle (an 80-byte box of +-8 units per bone); returns how many were written. The server returns 0.
	virtual int GetEntityBoneInfo( CEntityHandle hEntity, int nBufSize, ModelHitBoxInfo_t *pHitBoxOutputBuffer ) = 0;

	// The client fills a box list (count at offset 28, 80-byte entries at offset 40) from the physics shapes
	// Named by what it does: fills a box list (count at offset 28, 80-byte entries at offset 40) from the physics shapes of the entity at a control point and returns the count; the server returns 0.
	virtual int GetControllingObjectPhysicsHitBoxes( IParticleCollection *pParticles, int nControlPointNumber, void *pHitBoxes ) = 0;

	// The oriented bounds of the entity at a control point, relative to the control point; zero in the server.
	virtual void GetControllingObjectOBBox( IParticleCollection *pParticles, int nControlPointNumber, Vector &vecMin, Vector &vecMax ) = 0;

	// Traces four rays against a ray trace environment of the client. Empty in the server.
	virtual void TraceAgainstRayTraceEnv( int nEnvNumber, const FourRays &rays, fltx4 TMin, fltx4 TMax, RayTracingResult *pResult,
		int nSkipId ) const = 0;

	// The position of a player (the entity behind the handle, else the local player): 0 its origin, 1 the
	// centre of its bounds, 2 its eyes. Also in the server.
	virtual Vector GetLocalPlayerPos( CEntityHandle hPlayer, int nPositionType ) = 0;

	// The client returns a direction of the player behind a handle (or of the local player), ( 0, 0, 1 )
	// without one; the server does the same with its players.
	virtual void Stub_18() = 0;

	// The client returns the eye transform of the player behind a handle (or of the local player), with or
	// without the eye angles; the server does the same with its players. Called by the operator that moves a
	// Named by what it does: the eye transform of the player behind the handle (or of the local player), with or without the eye angles; the server does the same with its players. Called by the operator that moves a control point to the player.
	virtual CTransform GetPlayerEyeTransform( CEntityHandle hPlayer, bool bUseEyeAngles ) = 0;

	// The client returns the entity handle of the object at a control point (the world trace operators pass
	// Named by what it does: the entity handle of the object at a control point (the world trace operators pass it to TraceLine to ignore it); the server returns 0.
	virtual CEntityHandle GetControllingObjectHandle( IParticleCollection *pParticles, int nControlPointNumber ) = 0;

	// The client writes the transform of the entity behind a handle as a 3x4 matrix and returns true; the
	// Named by what it does: writes the transform of the entity behind the handle as a 3x4 matrix and returns true; the server returns false. Called by the world trace constraint.
	virtual bool GetEntityTransformMatrix( CEntityHandle hEntity, matrix3x4_t *pMatrix ) = 0;

	// The client converts a point into the space of the entity behind a handle and returns true; the server
	// Named by what it does: converts a point into the space of the entity behind the handle and returns true; the server returns false. Called by the world trace constraint.
	virtual bool TransformPointToEntitySpace( CEntityHandle hEntity, const Vector &vecPoint, Vector *pLocalPoint ) = 0;

	// The activity of a model by name; -1 in the server and in the client.
	virtual int GetActivityNumber( void *pModel, const char *pszActivityName ) = 0;

	// The sequence the model at a control point plays, and its rate in *pflRate when that is positive; -1
	// without a model.
	virtual int GetSequenceFromModel( IParticleCollection *pParticles, int nControlPointNumber, float *pflRate ) = 0;

	// The scale of the entity at a control point; 1 without one.
	virtual float GetScaleFromCPObject( IParticleCollection *pParticles, int nControlPointNumber ) = 0;

	// How much of a point the camera of the query's world sees.
	virtual float GetPointVisibilityPercentage( Vector &vecPos, float &flRadius ) = 0;

	// The client does what GetModelFromCPObject does for the entity behind a handle; the server writes null
	// Named by what it does: what GetModelFromCPObject does, for the entity behind a handle (a default model without one); the server writes null and -1.
	virtual void GetModelFromEntity( CEntityHandle hEntity, int nIgnored, bool bIgnored, ParticleModelQueryInfo_t *pInfo ) = 0;

	// The model and the skeleton of the entity at a control point (a default model without one). The game
	// ignores nIgnored and bIgnored. The server writes null and -1.
	virtual void GetModelFromCPObject( IParticleCollection *pParticles, int nControlPointNumber, int nIgnored, bool bIgnored,
		ParticleModelQueryInfo_t *pInfo ) = 0;

	// The client returns an object from the entity at a control point (under the entity lock); the server
	// returns 0.
	virtual void Stub_29() = 0;

	// Creates or updates the projected texture of a projected texture renderer.
	virtual void UpdateProjectedTexture( const ParticleProjectedTextureInfo_t &info, HProjectedTexture__ *&hTexture ) = 0;

	// Releases a projected texture.
	virtual void DeleteProjectedTexture( HProjectedTexture__ *hTexture ) = 0;

	// Creates or updates the light of a deferred light renderer and returns its handle; 0 in the server. The
	// parameters (the light's position, colour, radius and falloff) are not reconstructed.
	virtual HDeferredLight__ *UpdateDeferredLight() = 0;

	// Releases a deferred light.
	virtual void DeleteDeferredLight( HDeferredLight__ *hLight ) = 0;

	// The client forwards to a client interface; the standard light renderer creates its lights with it. The
	// Creates or updates a light of the standard light renderer and returns its handle; 0 in the server.
	virtual HDeferredLight__ *UpdateStandardLight( ISceneWorld *pWorld, const LightDesc_t &desc, HDeferredLight__ *&hLight ) = 0;

	// Releases a light of the standard light renderer.
	virtual void DeleteStandardLight( HDeferredLight__ *hLight ) = 0;

	// The client forwards to a client interface; the omni light and light beam renderers create their lights
	// Named by what it does: creates or updates a light of the omni light and light beam renderers (pLightDesc is a 300-byte light record per light, pTransform a constant block read as vectors, hLight the handle slot of the light) and returns its handle; 0 in the server.
	virtual HDeferredLight__ *UpdateTransformedLight( ISceneWorld *pWorld, const void *pLightDesc, const void *pTransform, HDeferredLight__ *&hLight ) = 0;

	// The client forwards to a client interface; the omni light and light beam renderers release their lights
	// Named by what it does: releases a light of the omni light and light beam renderers.
	virtual void DeleteTransformedLight( HDeferredLight__ *hLight ) = 0;

	// Named by what it does: creates the post processing object of the post processing renderer from its resource (m_hPostTexture) and priority group (m_nPriority) and returns it; 0 in the server.
	virtual void *CreatePostProcessing( const void *hPostTexture, int nPriority, void *pContext ) = 0;

	// Named by what it does: releases the object CreatePostProcessing returned. Empty in the server.
	virtual void DeletePostProcessing( void *hPostProcessing, void *pContext ) = 0;

	// Named by what it does: updates the object CreatePostProcessing returned with the strength (m_flPostProcessStrength averaged over the particles). Empty in the server.
	virtual void UpdatePostProcessing( void *hPostProcessing, void *pContext, float flStrength ) = 0;

	// Named by what it does: the volumetric emitter renderer passes a description built from its inputs (position, velocity, the float inputs, the type fields, the channel name) and the 16-byte state of the emitter (handle at offset 0). Empty in the client and the server.
	virtual void UpdateVolumetricEmitter( const void *pEmitterDesc, void *pEmitterState ) = 0;

	// Named by what it does: releases the emitter of a 16-byte state (handle at offset 0); the caller clears the state afterwards. Empty in the client and the server.
	virtual void DeleteVolumetricEmitter( void *pEmitterState ) = 0;

	// Empty in the client and the server; no caller in the particle library.
	virtual void Stub_43() = 0;

	// Starts or updates the sound of the sound renderer; the handle is written back.
	virtual void UpdateSoundPatch( const void *pSoundInfo, void *&pSound ) = 0;

	// Stops a sound of the sound renderer (the client flags it to stop).
	virtual void DeleteParticleSound( void *&pSound ) = 0;

	// A vector force (nForce) of the cloth renderer. Empty in the client and the server.
	virtual void SetClothForceVector( int nForce, Vector &vecForce, void *&pCloth ) = 0;

	// A scalar force (nForce) of the cloth renderer. Empty in the client and the server.
	virtual void SetClothForceFloat( int nForce, float flValue, void *&pCloth ) = 0;

	// A screen shake for the local player, its amplitude fading out with the distance from vecCenter to
	// flRadius. Empty in the server.
	virtual void ScreenShakeGlobal( const Vector &vecCenter, float flAmplitude, float flFrequency, float flDuration, float flRadius ) = 0;

	// A screen shake for the player at a control point when that is the local player. Empty in the server.
	virtual void ScreenShakeLocal( Vector vecCenter, float flAmplitude, float flFrequency, float flDuration, IParticleCollection *pParticles,
		int nControlPointNumber ) = 0;

	// The loadout slot of a slot name, for the model renderer; 0 in the client and the server.
	virtual int GetEconLoadoutSlotType( const char *pszSlotName ) = 0;

	// The wind at a point, for the external wind force.
	virtual Vector GetWindVelocityAtLocation( const Vector &vecPos ) = 0;

	// The client returns ( stack hash << 32 ) | the index of a global sound float, for the operator that
	// Named by what it does: the stack hash of the sound operator stack and the token of the field (ISoundOpSystem::GetStackHash and GetFieldToken), packed into one value for GetSoundStackFieldFloat; the server returns -1.
	virtual uint64 GetSoundStackFieldHandle( const char *pszStackName, const char *pszOperatorName, const char *pszFieldName ) = 0;

	// Named by what it does: the value of the sound operator stack field GetSoundStackFieldHandle returned (ISoundOpSystem::GetLibraryStackField); zero in the server.
	virtual float GetSoundStackFieldFloat( const uint64 &hField, int16 nIndex ) = 0;

	// The time the model renderer decodes animations at; 0 in the client and the server.
	virtual double GetAnimDecodeRealTime() const = 0;

	// A time of day value of the query's world; the client and the server return vecDefault.
	virtual Vector GetTimeOfDayValue( CUtlStringToken token, const Vector &vecDefault ) const = 0;

	// The render bounds of the entity at a control point, and its transform.
	virtual void GetControllingObjectRenderBounds( IParticleCollection *pParticles, int nControlPointNumber, Vector *pMins, Vector *pMaxs,
		CTransform *pTransform ) = 0;

	// Whether a point is under water, and the height of the water; false in the client and the server.
	virtual bool IsPointUnderWater( IParticleCollection *pParticles, Vector vecPos, float &flWaterHeight ) = 0;

	// Flattens the grass of a scene world around a point, for the flatten grass renderer. Empty in the client
	// and the server.
	virtual void AddGrassFlattenEvent( ISceneWorld *pWorld, const Vector &vecPos, float flRadius, const Vector &vecDirection, float flStrength ) = 0;

	// Shakes the trees around a point, for the tree shake renderer. Empty in the client and the server.
	virtual void AddShakeTreesInRadiusEvent( const Vector &vecCenter, const Vector &vecDirection, float flParam0, float flParam1, float flParam2,
		float flParam3, float flParam4, float flParam5, float flParam6 ) = 0;

	// The callback operator calls it with its particle collection; the client walks up to the root collection
	// Named by what it does: walks up to the root collection of pParticles and calls its callback; empty in the server. Called by the callback operator.
	virtual void CallRootCollectionCallback( IParticleCollection *pParticles ) = 0;

	// The game liquid spill operator calls it. Empty in the client and the server.
	virtual void Stub_61() = 0;

	// The client asks one of its systems for a resource by its argument, writes the resource handle and
	// Named by what it does: the combined model of a model (ISource2Client::GetModelCombineInfo); writes its handle and returns true, false when there is none and in the server. Called on the way of the skinned control point snapshot operators.
	virtual bool GetCombinedModel( const void *hModel, void **phCombinedModel ) = 0;

	// The server returns 0.
	virtual void Stub_63() = 0;

	// The external game impulse force calls it and tests the returned mask; the client and the server return 0.
	virtual void Stub_64() = 0;

	// Named by what it does: the particle impulse initializer passes one impulse record per particle (position, radius, magnitude, falloff function and exponent, impulse type). Empty in the client and the server.
	virtual void AddParticleImpulse( const void *pImpulse ) = 0;

	// The offscreen decay operator calls it with its bounds and uses what it returns (the client body is large,
	// with a handle and the bounds); the server returns 0.
	virtual void Stub_66() = 0;

	// The light renderers pass whether they draw and use what it returns; the server returns its int
	// argument.
	virtual void Stub_67() = 0;

	// The material proxy renderer calls it. Empty in the client and the server.
	virtual void Stub_68() = 0;

	// The material proxy renderer calls it. Empty in the client and the server.
	virtual void Stub_69() = 0;

	// The material proxy renderer switches a state of the entity at a control point with it. Empty in the
	// client and the server.
	virtual void Stub_70() = 0;

	// The material proxy renderer passes two floats for the entity at a control point; the client hands them
	// to a component of that entity (under the entity lock). Empty in the server.
	virtual void Stub_71() = 0;

	// The material proxy renderer reads two floats of the entity at a control point from the same component;
	// ( 1, 1 ) without one, and in the server.
	virtual void Stub_72() = 0;

	// The server returns 0.
	virtual void Stub_73() = 0;

	// The vector field snapshot operator reads a resolution from it; the server returns 32.
	virtual void Stub_74() = 0;

	// The server returns zero (float or vector).
	virtual void Stub_75() = 0;

	// The external wind force and the operator that moves a control point to the water surface call it; the
	// Named by what it does: a water query over a box for nCount entries (the client answers when the box is not empty, false in the server); called by the particle water check, the operator that moves a control point to the water surface and the external wind force. The pointer arguments are not identified.
	virtual bool GetWaterInBounds( int nCount, void *pArg2, void *pArg3, void *pArg4, void *pArg5, AABB_t bounds, void *pArg7, void *pArg8 ) = 0;

	// Many vector operators (set / init vector, lock to bone, wind and noise forces) call it; the client fills
	// its output array with one vector per entry when the box it gets is not empty and returns true, the
	// Named by what it does: writes the gravity ( 0, 0, -gravity ) into nCount FourVectors of pGravity when the box is not empty and returns true; the server returns false. Called by the gravity operators and many vector operators.
	virtual bool GetGravityInBounds( IParticleCollection *pParticles, int nCount, const void *pPositions, FourVectors *pGravity, void *pArg5, AABB_t bounds ) = 0;

	// Empty in the client and the server.
	virtual void Stub_78() = 0;

	// Named by what it does: the external wind force passes its particles (a count of 4-wide groups, positions, the output and the box) for the wind velocities; the server returns 0.
	virtual void GetWindInBounds( IParticleCollection *pParticles, int nCount, const void *pPositions, void *pWind, void *pArg5, AABB_t bounds ) = 0;

	// The server returns -1.
	virtual int Stub_80() = 0;

	// The client physics operator goes on only when it returns true; the client and the server return 0.
	virtual void Stub_81() = 0;

	// The client physics operator creates its physics objects with it; the client and the server return 0.
	virtual void Stub_82() = 0;

	// The client physics operator calls it per object. Empty in the client and the server.
	virtual void Stub_83() = 0;

	// The client physics operator releases its objects with it. Empty in the client and the server.
	virtual void Stub_84() = 0;

	// The client physics operator reads two outputs per object with it. Empty in the client and the server.
	virtual void Stub_85() = 0;

	// The server returns -1.
	virtual int Stub_86() = 0;

	// The client physics operator calls it per object. Empty in the client and the server.
	virtual void Stub_87() = 0;

	// Named by what it does: the client physics impulse renderer passes a range of particles with two per-particle values (one of them multiplied by 100) and its simulation id filter. Empty in the client and the server.
	virtual void AddClientPhysicsImpulse( IParticleCollection *pParticles, int nSimIdFilter, int nFirstParticle, int nParticleCount, const float *pValues, const float *pScaledValues ) = 0;

	// The server returns 0.
	virtual void Stub_89() = 0;

	// Named by what it does: the game decal renderer passes its decal requests (the client places them). Empty in the server.
	virtual void AddGameDecals( const void *pDecals ) = 0;

	// The particle system renderer queues a request with it (the client copies the request and its name
	// Named by what it does: the particle system renderer queues a request with it (the client copies it into a 304-byte entry of a locked list). Empty in the server.
	virtual void QueueParticleSystemRequest( const void *pRequest ) = 0;

	// Many operators ask it about the entity behind a handle; the client copies a 1052-byte block of the
	// player slot of that entity (or of the local player) and returns true, the server returns 0.
	virtual void Stub_92() = 0;

	// Named by what it does: the water impulse renderer passes one record per particle (position, radius, magnitude, shape, wind speed, wobble, radial wind flag). Empty in the client and the server.
	virtual void AddWaterImpulse( const void *pImpulse ) = 0;

	// The client looks its argument up as a global symbol and returns the index found (0 without one).
	virtual void Stub_94() = 0;

	// Draws a debug line from vecOrigin to vecDest.
	virtual void DebugDrawLine( Vector vecOrigin, Vector vecDest, int r, int g, int b, bool bNoDepthTest, float flDuration ) = 0;

	// The client returns the debug name of the entity behind the handle its argument gives, "None" without
	// Named by what it does: the debug name of the entity behind the handle its argument gives (the argument answers the handle through its second virtual), "None" without one and in the server.
	virtual CUtlString GetEntityDebugName( const void *pEntityRef ) = 0;

	// The model renderer passes a model name and uses what it returns; the client passes the string on to a
	// lookup of its own.
	virtual void Stub_97() = 0;

	// The light renderers call it per light; ( 1, 1 ) without an object (two floats).
	virtual void Stub_98() = 0;

	// The client physics operator calls it; the client passes the call on to its physics. Empty in the server.
	virtual void Stub_99() = 0;

	// The server returns 0.
	virtual void Stub_100() = 0;
};

#endif // IPARTICLESYSTEMQUERY_H
