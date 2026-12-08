#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ActorEntityRenderer.h"

#include "BuildingBlocks/BuildingBlocks_ActorEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "EntityService_EntityWrapper.h"
#include <CryAnimation/ICryAnimation.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityAnimationController.h>
#include <CryGame/Actor/ISCActorDNAComponent.h>
#include <CryGame/IGame.h>
#include <CryGame/ISaveManager.h>
#include <CryGame/Items/IItemPortContainer.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <cstdlib>

static void UpdateAnimationImpl(ISkeletonAnim& rSkeletonAnim, const CryStringT<char>& animName, uint32 layerId)
{
	rSkeletonAnim.ClearFIFOLayer(layerId);
	if (!animName.empty())
	{
		CryCharAnimationParams params;
		params.m_nLayerID = layerId;
		params.m_nFlags = 2;
		rSkeletonAnim.StartAnimation(animName.c_str(), params);
	}
}

IUIEntityServiceSpawner* CBuildingBlocks_ActorEntityRenderer::CreateEntitySpawner() const
{
	return new CBuildingBlocks_ActorEntitySpawner(gEnv->pGame->GetClientActor());
}

CryStringT<char> CBuildingBlocks_ActorEntityRenderer::OnCalculateCacheKey() const
{
	return CBuildingBlocks_ActorEntitySpawner::CreateCacheKey(gEnv->pGame->GetClientActor());
}

bool CBuildingBlocks_ActorEntityRenderer::GetShouldCreateWrapper() const
{
	return static_cast<bool>(gEnv->pGame->GetClientActor());
}

void CBuildingBlocks_ActorEntityRenderer::OnSpawned(IEntity& rEntity)
{
	if (const TComponentPtr<IItemPortContainer> pItemPorts = rEntity.GetComponent<IItemPortContainer>())
	{
		if (rEntity.GetComponent<IEntityAnimationController>() == nullptr)
		{
			if (ICharacterInstance* const pCharacter = pItemPorts->GetCharacterInstance())
			{
				if (ISkeletonAnim* const pSkeletonAnim = pCharacter->GetISkeletonAnim())
				{
					pSkeletonAnim->SetAnimationDrivenMotion(GetPreviewScene().IsRenderToTexture());
					RefreshIdleAnim(*pSkeletonAnim);
					UpdateAnimationImpl(*pSkeletonAnim, m_rSceneNode->GetField(EBuildingBlocksStringField::ActorEntityFacialName), 21u);
					RefreshActorDNA();
				}
			}
		}
		rEntity.SetForceUpdate(true);
	}
}

void CBuildingBlocks_ActorEntityRenderer::OnUpdate()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
	if (!entityPtr)
	{
		return;
	}

	const bool idleDirty = m_rSceneNode->IsDirty(0x81000uLL);
	const bool facialDirty = m_rSceneNode->IsDirty(0x82000uLL);
	const bool dnaDirty = m_rSceneNode->IsDirty(0x84000uLL);

	if (idleDirty || facialDirty)
	{
		if (const TComponentPtr<IItemPortContainer> pItemPorts = entityPtr->GetComponent<IItemPortContainer>())
		{
			if (entityPtr->GetComponent<IEntityAnimationController>() == nullptr)
			{
				if (ICharacterInstance* const pCharacter = pItemPorts->GetCharacterInstance())
				{
					if (ISkeletonAnim* const pSkeletonAnim = pCharacter->GetISkeletonAnim())
					{
						if (idleDirty)
						{
							RefreshIdleAnim(*pSkeletonAnim);
						}
						if (facialDirty)
						{
							UpdateAnimationImpl(*pSkeletonAnim, m_rSceneNode->GetField(EBuildingBlocksStringField::ActorEntityFacialName), 21u);
						}
					}
				}
			}
		}
	}

	if (dnaDirty)
	{
		RefreshActorDNA();
	}
}

void CBuildingBlocks_ActorEntityRenderer::RefreshIdleAnim(ISkeletonAnim& rSkeletonAnim)
{
	UpdateAnimationImpl(rSkeletonAnim, m_rSceneNode->GetField(EBuildingBlocksStringField::ActorEntityIdleName), 0u);
	RequestUpdateBounds();
}

void CBuildingBlocks_ActorEntityRenderer::RefreshActorDNA()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
	if (!entityPtr)
	{
		return;
	}

	const TComponentPtr<ISCActorDNAComponent> pDNAComponent = entityPtr->GetComponent<ISCActorDNAComponent>();
	if (!pDNAComponent)
	{
		return;
	}

	const CryStringT<char>& rDNAString = m_rSceneNode->GetField(EBuildingBlocksStringField::ActorEntityDNAString);
	if (rDNAString[0] == '@')
	{
		if (rDNAString.length() > 12 && rDNAString.compareNoCase(0, 12, "@//saveslot:") != 0)
		{
			if (ISaveManager* const pSaveManager = gEnv->pGame->GetISaveManager())
			{
				pSaveManager->LoadEntityFromCustomizedCharacter(entityPtr, static_cast<uint32>(std::atoi(rDNAString.c_str() + 12)));
			}
		}
	}
	else if (rDNAString.empty())
	{
		pDNAComponent->SetHasFixedDNA(false);
	}
	else
	{
		pDNAComponent->SetHasFixedDNA(true);
		pDNAComponent->SetDNAString(rDNAString);
	}
}
