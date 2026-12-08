#pragma once

#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"
#include <CryCore/CryString.h>
#include <CryEntitySystem/IEntity.h>
#include <memory>

struct IEntityClass;
struct ILocalEntitySpawnBatch;

class CBuildingBlocks_CommsUserSpawner : public CBuildingBlocks_EntitySpawnerBase
{
public:
	explicit CBuildingBlocks_CommsUserSpawner(IEntityClass* pEntityClass = nullptr);
	virtual ~CBuildingBlocks_CommsUserSpawner() override = default;

	virtual bool Spawn(
		std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
		EntityId hostId,
		EntityId hostZoneId,
		int id) const override;

	static CryStringT<char> CreateCacheKey();

private:
	IEntityClass* m_pEntityClass;
};
