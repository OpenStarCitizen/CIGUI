#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ClusterEntitySpawner.h"

#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/SEntityCreationParams.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>

CBuildingBlocks_ClusterEntitySpawner::CBuildingBlocks_ClusterEntitySpawner(
	const CryStringT<char>& geometryPath,
	const AABB& bounds)
	: CBuildingBlocks_EntitySpawnerBase(CreateCacheKey(geometryPath, bounds))
	, m_geometryPath(geometryPath)
	, m_bounds(bounds)
{
}

CryStringT<char> CBuildingBlocks_ClusterEntitySpawner::CreateCacheKey(
	const CryStringT<char>& geometryPath,
	const AABB& bounds)
{
	const Vec3 extents = bounds.GetSize() * 0.5f;
	CryStackStringT<char, 512> cacheKey("ClusterEntity_");
	cacheKey += geometryPath.c_str();
	CryStackStringT<char, 512> suffix;
	suffix.Format("_%f.01_%f.01_%f.01", extents.x, extents.y, extents.z);
	cacheKey += suffix;
	return CryStringT<char>(cacheKey.c_str());
}

bool CBuildingBlocks_ClusterEntitySpawner::Spawn(
	std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
	EntityId hostId,
	EntityId hostZoneId,
	int id) const
{
	if (m_geometryPath.empty())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_ClusterEntityCreator : Empty path passed");
		return false;
	}

	const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->GetDefaultClass();
	std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot;
	if (pEntityClass != nullptr)
	{
		pCreationBatchSnapshot = gEnv->pEntitySystem->CreateSnapshot();
	}

	if (pCreationBatchSnapshot == nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_ClusterEntitySpawner : Create failed");
		return false;
	}

	SEntityCreationParams params;
	params.SetClass(pEntityClass);
	params.AddFlags(
		ENTITY_FLAG_NO_HIERARCHY_PHYSICALIZATION
		| ENTITY_FLAG_UI_PREVIEW
		| ENTITY_FLAG_NO_PHYSICS
		| ENTITY_FLAG_LOCAL_ONLY);
	params.FormatLocalName("ui_entity_%04d (cluster)", id);
	params.SetZoneTransform(QuatTS_tpl<double>(IDENTITY), hostZoneId);
	params.zoneHostId_Deprecated = hostZoneId;
	params.AddComponentToSpawn(gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIAttachmentCluster"));

	pCreationBatchSnapshot->Set<AABB>("AttCluster.AABB", m_bounds);
	pCreationBatchSnapshot->Set<CryStringT<char>>("AttCluster.geomFile", m_geometryPath);

	AddSpawnNotifier(params, pCreationBatchSnapshot.get(), hostId, id);
	rCreationBatch->AddEntity(params, pCreationBatchSnapshot);
	return true;
}
