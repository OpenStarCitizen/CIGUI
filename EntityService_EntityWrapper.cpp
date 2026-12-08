#include "StdAfx.h"
#include "EntityService_EntityWrapper.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "EntityComponentUIEntityService.h"
#include <Cry3DEngine/IMaterial.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryGame/Items/IItemPortContainer.h>
#include <CrySolarSystem/ISolarSystem.h>
#include <algorithm>

CUIEntityService_EntityWrapper::CUIEntityService_EntityWrapper(int uid, const IUIEntityServiceSpawner* rSpawner, IBuildingBlocksPreviewScene* rPreviewScene, IEntityPtr hostPtr)
	: m_spawnerPtr(rSpawner)
	, m_entityPtr()
	, m_hostPtr(hostPtr)
	, m_overrideMaterial(nullptr)
	, m_pPreviewScene(rPreviewScene)
	, m_uid(uid)
	, m_cacheKey(rSpawner->GetCacheKey())
	, m_isHidden(true)
	, m_isIncludedInGroundingEffects(true)
{
}

CUIEntityService_EntityWrapper::~CUIEntityService_EntityWrapper()
{
	IBuildingBlocksRenderToTextureOwner* pRttOwner = m_pPreviewScene != nullptr ? m_pPreviewScene->GetRenderToTextureOwner() : nullptr;

	for (IEntityPtr entityPtr : m_entDependencies)
	{
		if (entityPtr)
		{
			if (pRttOwner != nullptr && !m_isHidden)
			{
				const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
				if (pRenderProxy)
				{
					if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
					{
						pRttOwner->RemoveRenderNode(pRenderNode, false);
					}
				}
			}

			const TComponentPtr<IItemPortContainer> pItemPorts = entityPtr->GetComponent<IItemPortContainer>();
			if (pItemPorts)
			{
				pItemPorts->RemoveListener(this);
			}
		}
	}

	if (m_entityPtr)
	{
		gEnv->pEntitySystem->DestroyEntity(m_entityPtr);
	}
}

void CUIEntityService_EntityWrapper::SetSpawner(const IUIEntityServiceSpawner* pSpawner)
{
	m_spawnerPtr.reset(pSpawner);
}

void CUIEntityService_EntityWrapper::SetPreviewScene(IBuildingBlocksPreviewScene* pPreviewScene)
{
	m_pPreviewScene = pPreviewScene;
}

bool CUIEntityService_EntityWrapper::SpawnEntity(std::unique_ptr<ILocalEntitySpawnBatch>& rSpawnBatch) const
{
	if (!m_spawnerPtr)
	{
		return false;
	}

	EntityId hostZoneId = m_hostPtr->GetZoneId();
	if (m_pPreviewScene != nullptr && (!m_pPreviewScene->IsAttachedToParent() || m_pPreviewScene->GetRenderToTextureOwner() != nullptr))
	{
		IEntityPtr pSolarSystemEntity = gEnv->pGame->GetIGameFramework()->GetISolarSystem()->GetSolarSystemEntity(m_hostPtr);
		CRY_ASSERT(pSolarSystemEntity != nullptr);
		if (pSolarSystemEntity)
		{
			hostZoneId = pSolarSystemEntity->GetId();
		}
		else
		{
			hostZoneId = INVALID_ENTITYID;
		}
	}

	return m_spawnerPtr->Spawn(rSpawnBatch, m_hostPtr->GetId(), hostZoneId, m_uid);
}

void CUIEntityService_EntityWrapper::SetEntity(IEntityPtr entityPtr)
{
	if (entityPtr)
	{
		m_entityPtr = entityPtr;
		AddDependency(entityPtr);
	}

	if (m_overrideMaterial)
	{
		SetOverrideMaterial(m_overrideMaterial);
	}
}

void CUIEntityService_EntityWrapper::SetStatusURL(const CBindingsURL& rStatusURL)
{
	m_statusURL = rStatusURL;
}

