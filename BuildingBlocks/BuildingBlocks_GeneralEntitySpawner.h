#pragma once

#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"
#include <CryEntitySystem/IEntity.h>
#include <CryString/CryString.h>
#include <memory>

struct IEntityClass;
struct ILocalEntitySpawnBatch;

class CBuildingBlocks_GeneralEntitySpawner : public CBuildingBlocks_EntitySpawnerBase
{
public:
	explicit CBuildingBlocks_GeneralEntitySpawner(const IEntityClass* pEntityClass);
	virtual ~CBuildingBlocks_GeneralEntitySpawner() override = default;

	virtual bool Spawn(
		std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
		EntityId hostId,
		EntityId hostZoneId,
		int id) const override;

	static CryStringT<char> CreateUID(const IEntityClass* pEntityClass);

private:
	const IEntityClass* const m_pEntityClass;
};
