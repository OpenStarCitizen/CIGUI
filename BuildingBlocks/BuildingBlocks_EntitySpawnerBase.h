#pragma once

#include <CryEntitySystem/IEntity.h>
#include <CryString/CryString.h>
#include <ICIGUI/IUIEntityServiceSpawner.h>
#include <memory>

struct IEntitySnapshot;
struct ILocalEntitySpawnBatch;
struct SEntityCreationParams;

class CBuildingBlocks_EntitySpawnerBase : public IUIEntityServiceSpawner
{
public:
	explicit CBuildingBlocks_EntitySpawnerBase(const CryStringT<char>& cacheKey)
		: m_cacheKey(cacheKey)
	{
	}

	virtual ~CBuildingBlocks_EntitySpawnerBase() override = default;

	virtual bool Spawn(
		std::unique_ptr<ILocalEntitySpawnBatch>& rCreationBatch,
		EntityId hostId,
		EntityId hostZoneId,
		int id) const override = 0;

	virtual const CryStringT<char>& GetCacheKey() const override
	{
		return m_cacheKey;
	}

protected:
	void AddSpawnNotifier(SEntityCreationParams& rParams, IEntitySnapshot* pSnapshot, EntityId hostId, int id) const;

private:
	const CryStringT<char> m_cacheKey;
};
