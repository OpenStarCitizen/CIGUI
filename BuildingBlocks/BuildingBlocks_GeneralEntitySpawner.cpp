#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_GeneralEntitySpawner.h"

#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/SEntityCreationParams.h>
#include <CryGame/SpawningUtils.h>
#include <CrySystem/ISystem.h>

CBuildingBlocks_GeneralEntitySpawner::CBuildingBlocks_GeneralEntitySpawner(const IEntityClass* pEntityClass)
	: CBuildingBlocks_EntitySpawnerBase(CreateUID(pEntityClass))
	, m_pEntityClass(pEntityClass)
{
}

bool CBuildingBlocks_GeneralEntitySpawner::Spawn(
	std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
	EntityId hostId,
	EntityId hostZoneId,
	int id) const
{
	if (m_pEntityClass == nullptr)
	{
		return false;
	}

	std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot;
	gEnv->pEntitySystem->CreateSnapshot(pCreationBatchSnapshot);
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

	EntityId spawnedId = INVALID_ENTITYID;
	rCreationBatch->AddEntity(spawnedId, params, pCreationBatchSnapshot);
	return true;
}

CryStringT<char> CBuildingBlocks_GeneralEntitySpawner::CreateUID(const IEntityClass* pEntityClass)
{
	return CryStringT<char>("GeneralEntity_") + (pEntityClass != nullptr ? pEntityClass->GetName() : "");
}
