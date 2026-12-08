#pragma once

#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"
#include <CryEntitySystem/IEntity.h>
#include <CryString/CryString.h>
#include <memory>

struct ILocalEntitySpawnBatch;

class CBuildingBlocks_VehicleEntitySpawner : public CBuildingBlocks_EntitySpawnerBase
{
public:
	CBuildingBlocks_VehicleEntitySpawner(const CryStringT<char>& className, const CryStringT<char>& loadoutName);
	virtual ~CBuildingBlocks_VehicleEntitySpawner() override = default;

	virtual bool Spawn(std::unique_ptr<ILocalEntitySpawnBatch>& rSpawnBatch, EntityId hostId, EntityId hostZoneId, int id) const override;

	static CryStringT<char> CreateCacheKey(const CryStringT<char>& className, const CryStringT<char>& loadoutName);

private:
	CryStringT<char> m_className;
	CryStringT<char> m_loadoutName;
};