void CUIEntityService_EntityWrapper::SetOverrideMaterial(const _smart_ptr<IMaterial>& overrideMaterial)
{
	m_overrideMaterial = overrideMaterial;
	CRY_ASSERT(m_pPreviewScene);

	IBuildingBlocksRenderToTextureOwner* pRttOwner = m_pPreviewScene->GetRenderToTextureOwner();
	if (pRttOwner != nullptr)
	{
		if (!m_isHidden)
		{
			for (IEntityPtr entityPtr : m_entDependencies)
			{
				if (entityPtr)
				{
					const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
					if (pRenderProxy)
					{
						if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
						{
							pRttOwner->UpdateMaterial(pRenderNode, m_overrideMaterial);
						}
					}
				}
			}
		}
	}
	else if (m_entityPtr)
	{
		m_entityPtr->SetMaterial(m_overrideMaterial);
	}
}

const char* CUIEntityService_EntityWrapper::GetOverrideMaterialName()
{
	if (m_overrideMaterial != nullptr)
	{
		return m_overrideMaterial->GetName();
	}
	return "<unknown>";
}

void CUIEntityService_EntityWrapper::Hide(bool hide)
{
	if (m_isHidden != hide)
	{
		if (m_entityPtr)
		{
			for (IEntityPtr entityPtr : m_entDependencies)
			{
				CRY_ASSERT_MESSAGE(entityPtr, "null entity pointer in CUIEntityService_EntityWrapper::Hide");
				if (entityPtr)
				{
					entityPtr->Hide(hide, true);
				}
			}

			CRY_ASSERT(m_pPreviewScene);
			IBuildingBlocksRenderToTextureOwner* pRttOwner = m_pPreviewScene->GetRenderToTextureOwner();
			if (pRttOwner != nullptr)
			{
				for (IEntityPtr entityPtr : m_entDependencies)
				{
					if (entityPtr)
					{
						const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
						if (pRenderProxy)
						{
							if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
							{
								if (hide)
								{
									pRttOwner->RemoveRenderNode(pRenderNode, false);
								}
								else
								{
									pRttOwner->AddRenderNode(pRenderNode, m_overrideMaterial, false);
								}
							}
						}
					}
				}
			}
		}
		m_isHidden = hide;
	}
}

IEntityPtr CUIEntityService_EntityWrapper::GetEntity() const
{
	return m_entityPtr;
}

IBuildingBlocksRenderToTextureOwner* CUIEntityService_EntityWrapper::GetRenderToTextureOwner() const
{
	if (m_pPreviewScene != nullptr)
	{
		return m_pPreviewScene->GetRenderToTextureOwner();
	}
	return nullptr;
}

IBuildingBlocksPreviewScene* CUIEntityService_EntityWrapper::GetPreviewScene() const
{
	return m_pPreviewScene;
}

int CUIEntityService_EntityWrapper::GetID() const
{
	return m_uid;
}

void CUIEntityService_EntityWrapper::UpdateCacheKey(const CryStringT<char>& rCachedKey)
{
	CRY_ASSERT(!m_cacheKey.empty());
	m_cacheKey = rCachedKey;
}

const CryStringT<char>& CUIEntityService_EntityWrapper::GetCacheKey() const
{
	return m_cacheKey;
}

const CBindingsURL& CUIEntityService_EntityWrapper::GetStatusURL() const
{
	return m_statusURL;
}

bool CUIEntityService_EntityWrapper::GetIsIncludedInGroundingEffects() const
{
	return m_isIncludedInGroundingEffects;
}

void CUIEntityService_EntityWrapper::SetIsIncludedInGroundingEffects(bool include)
{
	m_isIncludedInGroundingEffects = include;
}

