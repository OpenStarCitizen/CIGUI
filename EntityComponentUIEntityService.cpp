#include "StdAfx.h"
#include "EntityComponentUIEntityService.h"

#include "CIGUICVars.h"
#include "UIEntityService/UIEntityService_EntityWrapper.h"
#include <CryCore/Events/ECUS/Events.h>
#include <CryCore/Events/Notification.h>
#include <CryCore/StlUtils.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryRenderer/IRenderToTexture.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <ICIGUI/IEntityComponentUIBuildingBlocks.h>
#include <ICIGUI/IUIEntityServiceEventListener.h>
#include <ICIGUI/IUIEntityServiceSpawner.h>
#include <ICIGUI/IUIEntityServiceWrapper.h>
#include <algorithm>
#include <cstddef>

const SBindingsStructDef& SBindingsImageSources::StructureDef(bool registerStruct)
{
	static bool s_isRegistered = false;
	if (registerStruct)
	{
		s_isRegistered = true;
	}
	else if (!s_isRegistered)
	{
		CryFatalError("[Bindings] Structure: SBindingsImageSources not registered. Please add a call to RegisterBindingsStructure<SBindingsImageSources>()");
	}
	static SBindingsStructMemberDef s_membersDef[] =
	{
		{ "isActive", offsetof(SBindingsImageSources, m_isActive) }
	};
	static SBindingsStructDef s_structDef =
	{
		"SBindingsImageSources",
		s_membersDef,
		1
	};
	return s_structDef;
}

const SBindingsStructDef* SBindingsImageSources::GetStructureDef() const
{
	return &StructureDef();
}

const char* SBindingsImageSources::GetTypeName() const
{
	return StructureDef().m_name;
}

const SBindingsStructDef& SBindingsWrapperStatus::StructureDef(bool registerStruct)
{
	static bool s_isRegistered = false;
	if (registerStruct)
	{
		s_isRegistered = true;
	}
	else if (!s_isRegistered)
	{
		CryFatalError("[Bindings] Structure: SBindingsWrapperStatus not registered. Please add a call to RegisterBindingsStructure<SBindingsWrapperStatus>()");
	}
	static SBindingsStructMemberDef s_membersDef[] =
	{
		{ "spawned", offsetof(SBindingsWrapperStatus, m_spawned) }
	};
	static SBindingsStructDef s_structDef =
	{
		"SBindingsWrapperStatus",
		s_membersDef,
		1
	};
	return s_structDef;
}

const SBindingsStructDef* SBindingsWrapperStatus::GetStructureDef() const
{
	return &StructureDef();
}

const char* SBindingsWrapperStatus::GetTypeName() const
{
	return StructureDef().m_name;
}

CIGInplaceTrie<EComponentTypeIndex>::SEntry SUIEntityServiceEntityComponentParams::GetComponentIdFromRecord() const
{
	return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIEntityService");
}

const char* SUIEntityServiceEntityComponentParams::GetTypeName() const
{
	return "UIEntityServiceEntityComponentParams";
}

const CStringHash SUIEntityServiceEntityComponentParams::GetTypeNameHash() const
{
	static unsigned int hashId = CStringHash("UIEntityServiceEntityComponentParams").GetHash();
	return CStringHash(hashId);
}

struct EntityComponentUIEntityServiceAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIEntityService> _creator(2);
		IComponent::RegisterComponentFactory(&_creator);
	}

	virtual void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();
		static CRecordCreator<SUIEntityServiceEntityComponentParams> creator;
		static SDataCoreFieldDesc defs[] =
		{
			{ "immediateTransforms", offsetof(SUIEntityServiceEntityComponentParams, m_enableImmediateTransforms), sizeof(bool), eDataCoreFieldType_Bool, false, nullptr }
		};
		pDC->RegisterStruct("UIEntityServiceEntityComponentParams", &creator, defs, 1u, "DataForgeComponentParams", false, sizeof(SUIEntityServiceEntityComponentParams));
	}
};

static EntityComponentUIEntityServiceAutoRegComponent g__EntityComponentUIEntityServiceAutoRegComponent;

