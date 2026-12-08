#pragma once

#include <Bindings/BindingsArray.h>
#include <Bindings/BindingsMap.h>
#include <Bindings/BindingsStruct.h>
#include <Bindings/BindingsURL.h>
#include <Bindings/BindingsVariables.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/VectorMap.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <CryThreading/CigRWLock.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <ICIGUI/RuntimeImageTypes.h>
#include <array>
#include <list>
#include <memory>
#include <unordered_set>

struct IBuildingBlocksPreviewScene;
struct ILocalEntitySpawnBatch;
struct IRenderNode;
struct IRenderToTextureObject;
struct IUIEntityServiceEventListener;
struct IUIEntityServiceSpawner;
struct IUIEntityServiceWrapper;
struct SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio;
struct SCEvtNotify_EntitySpawnNotification;
struct SCEvt_RegisterRuntimeImageSource;
struct SCEvt_RegisterRuntimeVolume;
struct SCEvt_UnregisterRuntimeImageSource;
struct SCEvt_UnregisterRuntimeVolume;
struct SRenderToTextureObjectWrapper;

struct SBindingsImageSources : public CBindingsStruct
{
	CBindingsVariableBool m_isActive;

	virtual ~SBindingsImageSources() override = default;
	virtual const SBindingsStructDef* GetStructureDef() const override;
	virtual const char* GetTypeName() const override;
	static const SBindingsStructDef& StructureDef(bool registerStruct = false);
};

struct SBindingsWrapperStatus : public CBindingsStruct
{
	CBindingsVariableBool m_spawned;
	std::shared_ptr<IUIEntityServiceWrapper> m_pWrapper;

	virtual ~SBindingsWrapperStatus() override = default;
	virtual const SBindingsStructDef* GetStructureDef() const override;
	virtual const char* GetTypeName() const override;
	static const SBindingsStructDef& StructureDef(bool registerStruct = false);
};

struct SUIEntityServiceEntityComponentParams : public SDataCoreComponentParams
{
	bool m_enableImmediateTransforms = false;

	virtual ~SUIEntityServiceEntityComponentParams() override = default;
	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override { return "DataForgeComponentParams"; }
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override { return CStringHash("DataForgeComponentParams"); }
	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override;
};

class CEntityComponentUIEntityService : public IEntityComponentUIEntityService
{
public:
	enum ESingleUpdateRequest
	{
		None = 0,
		Requested = 1
	};

