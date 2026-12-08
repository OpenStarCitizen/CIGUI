#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CommsUserSpawner.h"

#include "CIGUI.h"
#include "CIGUICVars.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/Trace/CigTrace.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/SEntityCreationParams.h>
#include <CryGame/Comms/ISCCommsNotificationUser.h>
#include <CryGame/Comms/ISCCommsStageUIProvider.h>
#include <CryGame/SpawningUtils.h>
#include <CrySystem/ISystem.h>
#include <vector>

namespace
{
	std::vector<CIGInplaceTrie<EComponentTypeIndex>::SEntry, TempAllocator<CIGInplaceTrie<EComponentTypeIndex>::SEntry>>
	GetCommsUserWhitelist()
	{
		static const char* const s_whitelistNames[] =
		{
			"Actor",
			"EntityComponentDefaultLoadout",
			"EntityGeometryResource",
			"EntityComponentObjectMetadata",
			"AnimatedCharacter",
			"CommunicationUserComponent",
			"SCCommsComponent",
			"EntityAudioControllerComponent",
			"AudioListenerComponent",
			"EntityAudioProxy",
			"DialogueComponent",
			"SCActorProceduralAnimationComponent",
			"SCActorDNAComponent",
			"ItemPortContainer",
			"SCCommsNotificationUser",
			"SerializedComponent",
			"SCActorRotationComponent",
			"GreenZoneObedience",
			"SCBodyHealthComponent",
			"SCActorPhysicsController",
			"SCActorAnimationComponent"
		};

		std::vector<CIGInplaceTrie<EComponentTypeIndex>::SEntry, TempAllocator<CIGInplaceTrie<EComponentTypeIndex>::SEntry>>
			whitelist;
		const size_t count = sizeof(s_whitelistNames) / sizeof(s_whitelistNames[0]);
		whitelist.reserve(count);
		for (size_t i = 0; i < count; ++i)
		{
			whitelist.push_back(gEnv->pEntityComponentSystem->GetComponentId(s_whitelistNames[i]));
		}
		return whitelist;
	}
}

CBuildingBlocks_CommsUserSpawner::CBuildingBlocks_CommsUserSpawner(IEntityClass* pEntityClass)
	: CBuildingBlocks_EntitySpawnerBase(CreateCacheKey())
	, m_pEntityClass(pEntityClass)
{
}

CryStringT<char> CBuildingBlocks_CommsUserSpawner::CreateCacheKey()
{
	return CryStringT<char>();
}

