#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ActorEntitySpawner.h"

#include <CryCore/Assert/CigAssert.h>
#include <CryCore/TagSystem.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntityGeometryResource.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/SEntityCreationParams.h>
#include <CryGame/Actor/ISCActorDNAComponent.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>

CBuildingBlocks_ActorEntitySpawner::CBuildingBlocks_ActorEntitySpawner(IEntityPtr sourceEntityPtr)
	: CBuildingBlocks_EntitySpawnerBase(CreateCacheKey(sourceEntityPtr))
	, m_sourceEntityPtr(sourceEntityPtr)
{
}

bool CBuildingBlocks_ActorEntitySpawner::Spawn(
	std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
	EntityId hostId,
	EntityId hostZoneId,
	int id) const
{
	if (!m_sourceEntityPtr)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] CBuildingBlocks_ActorEntitySpawner : No source entity");
		return false;
	}

	const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass("defaultLoadoutDummy");
	if (pEntityClass == nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ActorEntitySpawner.cpp:72;[BuildingBlocks] Unable to spawn Actor dummy class %s",
			"defaultLoadoutDummy");
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] CBuildingBlocks_ActorEntitySpawner : Create failed");
		return false;
	}

	std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot = gEnv->pEntitySystem->CreateSnapshot();
	if (pCreationBatchSnapshot == nullptr)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] CBuildingBlocks_ActorEntitySpawner : Create failed");
		return false;
	}

	SEntityCreationParams params;
	params.SetClass(pEntityClass);
	params.AddFlags(ENTITY_FLAG_NO_HIERARCHY_PHYSICALIZATION | ENTITY_FLAG_UI_PREVIEW | ENTITY_FLAG_NO_PHYSICS | ENTITY_FLAG_LOCAL_ONLY);
	params.FormatLocalName("ui_entity_%04d (actor)", id);
	params.SetZoneTransform(QuatTS_tpl<double>(IDENTITY), hostZoneId);
	params.zoneHostId_Deprecated = hostZoneId;

	if (IEntityClass* const pSourceEntityClass = m_sourceEntityPtr->GetClass())
	{
		if (pSourceEntityClass->GetComponentParams<SGeometryResourceParams>(IEntityGeometryResource::GetClassComponentId()) != nullptr)
		{
			params.AddComponentToSpawn(gEnv->pEntityComponentSystem->GetComponentId("UIEntityGeometryResource"));
			pCreationBatchSnapshot->Set<CryGUID>("EntityClassGuid", pSourceEntityClass->GetClassGUID());
		}

		STag modelTag;
		if (const TComponentPtr<IEntityGeometryResource> pGeometryResource = m_sourceEntityPtr->QueryComponent<IEntityGeometryResource>())
		{
			pGeometryResource->GetModelTag(modelTag);
			pCreationBatchSnapshot->Set<STag>("GeomResourceModelTag", modelTag);
		}
	}

	AddSpawnNotifier(params, pCreationBatchSnapshot.get(), hostId, id);
	pCreationBatchSnapshot->Set<bool>("HasFixedDNA", true);
	rCreationBatch->AddEntity(params, pCreationBatchSnapshot);
	return true;
}

CryStringT<char> CBuildingBlocks_ActorEntitySpawner::CreateCacheKey(IEntityPtr sourceEntityPtr)
{
	CryStackStringT<char, 512> cacheKey;
	if (sourceEntityPtr)
	{
		if (const IEntityClass* const pSourceEntityClass = sourceEntityPtr->GetClass())
		{
			cacheKey += "ActorEntity";
			cacheKey += CryStackStringT<char, 512>().Format("_%llx", pSourceEntityClass->GetClassGUID().hipart);
			cacheKey += CryStackStringT<char, 512>().Format("_%llx", pSourceEntityClass->GetClassGUID().lopart);

			if (pSourceEntityClass->GetComponentParams<SGeometryResourceParams>(IEntityGeometryResource::GetClassComponentId()) != nullptr)
			{
				cacheKey += CryStackStringT<char, 512>().Format("_%llx", gEnv->pEntityComponentSystem->GetComponentId("UIEntityGeometryResource").m_value);
			}

			if (const TComponentPtr<IEntityGeometryResource> pGeometryResource = sourceEntityPtr->QueryComponent<IEntityGeometryResource>())
			{
				STag modelTag;
				pGeometryResource->GetModelTag(modelTag);
				cacheKey += CryStackStringT<char, 512>().Format("_%x", modelTag.m_guidHash);
			}

			if (const TComponentPtr<const ISCActorDNAComponent> pDNAComponent = sourceEntityPtr->QueryComponent<ISCActorDNAComponent>())
			{
				cacheKey += pDNAComponent->GetDNAString().c_str();
			}
		}
	}
	return CryStringT<char>(cacheKey.c_str());
}
