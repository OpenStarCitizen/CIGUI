#pragma once

#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"
#include <CryEntitySystem/IEntity.h>
#include <CryString/CryString.h>
#include <memory>

struct ILocalEntitySpawnBatch;

class CBuildingBlocks_ActorEntitySpawner : public CBuildingBlocks_EntitySpawnerBase
{
public:
	explicit CBuildingBlocks_ActorEntitySpawner(IEntityPtr sourceEntityPtr);
	virtual ~CBuildingBlocks_ActorEntitySpawner() override = default;

	virtual bool Spawn(std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch, EntityId hostId, EntityId hostZoneId, int id) const override;

	static CryStringT<char> CreateCacheKey(IEntityPtr sourceEntityPtr);

private:
	IEntityPtr m_sourceEntityPtr;
};