struct EntityComponentUIEntityService_AutoRegister : public IDataCoreStructureAutoRegister
{
	virtual void Register() override
	{
		SBindingsImageSources::StructureDef(true);
		SBindingsWrapperStatus::StructureDef(true);
	}
};

static EntityComponentUIEntityService_AutoRegister s__EntityComponentUIEntityService_AutoRegister;

CEntityComponentUIEntityService::CEntityComponentUIEntityService()
	: m_activeBatchId(0)
	, m_idCount(0)
	, m_requestSingleUpdate(ESingleUpdateRequest::None)
	, m_isHolographic(false)
	, m_bAggregateCompleteBoundsInRange(false)
{
}

void CEntityComponentUIEntityService::PostInitialize()
{
	const TComponentPtr<const IEntityComponentUIBindingsVendor> pBindings = GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>();
	if (pBindings)
	{
		CryStackStringT<char, 512> urlPathWrapper;
		urlPathWrapper.Format("%llu_%s", GetEntityId().m_value, "entity_wrapper");

		CryStackStringT<char, 512> urlPathImageSources;
		urlPathImageSources.Format("%llu_%s", GetEntityId().m_value, "imageSources");

		pBindings->RegisterVariable(m_bvWrappers, urlPathWrapper.c_str(), TComponentPtr<IComponent>(), -1);
		pBindings->RegisterVariable(m_bvImageSources, urlPathImageSources.c_str(), TComponentPtr<IComponent>(), -1);
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[EntityService] PostInitialize : Required Bindings Vendor for '%s' can not be found", GetEntity()->GetName());
	}

	m_bvImageSources.Resize(15);
	for (SBindingsImageSources& imageSource : m_bvImageSources)
	{
		imageSource.m_isActive = false;
	}
}

void CEntityComponentUIEntityService::Done()
{
	Clear();
}

void CEntityComponentUIEntityService::Clear()
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");
	m_openBatchPtr.reset();
	if (m_activeBatchId != 0)
	{
		gEnv->pEntitySystem->CancelLocalEntitySpawnBatch(m_activeBatchId);
		m_activeBatchId = 0;
	}
	m_bvImageSources.Clear();
	m_bvWrappers.Clear();
	m_releasedWrapperPool.clear();
	m_idCount = 0;
}

void CEntityComponentUIEntityService::RegisterWithExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		if (DebugGuiUser::IUIEntityServiceMonitor* pMonitor = static_cast<DebugGuiUser::IUIEntityServiceMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_EntityService)))
		{
			pMonitor->AddEntityService(GetComponentPtr());
		}
	}
}

void CEntityComponentUIEntityService::UnregisterFromExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		if (DebugGuiUser::IUIEntityServiceMonitor* pMonitor = static_cast<DebugGuiUser::IUIEntityServiceMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_EntityService)))
		{
			pMonitor->RemoveEntityService(GetComponentPtr());
		}
	}
}

uint64 CEntityComponentUIEntityService::GetEventSubscriptions() const
{
	return ENTITY_EVENT_BIT(ENTITY_EVENT_XFORM) | ENTITY_EVENT_BIT(ENTITY_EVENT_MOVE_TO_ZONE);
}

void CEntityComponentUIEntityService::ProcessEvent(SEntityEvent& evt)
{
	if (!m_eventListeners.empty())
	{
		if (IEntity* pEntity = GetEntity())
		{
			CryAutoReadLock<CIGRWLock> lock(m_lock, "m_lock");
			const QuatTS_tpl<double> zoneTransform = pEntity->GetZoneTM();
			if (evt.event == ENTITY_EVENT_XFORM)
			{
				for (IUIEntityServiceEventListener* pListener : m_eventListeners)
				{
					pListener->OnXForm(zoneTransform);
				}
			}
			else if (evt.event == ENTITY_EVENT_MOVE_TO_ZONE)
			{
				IZone* pZone = pEntity->GetZone();
				for (IUIEntityServiceEventListener* pListener : m_eventListeners)
				{
					pListener->OnMoveToZone(pZone);
				}
			}
		}
	}
}

IEntityPtr CEntityComponentUIEntityService::GetHost() const
{
	IEntityPtr hostPtr = GetEntityPtr();
	if (!hostPtr || hostPtr->IsGarbage())
	{
		return IEntityPtr();
	}
	return hostPtr;
}

