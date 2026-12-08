#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_VehicleEntitySpawner.h"

#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/GameEntitlements/IArenaCommanderGameEntitlements.h>
#include <CryGame/Items/IEntityComponentDefaultLoadout.h>
#include <CryGame/Items/IItemPortLoadout.h>
#include <CryGame/Items/LoadoutSpawnBatchHelper.h>
#include <CryGame/Vehicles/IVehicle.h>
#include <CryRenderer/IEntityGeometryResource.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <cstring>
#include <vector>

CBuildingBlocks_VehicleEntitySpawner::CBuildingBlocks_VehicleEntitySpawner(
	const CryStringT<char>& className,
	const CryStringT<char>& loadoutName)
	: CBuildingBlocks_EntitySpawnerBase(CreateCacheKey(className, loadoutName))
	, m_className(className)
	, m_loadoutName(loadoutName)
{
}

bool CBuildingBlocks_VehicleEntitySpawner::Spawn(
	std::unique_ptr<ILocalEntitySpawnBatch>& rSpawnBatch,
	EntityId hostId,
	EntityId hostZoneId,
	int id) const
{
	if (m_className.empty())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_VehicleEntitySpawner : No vehicle class");
		return false;
	}

	IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(m_className.c_str());
	if (pEntityClass == nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_VehicleEntitySpawner : No vehicle class found for '%s'",
			m_className.c_str());
		return false;
	}

	if (!pEntityClass->HasClassComponent<IVehicle>())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] CBuildingBlocks_VehicleEntitySpawner : Entity class '%s' is not a vehicle",
			m_className.c_str());
		return false;
	}

	const IEntityClass* const pDummyClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass("defaultLoadoutDummy");
	if (pDummyClass == nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VehicleEntitySpawner.cpp:115;[BuildingBlocks] Unable to spawn Vehicle dummy class %s",
			"defaultLoadoutDummy");
		return false;
	}

	std::shared_ptr<IEntitySnapshot> pCreationBatchSnapshot;
	gEnv->pEntitySystem->CreateSnapshot(pCreationBatchSnapshot);
	if (pCreationBatchSnapshot == nullptr)
	{
		return false;
	}

	SEntityCreationParams params;
	params.SetClass(pDummyClass);
	params.AddFlags(ENTITY_FLAG_NO_HIERARCHY_PHYSICALIZATION | ENTITY_FLAG_UI_PREVIEW | ENTITY_FLAG_NO_PHYSICS | ENTITY_FLAG_LOCAL_ONLY);
	params.FormatLocalName("ui_entity_%04d (vehicle)", id);
	params.SetZoneTransform(QuatTS_tpl<double>(Quat_tpl<double>::CreateIdentity(), Vec3_tpl<double>(ZERO), 1.0), hostZoneId);
	params.zoneHostId_Deprecated = hostZoneId;

	if (pEntityClass->GetComponentParams<SGeometryResourceParams>(IEntityGeometryResource::GetClassComponentId()) != nullptr)
	{
		params.AddComponentToSpawn(gEnv->pEntityComponentSystem->GetComponentId("UIEntityGeometryResource"));
		pCreationBatchSnapshot->Set<CryGUID>("EntityClassGuid", pEntityClass->GetClassGUID());
	}

	AddSpawnNotifier(params, pCreationBatchSnapshot.get(), hostId, id);

	EntityId vehicleId = INVALID_ENTITYID;
	rSpawnBatch->AddEntity(vehicleId, params, pCreationBatchSnapshot);

	SItemPortLoadoutParams loadoutParams;
	if (!m_loadoutName.empty())
	{
		if (_stricmp("default", m_loadoutName.c_str()) == 0)
		{
			if (const SEntityComponentDefaultLoadoutParams* const pDefaultLoadoutParams = pEntityClass->GetComponentParams<SEntityComponentDefaultLoadoutParams>(IEntityComponentDefaultLoadout::GetClassComponentId()))
			{
				if (const SItemPortLoadoutBaseParams* const pLoadout = pDefaultLoadoutParams->pLoadout.get())
				{
					std::vector<EItemType, TempAllocator<EItemType>> itemTypeWhitelist;
					pLoadout->GeneratePortLoadoutParams<SItemPortLoadoutParams, std::vector<EItemType, TempAllocator<EItemType>>>(
						loadoutParams,
						nullptr,
						false,
						0,
						false,
						itemTypeWhitelist);
				}
			}
		}
		else if (const char* const pUrnStr = std::strstr(m_loadoutName.c_str(), "urn:"))
		{
			if (IArenaCommanderGameEntitlements* const pEntitlements = gEnv->pGame->GetArenaCommanderGameEntitlements())
			{
				const CSCURN urn(pUrnStr);
				pEntitlements->QueryEntitlementDef(
					[&loadoutParams](const SACEntitlementDef& rEntitlementDef) -> void
					{
						if (const SItemPortLoadoutBaseParams* const pLoadout = rEntitlementDef.pLoadout.get())
						{
							std::vector<EItemType, TempAllocator<EItemType>> itemTypeWhitelist;
							pLoadout->GeneratePortLoadoutParams<SItemPortLoadoutParams, std::vector<EItemType, TempAllocator<EItemType>>>(
								loadoutParams,
								nullptr,
								false,
								0,
								false,
								itemTypeWhitelist);
						}
					},
					urn);
			}
		}
	}

	if (!loadoutParams.items.empty())
	{
		CLoadoutSpawnBatchHelper spawnBatchHelper;
		spawnBatchHelper(
			vehicleId,
			loadoutParams,
			nullptr,
			rSpawnBatch->GetCreationBatch(),
			0x100u,
			CigFunction<void(SEntitySpawnParams&, std::shared_ptr<IEntitySnapshot>)>());
	}

	return true;
}

CryStringT<char> CBuildingBlocks_VehicleEntitySpawner::CreateCacheKey(
	const CryStringT<char>& className,
	const CryStringT<char>& loadoutName)
{
	CryStackStringT<char, 512> cacheKey("VehicleEntity_");
	cacheKey += className.c_str();
	cacheKey += loadoutName.c_str();
	return CryStringT<char>(cacheKey.c_str());
}
