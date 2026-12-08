#pragma once

#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"
#include <CryEntitySystem/IEntity.h>
#include <CryString/CryString.h>
#include <memory>

struct ILocalEntitySpawnBatch;

class CBuildingBlocks_GeometryEntitySpawner : public CBuildingBlocks_EntitySpawnerBase
{
public:
	CBuildingBlocks_GeometryEntitySpawner(
		const CryStringT<char>& geometryPath,
		const CryStringT<char>& unused = CryStringT<char>());
	virtual ~CBuildingBlocks_GeometryEntitySpawner() override = default;

	virtual bool Spawn(
		std::unique_ptr<ILocalEntitySpawnBatch>& rSpawnBatch,
		EntityId hostId,
		EntityId hostZoneId,
		int id) const override;

	static CryStringT<char> CreateCacheKey(
		const CryStringT<char>& geometryPath,
		const CryStringT<char>& unused = CryStringT<char>());

private:
	CryStringT<char> m_geometryPath;
};