IUIEntityServiceWrapper* CEntityComponentUIEntityService::RequestWrapper(const CryStringT<char>& rCacheKey, IBuildingBlocksPreviewScene& rPreviewScene, const IUIEntityServiceSpawner* pSpawner)
{
	if (pSpawner == nullptr)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[EntityService] RequestWrapper : Null wrapper passed to '%s'", GetEntity()->GetName());
		return nullptr;
	}

	if (!m_bvWrappers.IsRegistered())
	{
		return nullptr;
	}

	CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");

	if (g_pCIGUICVars->ui_entityservice.poolSize != 0 && !rCacheKey.empty())
	{
		stl::find_and_erase_all_if(m_releasedWrapperPool, [](const std::shared_ptr<IUIEntityServiceWrapper>& pWrapper) -> bool
		{
			const IEntityPtr entityPtr = pWrapper->GetEntity();
			return !entityPtr || entityPtr->IsGarbage();
		});

		std::list<std::shared_ptr<IUIEntityServiceWrapper>>::iterator it = std::find_if(
			m_releasedWrapperPool.begin(),
			m_releasedWrapperPool.end(),
			[&rCacheKey](const std::shared_ptr<IUIEntityServiceWrapper>& pWrapper) -> bool
			{
				return pWrapper->GetCacheKey().compare(rCacheKey) == 0;
			});

		if (it != m_releasedWrapperPool.end())
		{
			const int id = (*it)->GetID();
			SBindingsWrapperStatus& status = m_bvWrappers[id];
			status.m_pWrapper = *it;
			status.m_pWrapper->SetPreviewScene(&rPreviewScene);
			status.m_pWrapper->SetSpawner(pSpawner);
			status.m_pWrapper->SetStatusURL(status.GetURL());
			status.m_pWrapper->Hide(false);
			const IEntityPtr entityPtr = status.m_pWrapper->GetEntity();
			status.m_spawned = static_cast<bool>(entityPtr);

			if (g_pCIGUICVars->ui_entityservice.logVerbosity == 1)
			{
				CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[EntityService] RequestWrapper : ERASE cache hit for: %s", rCacheKey.c_str());
			}

			m_releasedWrapperPool.erase(it);
			return status.m_pWrapper.get();
		}
	}

	if (g_pCIGUICVars->ui_entityservice.logVerbosity == 1)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[EntityService] RequestWrapper : Cache miss for: %s, creating %s", rCacheKey.c_str(), pSpawner->GetCacheKey().c_str());
	}

	bool createdBatch = false;
	if (!m_openBatchPtr)
	{
		m_openBatchPtr = gEnv->pEntitySystem->CreateLocalEntitySpawnBatch("CEntityComponentUIEntityService::RequestWrapper", GetEntityId());
		EnableComponentUpdate(EComponentUpdate_0);
		createdBatch = true;
		if (!m_openBatchPtr)
		{
			return nullptr;
		}
	}

	std::shared_ptr<IUIEntityServiceWrapper> wrapperPtr = std::make_shared<CUIEntityService_EntityWrapper>(m_idCount, pSpawner, rPreviewScene, GetEntityPtr());
	if (!wrapperPtr || !wrapperPtr->Spawn(m_openBatchPtr))
	{
		if (createdBatch)
		{
			m_openBatchPtr.reset();
			DisableComponentUpdate(EComponentUpdate_0);
		}
		return nullptr;
	}

	SBindingsWrapperStatus& status = m_bvWrappers[m_idCount];
	status.m_pWrapper = wrapperPtr;
	status.m_pWrapper->SetStatusURL(status.GetURL());
	status.m_spawned = false;
	++m_idCount;
	return status.m_pWrapper.get();
}