bool CBuildingBlocks_CommsUserSpawner::Spawn(
	std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
	EntityId hostId,
	EntityId hostZoneId,
	int id) const
{
	if (g_pCIGUICVars->ui_entityservice.overrideCommsSpawner == 1)
	{
		if (m_pEntityClass == nullptr)
		{
			return false;
		}

		std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot = gEnv->pEntitySystem->CreateSnapshot();
		if (pCreationBatchSnapshot == nullptr)
		{
			return false;
		}

		SEntityCreationParams params;
		params.SetClassButFilterComponentsForLocalEntity(
			m_pEntityClass,
			SpawningUtils::GetLocalEntityComponentBlacklist(),
			SEntitySpawnParams::EComponentFilterMode::Blacklist);
		params.AddFlags(
			ENTITY_FLAG_NO_HIERARCHY_PHYSICALIZATION
			| ENTITY_FLAG_UI_PREVIEW
			| ENTITY_FLAG_NO_PHYSICS
			| ENTITY_FLAG_LOCAL_ONLY);
		params.FormatLocalName("ui_entity_%04d (general)", id);
		params.SetZoneTransform(
			QuatTS_tpl<double>(Quat_tpl<double>::CreateIdentity(), Vec3_tpl<double>(ZERO), 1.0),
			hostZoneId);
		params.zoneHostId_Deprecated = hostZoneId;

		AddSpawnNotifier(params, pCreationBatchSnapshot.get(), hostId, id);
		rCreationBatch->AddEntity(params, pCreationBatchSnapshot);
		return true;
	}

	const IEntityPtr pHostEntity = gEnv->pEntitySystem->GetEntityPtr(hostId);
	if (!pHostEntity)
	{
		CIG_TRACE_ERROR(
			{ DevTeam::GetFromSubsystem(PROFILE_GAME_COMMS), ETraceTag::Comms },
			"Comms Notification Flow",
			"$$: Invalid host entity [$$]!",
			STraceScope::GetTraceId(),
			cigTraceFld_Line(86),
			cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CommsUserSpawner.cpp"),
			cigTraceFld_Function("CBuildingBlocks_CommsUserSpawner::Spawn"),
			cigTraceFld_Function("CBuildingBlocks_CommsUserSpawner::Spawn"),
			cigTraceFld_EntityId(hostId));
		return false;
	}

	const TComponentPtr<ISCCommsStageUIProvider> pCommsStageUIProviderComponent = pHostEntity->GetComponent<ISCCommsStageUIProvider>();
	if (!pCommsStageUIProviderComponent)
	{
		CIG_TRACE_ERROR(
			{ DevTeam::GetFromSubsystem(PROFILE_GAME_COMMS), ETraceTag::Comms },
			"Comms Notification Flow",
			"$$: Host entity $$ [$$] does not have a CommsStageUIProvider component!",
			STraceScope::GetTraceId(),
			cigTraceFld_Line(97),
			cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CommsUserSpawner.cpp"),
			cigTraceFld_Function("CBuildingBlocks_CommsUserSpawner::Spawn"),
			cigTraceFld_Function("CBuildingBlocks_CommsUserSpawner::Spawn"),
			cigTraceFld_Name(pHostEntity->GetName()),
			cigTraceFld_EntityId(hostId));
		return false;
	}

	const IEntityClass* const pCharacterEntityClass = pCommsStageUIProviderComponent->GetCharacterEntityClass();
	if (pCharacterEntityClass == nullptr)
	{
		CIG_TRACE_ERROR(
			{ DevTeam::GetFromSubsystem(PROFILE_GAME_COMMS), ETraceTag::Comms },
			"Comms Notification Flow",
			"$$: The stage on the host entity $$ [$$] does not contain a valid character entity!",
			STraceScope::GetTraceId(),
			cigTraceFld_Line(108),
			cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CommsUserSpawner.cpp"),
			cigTraceFld_Function("CBuildingBlocks_CommsUserSpawner::Spawn"),
			cigTraceFld_Function("CBuildingBlocks_CommsUserSpawner::Spawn"),
			cigTraceFld_Name(pHostEntity->GetName()),
			cigTraceFld_EntityId(hostId));
		return false;
	}

	std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot = gEnv->pEntitySystem->CreateSnapshot();
	if (pCreationBatchSnapshot == nullptr)
	{
		return false;
	}

	SEntityCreationParams params;
	params.AddComponentToSpawn(gEnv->pEntityComponentSystem->GetComponentId("SCCommsNotificationUser"));
	params.SetZoneTransform(
		QuatTS_tpl<double>(Quat_tpl<double>::CreateIdentity(), Vec3_tpl<double>(ZERO), 1.0),
		hostZoneId);
	params.zoneHostId_Deprecated = hostZoneId;
	pCreationBatchSnapshot->Set<EntityId>("commsNotificationUser.stageEntityId", hostId);
	params.SetClassButFilterComponentsForLocalEntity(
		pCharacterEntityClass,
		GetCommsUserWhitelist(),
		SEntitySpawnParams::EComponentFilterMode::Whitelist);
	params.AddFlags(
		ENTITY_FLAG_NO_HIERARCHY_PHYSICALIZATION
		| ENTITY_FLAG_UI_PREVIEW
		| ENTITY_FLAG_NO_PHYSICS
		| ENTITY_FLAG_LOCAL_ONLY);
	params.FormatLocalName("ui_entity_%04d (comms_user)", id);

	AddSpawnNotifier(params, pCreationBatchSnapshot.get(), hostId, id);
	rCreationBatch->AddEntity(params, pCreationBatchSnapshot);
	return true;
}
