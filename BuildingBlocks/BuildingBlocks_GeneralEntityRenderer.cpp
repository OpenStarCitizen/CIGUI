#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_GeneralEntityRenderer.h"

#include "BuildingBlocks/BuildingBlocks_ActorEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_CommsUserSpawner.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_GeneralEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "EntityService_EntityWrapper.h"
#include <CryAnimation/ICryAnimation.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityAnimationController.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntityLightGroup.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryGame/Items/IItemPortContainer.h>
#include <CryGame/Items/IItemPortLoadout.h>
#include <CryGame/Items/IItemPortSystem.h>
#include <CryGame/Items/SItemPreview_Config.h>
#include <CryGame/Items/SItemType.h>
#include <CryGame/Items/LoadoutSpawnBatchHelper.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <memory>
#include <utility>

void CBuildingBlocks_GeneralEntityRenderer::Deactivate()
{
	if (m_isLightGroup && m_pEntityWrapper != nullptr)
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			if (const TComponentPtr<IEntityComponentLightGroup> lightGroup = entityPtr->GetComponent<IEntityComponentLightGroup>())
			{
				if (IBuildingBlocksRenderToTextureOwner* const pRttOwner = m_rSceneNode->GetPreviewScene().GetRenderToTextureOwner())
				{
					lightGroup->UnregisterRenderToTextureOwner(pRttOwner);
				}
			}
		}
	}

	CBuildingBlocks_BaseEntityRenderer::Deactivate();
}

IUIEntityServiceSpawner* CBuildingBlocks_GeneralEntityRenderer::CreateEntitySpawner() const
{
	if (m_previewConfigDef.GetRootStruct() != nullptr)
	{
		return new CBuildingBlocks_ActorEntitySpawner(gEnv->pGame->GetClientActor());
	}

	const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::GeneralEntityClassName);
	if (m_spawnerType == "CommsUser")
	{
		IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(rClassName.c_str());
		return new CBuildingBlocks_CommsUserSpawner(pEntityClass);
	}

	if (const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(rClassName.c_str()))
	{
		return new CBuildingBlocks_GeneralEntitySpawner(pEntityClass);
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[BuildingBlocks] CBuildingBlocks_GeneralEntityRenderer : Entity class not found '%s'",
		m_className.c_str());
	return nullptr;
}

CryStringT<char> CBuildingBlocks_GeneralEntityRenderer::OnCalculateCacheKey() const
{
	if (m_spawnerType == "CommsUser")
	{
		return CBuildingBlocks_CommsUserSpawner::CreateCacheKey();
	}

	CryStackStringT<char, 512> cacheKey;
	if (m_previewConfigDef.GetRootStruct() != nullptr)
	{
		cacheKey += CBuildingBlocks_ActorEntitySpawner::CreateCacheKey(gEnv->pGame->GetClientActor()).c_str();
		cacheKey += m_rSceneNode->GetField(EBuildingBlocksStringField::GeneralEntityClassName).c_str();
	}
	else
	{
		const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::GeneralEntityClassName);
		if (const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(rClassName.c_str()))
		{
			cacheKey += CBuildingBlocks_GeneralEntitySpawner::CreateUID(pEntityClass).c_str();
		}
	}

	cacheKey += m_rSceneNode->GetField(EBuildingBlocksStringField::EntityMaterialPath).c_str();
	return CryStringT<char>(cacheKey.c_str());
}

bool CBuildingBlocks_GeneralEntityRenderer::GetShouldCreateWrapper() const
{
	if (m_previewConfigDef.GetRootStruct() != nullptr)
	{
		return static_cast<bool>(gEnv->pGame->GetClientActor());
	}

	const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::GeneralEntityClassName);
	return gEnv->pEntitySystem->GetClassRegistry()->FindClass(rClassName.c_str()) != nullptr;
}

void CBuildingBlocks_GeneralEntityRenderer::OnSpawned(IEntity& rEntity)
{
	if (m_isLightGroup)
	{
		if (const TComponentPtr<IEntityComponentLightGroup> lightGroup = rEntity.GetComponent<IEntityComponentLightGroup>())
		{
			IComponent::RequestSingleComponentUpdate(lightGroup.get(), IComponent::EComponentUpdate_0);
			if (IBuildingBlocksRenderToTextureOwner* const pRttOwner = m_rSceneNode->GetPreviewScene().GetRenderToTextureOwner())
			{
				lightGroup->RegisterRenderToTextureOwner(pRttOwner);
			}
			else if (const IEntityPtr pLightGroupEntity = lightGroup->GetEntity())
			{
				pLightGroupEntity->Activate(m_rSceneNode->GetLocalIsActive(), true, false);
			}
		}
	}

	if (m_pEntityWrapper->GetCacheKey() == m_pEntityWrapper->GetSpawnerCacheKey()
		&& m_previewConfigDef.GetRootStruct() != nullptr)
	{
		if (const TComponentPtr<IItemPortContainer> pItemPorts = rEntity.GetComponent<IItemPortContainer>())
		{
			RefreshGeneralLoadout(pItemPorts);
			if (rEntity.GetComponent<IEntityAnimationController>() == nullptr)
			{
				if (ICharacterInstance* const pCharacter = pItemPorts->GetCharacterInstance())
				{
					if (ISkeletonAnim* const pSkeletonAnim = pCharacter->GetISkeletonAnim())
					{
						pSkeletonAnim->ClearFIFOLayer(0u);
						CryCharAnimationParams params;
						params.m_nLayerID = 0;
						params.m_nFlags = 1;
						const SItemPreview_Config* const pPreviewConfig = m_previewConfigDef.GetRootStruct();
						pSkeletonAnim->StartAnimation(pPreviewConfig->m_animationName.c_str(), params);
						RequestUpdateBounds();
					}
				}
			}
		}
	}

	RefreshEntityClassName();
}

