#pragma once

#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"
#include <CryCore/CryString.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Geo.h>
#include <memory>

struct ILocalEntitySpawnBatch;

class CBuildingBlocks_ClusterEntitySpawner : public CBuildingBlocks_EntitySpawnerBase
{
public:
	CBuildingBlocks_ClusterEntitySpawner(const CryStringT<char>& geometryPath, const AABB& bounds);
	virtual ~CBuildingBlocks_ClusterEntitySpawner() override = default;

	virtual bool Spawn(
		std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
		EntityId hostId,
		EntityId hostZoneId,
		int id) const override;

	static CryStringT<char> CreateCacheKey(const CryStringT<char>& geometryPath, const AABB& bounds);

private:
	CryStringT<char> m_geometryPath;
	AABB m_bounds;
};
