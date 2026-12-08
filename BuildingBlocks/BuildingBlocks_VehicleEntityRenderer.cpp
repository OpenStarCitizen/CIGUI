#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_VehicleEntityRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_VehicleEntitySpawner.h"
#include <CryEntitySystem/IEntity.h>
#include <CryGame/Items/IItemPortContainer.h>
#include <Interfaces/IUIEntityServiceWrapper.h>

IUIEntityServiceSpawner* CBuildingBlocks_VehicleEntityRenderer::CreateEntitySpawner() const
{
	const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityClassName);
	const CryStringT<char>& rLoadoutName = m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityLoadoutName);
	return new CBuildingBlocks_VehicleEntitySpawner(rClassName, rLoadoutName);
}

CryStringT<char> CBuildingBlocks_VehicleEntityRenderer::OnCalculateCacheKey() const
{
	const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityClassName);
	const CryStringT<char>& rLoadoutName = m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityLoadoutName);
	return CBuildingBlocks_VehicleEntitySpawner::CreateCacheKey(rClassName, rLoadoutName);
}

bool CBuildingBlocks_VehicleEntityRenderer::GetShouldCreateWrapper() const
{
	return !m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityClassName).empty();
}

void CBuildingBlocks_VehicleEntityRenderer::OnSpawned(IEntity& rEntity)
{
	if (m_pEntityWrapper->GetCacheKey() == m_pEntityWrapper->GetSpawnerCacheKey())
	{
		if (const TComponentPtr<IItemPortContainer> pItemPorts = rEntity.GetComponent<IItemPortContainer>())
		{
			rEntity.SetForceUpdate(true);
		}
	}
}

void CBuildingBlocks_VehicleEntityRenderer::OnUpdate()
{
	if (m_rSceneNode->IsDirty(0x81000uLL))
	{
		const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityClassName);
		const CryStringT<char>& rLoadoutName = m_rSceneNode->GetField(EBuildingBlocksStringField::VehicleEntityLoadoutName);
		if (m_className != rClassName || m_loadoutName != rLoadoutName)
		{
			m_className = rClassName;
			m_loadoutName = rLoadoutName;
			if (m_pEntityWrapper != nullptr)
			{
				DestroyWrapper();
			}
		}
	}
}