void CBuildingBlocks_GeneralEntityRenderer::RefreshGeneralLoadout(const TComponentPtr<IItemPortContainer> itemPortContainer)
{
	const SItemPreview_Config* const pPreviewConfig = m_previewConfigDef.GetRootStruct();
	if (pPreviewConfig == nullptr)
	{
		return;
	}

	const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(m_className.c_str());
	if (pEntityClass == nullptr)
	{
		return;
	}

	const EItemType itemType = GetItemTypeFromClass(pEntityClass);
	const DCString& rLoadoutName = pPreviewConfig->GetSkinnedLoadoutNameByItemType(itemType);

	SItemPortLoadoutParams loadout;
	if (const std::shared_ptr<const SItemPortLoadoutParams> pParams =
		gEnv->pGame->GetIGameFramework()->GetIItemPortSystem()->GetLoadoutParams(rLoadoutName.c_str()))
	{
		loadout = *pParams;
	}

	loadout.wear = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityWear);
	loadout.dirt = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityDirt);

	if (!InsertItemIntoLoadout(itemType, m_className.c_str(), &loadout))
	{
		const char* const szItemType = SItemType::FromEnum(itemType, "UNDEFINED");
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] Failed to insert '%s' which is of type '%s' into loadout '%s'",
			m_className.c_str(),
			szItemType,
			rLoadoutName.c_str());
	}

	if (m_spawnBatch != 0)
	{
		gEnv->pEntitySystem->CancelLocalEntitySpawnBatch(m_spawnBatch);
		m_spawnBatch = 0;
	}

	std::unique_ptr<ILocalEntitySpawnBatch> pSpawnBatch = gEnv->pEntitySystem->CreateLocalEntitySpawnBatch(
		"CBuildingBlocks_GeneralEntityRenderer::RefreshGeneralLoadout",
		itemPortContainer->GetEntityId());
	if (pSpawnBatch != nullptr)
	{
		CLoadoutSpawnBatchHelper spawnBatchHelper;
		spawnBatchHelper(
			itemPortContainer.get(),
			loadout,
			pSpawnBatch->GetCreationBatch().get(),
			8u,
			CigFunction<void(SEntitySpawnParams&, std::shared_ptr<IEntitySnapshot>)>(),
			false);
		m_spawnBatch = gEnv->pEntitySystem->SubmitLocalEntitySpawnBatch(std::move(pSpawnBatch));
	}
}

void CBuildingBlocks_GeneralEntityRenderer::RefreshEntityClassName()
{
	const CryStringT<char>& rClassName = m_rSceneNode->GetField(EBuildingBlocksStringField::GeneralEntityClassName);
	if (m_className == rClassName)
	{
		return;
	}

	m_className = rClassName;
	if (m_pEntityWrapper != nullptr)
	{
		if (m_isLightGroup)
		{
			if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
			{
				if (const TComponentPtr<IEntityComponentLightGroup> lightGroup = entityPtr->QueryComponent<IEntityComponentLightGroup>())
				{
					if (IBuildingBlocksRenderToTextureOwner* const pRttOwner = m_rSceneNode->GetPreviewScene().GetRenderToTextureOwner())
					{
						lightGroup->UnregisterRenderToTextureOwner(pRttOwner);
					}
				}
			}
		}
		DestroyWrapper();
	}

	if (const IEntityClass* const pEntityClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(m_className.c_str()))
	{
		m_isLightGroup = pEntityClass->HasClassComponent(
			gEnv->pEntityComponentSystem->GetComponentId("EntityComponentLightGroup"));
	}
}

void CBuildingBlocks_GeneralEntityRenderer::OnUpdate()
{
	if (m_rSceneNode->IsDirty(0x81000uLL))
	{
		RefreshEntityClassName();
	}

	if (m_rSceneNode->IsDirty(0x1000000uLL) && m_pEntityWrapper != nullptr)
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			if (const TComponentPtr<IItemPortContainer> pItemPorts = entityPtr->GetComponent<IItemPortContainer>())
			{
				RefreshGeneralLoadout(pItemPorts);
			}
		}
	}
}

bool CBuildingBlocks_GeneralEntityRenderer::GetIsActive() const
{
	return !m_className.empty();
}
