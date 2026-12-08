#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_EntitySpawnerBase.h"

#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/Entities/IEntityComponentSpawnNotifier.h>

void CBuildingBlocks_EntitySpawnerBase::AddSpawnNotifier(
	SEntityCreationParams& rParams,
	IEntitySnapshot* pSnapshot,
	EntityId hostId,
	int id) const
{
	rParams.AddComponentToSpawn(IEntityComponentSpawnNotifier::GetClassComponentId());
	if (pSnapshot != nullptr)
	{
		pSnapshot->Set<int>("spawnNotifier.userIdentier", 0);
		pSnapshot->Set<int>("spawnNotifier.userIndex", id);
		pSnapshot->Set<EntityId>("spawnNotifier.hostEntity", hostId);
		pSnapshot->Set<CryStringT<char>>("spawnNotifier.hostComponent", CryStringT<char>("IEntityComponentUIEntityService"));
	}
}
