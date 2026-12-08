#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_GeometryEntitySpawner.h"

#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/SEntityCreationParams.h>
#include <CryString/CryFixedString.h>
#include <CryString/CryPath.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <cstring>

CBuildingBlocks_GeometryEntitySpawner::CBuildingBlocks_GeometryEntitySpawner(
	const CryStringT<char>& geometryPath,
	const CryStringT<char>& unused)
	: CBuildingBlocks_EntitySpawnerBase(CreateCacheKey(geometryPath, unused))
	, m_geometryPath(geometryPath)
{
}

bool CBuildingBlocks_GeometryEntitySpawner::Spawn(
	std::unique_ptr<ILocalEntitySpawnBatch>& rSpawnBatch,
	EntityId hostId,
	EntityId hostZoneId,
	int id) const
{
	if (m_geometryPath.empty())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_GeometryEntityCreator : Empty path passed");
		return false;
	}

	const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->GetDefaultClass();
	if (pEntityClass == nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_GeometryEntitySpawner : Create failed");
		return false;
	}

	std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot;
	gEnv->pEntitySystem->CreateSnapshot(pCreationBatchSnapshot);
	if (pCreationBatchSnapshot == nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_GeometryEntitySpawner : Create failed");
		return false;
	}

	SEntityCreationParams params;
	params.SetClass(pEntityClass);
	params.AddFlags(
		ENTITY_FLAG_NO_HIERARCHY_PHYSICALIZATION
		| ENTITY_FLAG_UI_PREVIEW
		| ENTITY_FLAG_NO_PHYSICS
		| ENTITY_FLAG_LOCAL_ONLY);
	params.FormatLocalName("ui_entity_%04d (geom)", id);
	params.SetZoneTransform(
		QuatTS_tpl<double>(Quat_tpl<double>::CreateIdentity(), Vec3_tpl<double>(ZERO), 1.0),
		hostZoneId);
	params.zoneHostId_Deprecated = hostZoneId;
	params.AddComponentToSpawn(gEnv->pEntityComponentSystem->GetComponentId("UIGeometryResourceComponent"));

	pCreationBatchSnapshot->Set<CryStringT<char>>("GeometryPath", m_geometryPath);
	pCreationBatchSnapshot->Set<int>("GeometrySlot", 0);

	AddSpawnNotifier(params, pCreationBatchSnapshot.get(), hostId, id);

	EntityId spawnedId = INVALID_ENTITYID;
	rSpawnBatch->AddEntity(spawnedId, params, pCreationBatchSnapshot);
	return true;
}

CryStringT<char> CBuildingBlocks_GeometryEntitySpawner::CreateCacheKey(
	const CryStringT<char>& geometryPath,
	const CryStringT<char>& unused)
{
	(void)unused;
	CryStackStringT<char, 512> cacheKey("GeometryEntity");
	cacheKey += geometryPath.c_str();

	if (!geometryPath.empty())
	{
		const char* const ext = PathUtil::GetExt(geometryPath.c_str());
		if (_stricmp(ext, "chr") == 0
			|| _stricmp(ext, "skel") == 0
			|| _stricmp(ext, "cdf") == 0
			|| _stricmp(ext, "cga") == 0)
		{
			cacheKey += "_Character";
		}
		else if (_stricmp(ext, "skin") != 0 && _stricmp(ext, "cgf") == 0)
		{
			cacheKey += "_Static";
		}
	}

	return CryStringT<char>(cacheKey.c_str());
}