	CEntityComponentUIEntityService();
	virtual ~CEntityComponentUIEntityService() override = default;

	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIEntityService");
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == IEntityComponentUIEntityService::GetUniqueComponentId())
		{
			return true;
		}
		return IEntityComponentUIEntityService::IsCompatible(componentId);
	}

	virtual void ProcessEvent(SEntityEvent& evt) override;
	virtual uint64 GetEventSubscriptions() const override;
	virtual float GetStreamingAndUpdateRadius() const override { return 1.0f; }

	virtual SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = SComponentUpdateFunction::EActivatePolicy::Manual;
		updateFunction.pThunk = [](IComponent* pThis, const SEntityUpdateContext& rContext) -> void
		{
			CEntityComponentUIEntityService* pSelf = static_cast<CEntityComponentUIEntityService*>(pThis);
			if (pSelf->m_activeBatchId == 0)
			{
				if (pSelf->m_openBatchPtr != nullptr)
				{
					pSelf->m_activeBatchId = gEnv->pEntitySystem->SubmitLocalEntitySpawnBatch(std::move(pSelf->m_openBatchPtr));
				}
				else
				{
					pSelf->DisableComponentUpdate(EComponentUpdate_0);
				}
			}
		};
		updateFunction.eAuthority = 0;
		updateFunction.nEnvironment = EComponentExecutionEnvironment::All;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.nPass = EComponentUpdate_Update;
		return updateFunction;
	}

	virtual SComponentUpdateFunction __RegisterUpdate1__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = SComponentUpdateFunction::EActivatePolicy::Manual;
		updateFunction.pThunk = [](IComponent* pThis, const SEntityUpdateContext& rContext) -> void
		{
			CEntityComponentUIEntityService* pSelf = static_cast<CEntityComponentUIEntityService*>(pThis);
			if (IEntity* pEntity = pSelf->GetEntity())
			{
				pEntity->InvalidateTM(static_cast<EntityXFormFlags>(0x02002000), nullptr);
			}
			pSelf->m_requestSingleUpdate = ESingleUpdateRequest::None;
		};
		updateFunction.eAuthority = 0;
		updateFunction.nEnvironment = EComponentExecutionEnvironment::All;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.nPass = EComponentUpdate_PreRenderUpdate;
		updateFunction.Apply(SComponentRunAfterPass("EntityComponentUIOwner"));
		return updateFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvtNotify_EntitySpawnNotification::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvtNotify_EntitySpawnNotification";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIEntityService*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvtNotify_EntitySpawnNotification*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_PostUpdate;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler1__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_RegisterRuntimeImageSource::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_RegisterRuntimeImageSource";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIEntityService*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvt_RegisterRuntimeImageSource*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler2__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_UnregisterRuntimeImageSource::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_UnregisterRuntimeImageSource";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIEntityService*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvt_UnregisterRuntimeImageSource*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler3__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIEntityService*>(pComponent)->m_bAggregateCompleteBoundsInRange = static_cast<const SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio*>(pEvent)->m_inRange;
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler4__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_RegisterRuntimeVolume::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_RegisterRuntimeVolume";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			CEntityComponentUIEntityService* pSelf = static_cast<CEntityComponentUIEntityService*>(pComponent);
			const SCEvt_RegisterRuntimeVolume& evt = *static_cast<const SCEvt_RegisterRuntimeVolume*>(pEvent);
			if (evt.m_targetEntityId == pSelf->GetEntityId())
			{
				pSelf->m_runtimeVolumes[evt.m_rttoId] = evt.m_rttWrapperPtr;
				if (std::shared_ptr<SRenderToTextureObjectWrapper> rttWrapper = evt.m_rttWrapperPtr.lock())
				{
					pSelf->AddAllRenderLayerNodesToRTTO(rttWrapper->m_pRTTO.get(), 8);
				}
			}
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler5__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_UnregisterRuntimeVolume::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_UnregisterRuntimeVolume";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIEntityService*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvt_UnregisterRuntimeVolume*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual void UnregisterFromExternalSystems() override;
	virtual void Done() override;

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIEntityService");
		return s_profileMarker;
	}

	virtual void PostInitialize() override;
	virtual void RegisterWithExternalSystems() override;

	virtual IEntityPtr GetHost() const override;
	virtual IUIEntityServiceWrapper* RequestWrapper(const CryStringT<char>& rCacheKey, IBuildingBlocksPreviewScene& rPreviewScene, const IUIEntityServiceSpawner* pSpawner) override;
	virtual void ReleaseWrapper(IUIEntityServiceWrapper*& pWrapper, const CryStringT<char>& rCacheKey) override;
	virtual void DoTransformRefresh() override;
	virtual void AddListener(IUIEntityServiceEventListener* pListener) override;
	virtual void RemoveListener(IUIEntityServiceEventListener* pListener) override;
	virtual void SetAsHolographicObject(bool isHolographic) override;
	virtual bool GetIsHolographic() const override;
	virtual std::weak_ptr<SRenderToTextureObjectWrapper> GetImageSource(RuntimeImageSource::Enum imageSource) const override;
	virtual void AddRenderLayerNodeToRuntimeImages(IRenderNode* pRenderNode, uint8 renderLayer) override;
	virtual void RemoveRenderLayerNodeFromRuntimeImages(IRenderNode* pRenderNode, uint8 renderLayer) override;
	virtual CBindingsURL GetActiveImageSourceURL(RuntimeImageSource::Enum imageSource) const override;
	virtual void FetchInfo(SEntityServiceInfo& rOUT_Info) const override;
	virtual void ForEachActiveEntry(const CigFunction<void(int, const IUIEntityServiceWrapper&)>& cb) const override;
	virtual void DebugGUI_ClearPool() override;
	virtual void DebugGUI_ForEachPoolEntry(const CigFunction<void(const IUIEntityServiceWrapper&)>& cb) const override;

private:
	void Clear();
	void AddAllRenderLayerNodesToRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer);
	void RemoveAllRenderLayerNodesFromRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer);
	void ForEachRuntimeRTTO(const CigFunction<void(IRenderToTextureObject*)>& cb);

	void HandleComponentEvent(const SCEvtNotify_EntitySpawnNotification& evt);
	void HandleComponentEvent(const SCEvt_RegisterRuntimeImageSource& evt);
	void HandleComponentEvent(const SCEvt_UnregisterRuntimeImageSource& evt);
	void HandleComponentEvent(const SCEvt_UnregisterRuntimeVolume& evt);

	CIGRWLock m_lock;
	std::unordered_set<IUIEntityServiceEventListener*> m_eventListeners;
	std::array<std::weak_ptr<SRenderToTextureObjectWrapper>, 15> m_runtimeImageSources;
	VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>, std::less<int>, std::allocator<std::pair<int, std::weak_ptr<SRenderToTextureObjectWrapper>>>> m_runtimeVolumes;
	CBindingsArray<SBindingsImageSources> m_bvImageSources;
	CBindingsMap<int, SBindingsWrapperStatus, SStandardBindingsMapKeyAnnotator> m_bvWrappers;
	std::list<std::shared_ptr<IUIEntityServiceWrapper>> m_releasedWrapperPool;
	std::unique_ptr<ILocalEntitySpawnBatch> m_openBatchPtr;
	unsigned int m_activeBatchId;
	int m_idCount;
	ESingleUpdateRequest m_requestSingleUpdate;
	bool m_isHolographic;
	bool m_bAggregateCompleteBoundsInRange;
};