void CUIEntityService_EntityWrapper::OnEntityAttached(IItemPort* pPort)
{
	if (pPort != nullptr)
	{
		const IEntityPtr attachPtr = pPort->GetCurrAttachPtr();
		if (attachPtr)
		{
			AddDependency(attachPtr);
		}
	}
}

void CUIEntityService_EntityWrapper::AddDependency(IEntityPtr entityPtr)
{
	if (!entityPtr)
	{
		return;
	}

	if (std::find(m_entDependencies.begin(), m_entDependencies.end(), entityPtr) != m_entDependencies.end())
	{
		return;
	}

	m_entDependencies.push_back(entityPtr);
	entityPtr->Hide(m_isHidden, true);

	if (m_pPreviewScene != nullptr)
	{
		if (!m_isHidden)
		{
			IBuildingBlocksRenderToTextureOwner* pRttOwner = m_pPreviewScene->GetRenderToTextureOwner();
			if (pRttOwner != nullptr)
			{
				const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
				if (pRenderProxy)
				{
					if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
					{
						pRttOwner->AddRenderNode(pRenderNode, m_overrideMaterial, false);
					}
				}
			}
		}

		const TComponentPtr<IItemPortContainer> pItemPorts = entityPtr->GetComponent<IItemPortContainer>();
		if (pItemPorts)
		{
			pItemPorts->ForEachAttachedEntity(false, [this](IEntityPtr attachedEntity) -> EPortIteration
			{
				AddDependency(attachedEntity);
				return EPortIteration::Continue;
			});
			pItemPorts->AddListener(this, "[UI] EntityService : EntityWrapper", 125);
		}
	}
	else if (m_overrideMaterial != nullptr)
	{
		entityPtr->SetMaterial(m_overrideMaterial);
	}
}

void CUIEntityService_EntityWrapper::RemoveDependency(IEntityPtr entityPtr)
{
	if (!entityPtr)
	{
		return;
	}

	const std::vector<IEntityPtr>::iterator it = std::find(m_entDependencies.begin(), m_entDependencies.end(), entityPtr);
	if (it == m_entDependencies.end())
	{
		return;
	}

	m_entDependencies.erase(it);

	if (!m_isHidden && m_pPreviewScene != nullptr)
	{
		IBuildingBlocksRenderToTextureOwner* pRttOwner = m_pPreviewScene->GetRenderToTextureOwner();
		if (pRttOwner != nullptr)
		{
			const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
			if (pRenderProxy)
			{
				if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
				{
					pRttOwner->RemoveRenderNode(pRenderNode, false);
				}
			}
		}
	}

	const TComponentPtr<IItemPortContainer> pItemPorts = entityPtr->GetComponent<IItemPortContainer>();
	if (pItemPorts)
	{
		pItemPorts->ForEachAttachedEntity(false, [this](IEntityPtr attachedEntity) -> EPortIteration
		{
			RemoveDependency(attachedEntity);
			return EPortIteration::Continue;
		});
		pItemPorts->RemoveListener(this);
	}
}

void CUIEntityService_EntityWrapper::DebugGUI_ForEachDependency(const CigFunction<void(IEntityPtr)>& cb) const
{
	for (IEntityPtr entityPtr : m_entDependencies)
	{
		cb(entityPtr);
	}
}

CryStringT<char> CUIEntityService_EntityWrapper::GetSpawnerCacheKey() const
{
	if (m_spawnerPtr != nullptr)
	{
		return m_spawnerPtr->GetCacheKey();
	}
	return CryStringT<char>();
}

void CUIEntityService_EntityWrapper::OnEntityDetached(IItemPort* pPort)
{
	OnPortDestroyed(pPort);
}

void CUIEntityService_EntityWrapper::OnPortDestroyed(IItemPort* pPort)
{
	if (pPort != nullptr)
	{
		const IEntityPtr attachPtr = pPort->GetCurrAttachPtr();
		if (attachPtr)
		{
			RemoveDependency(attachPtr);
		}
	}
}