void CEntityComponentUIEntityService::ReleaseWrapper(IUIEntityServiceWrapper*& pWrapper, const CryStringT<char>& rCacheKey)
{
	if (pWrapper == nullptr)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[EntityService] ReleaseWrapper : Null wrapper passed");
		return;
	}

	CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");

	const int id = pWrapper->GetID();
	CBindingsMap<int, SBindingsWrapperStatus, SStandardBindingsMapKeyAnnotator>::iterator it = m_bvWrappers.Find(id);
	if (it == m_bvWrappers.End())
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[EntityService] ReleaseWrapper : Attempting to delete a wrapper not owned by the service");
		return;
	}

	if (rCacheKey.empty())
	{
		it->second.m_pWrapper->SetPreviewScene(nullptr);
	}
	else if (g_pCIGUICVars->ui_entityservice.poolSize != 0)
	{
		if (!GetEntity()->IsGarbage())
		{
			const IEntityPtr entityPtr = it->second.m_pWrapper->GetEntity();
			if (entityPtr)
			{
				it->second.m_pWrapper->Hide(true);
				it->second.m_pWrapper->SetPreviewScene(nullptr);
				it->second.m_pWrapper->UpdateCacheKey(rCacheKey);
				it->second.m_spawned = false;

				if (g_pCIGUICVars->ui_entityservice.logVerbosity == 1)
				{
					CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[EntityService] ReleaseWrapper : PUSH cache entry for: %s", rCacheKey.c_str());
				}

				m_releasedWrapperPool.push_front(std::move(it->second.m_pWrapper));

				const size_t maxPoolSize = static_cast<size_t>(std::max(0, g_pCIGUICVars->ui_entityservice.poolSize));
				while (m_releasedWrapperPool.size() > maxPoolSize)
				{
					if (g_pCIGUICVars->ui_entityservice.logVerbosity == 1)
					{
						CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[EntityService] ReleaseWrapper : POP cache entry for: %s", rCacheKey.c_str());
					}
					m_releasedWrapperPool.pop_back();
				}
			}
		}
	}

	m_bvWrappers.Erase(it);
}

void CEntityComponentUIEntityService::DoTransformRefresh()
{
	const SUIEntityServiceEntityComponentParams& params = static_cast<const SUIEntityServiceEntityComponentParams&>(GetDataCoreParams());
	if (params.m_enableImmediateTransforms && m_requestSingleUpdate == ESingleUpdateRequest::None)
	{
		m_requestSingleUpdate = ESingleUpdateRequest::Requested;
		RequestSingleComponentUpdate(EComponentUpdate_1);
	}
}

void CEntityComponentUIEntityService::AddListener(IUIEntityServiceEventListener* pListener)
{
	CRY_ASSERT(pListener);
	CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");
	m_eventListeners.emplace(pListener);
}

void CEntityComponentUIEntityService::RemoveListener(IUIEntityServiceEventListener* pListener)
{
	CRY_ASSERT(pListener);
	CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");
	m_eventListeners.erase(pListener);
}

void CEntityComponentUIEntityService::SetAsHolographicObject(bool isHolographic)
{
	if (m_isHolographic != isHolographic)
	{
		m_isHolographic = isHolographic;
		CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");
		for (const std::pair<const int, SBindingsWrapperStatus>& entry : m_bvWrappers)
		{
			if (IUIEntityServiceWrapper* pWrapper = entry.second.m_pWrapper.get())
			{
				if (const IEntityPtr entityPtr = pWrapper->GetEntity())
				{
					if (IEntity* pEntity = entityPtr.get())
					{
						if (TComponentPtr<IEntityRenderProxy> pRenderProxy = pEntity->GetComponent<IEntityRenderProxy>())
						{
							pRenderProxy->SetAsHolographicObject(isHolographic);
						}
					}
				}
			}
		}
	}
}

bool CEntityComponentUIEntityService::GetIsHolographic() const
{
	return m_isHolographic;
}

std::weak_ptr<SRenderToTextureObjectWrapper> CEntityComponentUIEntityService::GetImageSource(RuntimeImageSource::Enum imageSource) const
{
	if (static_cast<int>(imageSource) >= 15)
	{
		return std::weak_ptr<SRenderToTextureObjectWrapper>();
	}
	return m_runtimeImageSources[static_cast<size_t>(imageSource)];
}

void CEntityComponentUIEntityService::AddRenderLayerNodeToRuntimeImages(IRenderNode* pRenderNode, uint8 renderLayer)
{
	if (pRenderNode != nullptr)
	{
		ForEachRuntimeRTTO([pRenderNode, renderLayer](IRenderToTextureObject* pRTTO) -> void
		{
			if (renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
			{
				IRenderToTextureObject::SOverrideParams overrideParams;
				pRTTO->MT_AddRenderNode(pRenderNode, overrideParams);
			}
		});
	}
}

void CEntityComponentUIEntityService::RemoveRenderLayerNodeFromRuntimeImages(IRenderNode* pRenderNode, uint8 renderLayer)
{
	if (pRenderNode != nullptr)
	{
		ForEachRuntimeRTTO([pRenderNode, renderLayer](IRenderToTextureObject* pRTTO) -> void
		{
			if (renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
			{
				pRTTO->MT_RemoveRenderNode(pRenderNode, false);
			}
		});
	}
}

CBindingsURL CEntityComponentUIEntityService::GetActiveImageSourceURL(RuntimeImageSource::Enum imageSource) const
{
	if (static_cast<int>(imageSource) >= 15)
	{
		return CBindingsURL();
	}
	return m_bvImageSources[static_cast<size_t>(imageSource)].m_isActive.GetURL();
}

void CEntityComponentUIEntityService::FetchInfo(SEntityServiceInfo& rOUT_Info) const
{
	rOUT_Info.m_activeCount = m_bvWrappers.Size();
	rOUT_Info.m_poolCount = m_releasedWrapperPool.size();
}

void CEntityComponentUIEntityService::ForEachActiveEntry(const CigFunction<void(int, const IUIEntityServiceWrapper&)>& cb) const
{
	for (const std::pair<const int, SBindingsWrapperStatus>& entry : m_bvWrappers)
	{
		cb(entry.first, *entry.second.m_pWrapper);
	}
}

void CEntityComponentUIEntityService::AddAllRenderLayerNodesToRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer)
{
	if (pRTTO != nullptr && renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
	{
		ForEachActiveEntry([pRTTO, renderLayer](int id, const IUIEntityServiceWrapper& rWrapper) -> void
		{
			if (const IBuildingBlocksPreviewScene* pScene = rWrapper.GetPreviewScene())
			{
				if (pScene->GetRenderLayer() == renderLayer)
				{
					if (const IEntityPtr entityPtr = rWrapper.GetEntity())
					{
						if (IEntity* pEntity = entityPtr.get())
						{
							if (TComponentPtr<IEntityRenderProxy> pRenderProxy = pEntity->GetComponent<IEntityRenderProxy>())
							{
								if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
								{
									IRenderToTextureObject::SOverrideParams overrideParams;
									pRTTO->MT_AddRenderNode(pRenderNode, overrideParams);
								}
							}
						}
					}
				}
			}
		});
	}
}

void CEntityComponentUIEntityService::RemoveAllRenderLayerNodesFromRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer)
{
	if (pRTTO != nullptr && renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
	{
		ForEachActiveEntry([pRTTO, renderLayer](int id, const IUIEntityServiceWrapper& rWrapper) -> void
		{
			if (const IBuildingBlocksPreviewScene* pScene = rWrapper.GetPreviewScene())
			{
				if (pScene->GetRenderLayer() == renderLayer)
				{
					if (const IEntityPtr entityPtr = rWrapper.GetEntity())
					{
						if (IEntity* pEntity = entityPtr.get())
						{
							if (TComponentPtr<IEntityRenderProxy> pRenderProxy = pEntity->GetComponent<IEntityRenderProxy>())
							{
								if (IRenderNode* pRenderNode = pRenderProxy->GetRenderNode())
								{
									pRTTO->MT_RemoveRenderNode(pRenderNode, false);
								}
							}
						}
					}
				}
			}
		});
	}
}

void CEntityComponentUIEntityService::ForEachRuntimeRTTO(const CigFunction<void(IRenderToTextureObject*)>& cb)
{
	for (const std::weak_ptr<SRenderToTextureObjectWrapper>& weakWrapper : m_runtimeImageSources)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> wrapper = weakWrapper.lock())
		{
			if (IRenderToTextureObject* pRTTO = wrapper->m_pRTTO.get())
			{
				cb(pRTTO);
			}
		}
	}

	for (const std::pair<int, std::weak_ptr<SRenderToTextureObjectWrapper>>& entry : m_runtimeVolumes)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> wrapper = entry.second.lock())
		{
			if (IRenderToTextureObject* pRTTO = wrapper->m_pRTTO.get())
			{
				cb(pRTTO);
			}
		}
	}
}

void CEntityComponentUIEntityService::DebugGUI_ClearPool()
{
	m_releasedWrapperPool.clear();
}

void CEntityComponentUIEntityService::DebugGUI_ForEachPoolEntry(const CigFunction<void(const IUIEntityServiceWrapper&)>& cb) const
{
	for (const std::shared_ptr<IUIEntityServiceWrapper>& pEntry : m_releasedWrapperPool)
	{
		cb(*pEntry);
	}
}

void CEntityComponentUIEntityService::HandleComponentEvent(const SCEvtNotify_EntitySpawnNotification& evt)
{
	const IEntityPtr entityPtr = evt.m_entityPtr;
	if (entityPtr)
	{
		CryAutoWriteLock<CIGRWLock> lock(m_lock, "m_lock");
		CBindingsMap<int, SBindingsWrapperStatus, SStandardBindingsMapKeyAnnotator>::iterator it = m_bvWrappers.Find(evt.m_userIndex);
		if (it == m_bvWrappers.End())
		{
			gEnv->pEntitySystem->DestroyEntity(entityPtr);
		}
		else
		{
			it->second.m_pWrapper->SetEntity(entityPtr);
			it->second.m_spawned = true;
			if (TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
			{
				pRenderProxy->SetAsHolographicObject(m_isHolographic);
			}
			if (!m_bAggregateCompleteBoundsInRange)
			{
				if (TComponentPtr<const IEntityComponentUIBuildingBlocks> pBuildingBlocks = GetEntity()->GetComponent<IEntityComponentUIBuildingBlocks>())
				{
					pBuildingBlocks->ForceUpdateBounds();
				}
			}
		}
	}
	m_activeBatchId = 0;
}

void CEntityComponentUIEntityService::HandleComponentEvent(const SCEvt_RegisterRuntimeImageSource& evt)
{
	if (static_cast<unsigned int>(evt.m_imageSource - 1) > 0xDu)
	{
		if (evt.m_imageSource == RuntimeImageSource::None)
		{
			CRY_ASSERT_MESSAGE(evt.m_imageSource != RuntimeImageSource::None, "Invalid imageSource %d", static_cast<int>(evt.m_imageSource));
		}
		return;
	}

	if (GetEntity()->IsGarbage())
	{
		return;
	}

	m_runtimeImageSources[static_cast<size_t>(evt.m_imageSource)] = evt.m_rttWrapperPtr;
	m_bvImageSources[static_cast<size_t>(evt.m_imageSource)].m_isActive = true;
	if (std::shared_ptr<SRenderToTextureObjectWrapper> rttWrapper = evt.m_rttWrapperPtr.lock())
	{
		AddAllRenderLayerNodesToRTTO(rttWrapper->m_pRTTO.get(), 8);
	}
}

void CEntityComponentUIEntityService::HandleComponentEvent(const SCEvt_UnregisterRuntimeImageSource& evt)
{
	if (evt.m_imageSource != RuntimeImageSource::None)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> rttWrapper = m_runtimeImageSources[static_cast<size_t>(evt.m_imageSource)].lock())
		{
			RemoveAllRenderLayerNodesFromRTTO(rttWrapper->m_pRTTO.get(), 8);
		}
		m_runtimeImageSources[static_cast<size_t>(evt.m_imageSource)].reset();
		m_bvImageSources[static_cast<size_t>(evt.m_imageSource)].m_isActive = false;
	}
}

void CEntityComponentUIEntityService::HandleComponentEvent(const SCEvt_UnregisterRuntimeVolume& evt)
{
	VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>>::iterator it = m_runtimeVolumes.find(evt.m_rttoId);
	if (it != m_runtimeVolumes.end())
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> rttWrapper = it->second.lock())
		{
			RemoveAllRenderLayerNodesFromRTTO(rttWrapper->m_pRTTO.get(), 8);
		}
		m_runtimeVolumes.erase(it);
	}
}
