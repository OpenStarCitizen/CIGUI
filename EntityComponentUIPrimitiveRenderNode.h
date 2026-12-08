#pragma once

#include <CryCore/CStringHash.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/VectorMap.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/SmartPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryThreading/CigCriticalSection.h>
#include <CryThreading/CigRWLock.h>
#include <ICIGUI/IAssetManager.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>
#include <array>
#include <memory>
#include <unordered_map>

class CPrimitiveRenderNode;
struct IBuildingBlocksPreviewScene;
struct IBuildingBlocksRenderToTextureOwner;
struct IMaterial;
struct IPickableObject;
struct IPrimitiveRenderNode;
struct IRenderPrimitive;
struct IRenderToTextureObject;
struct IZone;
struct SRenderToTextureObjectWrapper;
struct STreeNodeDataUpdateEvent;

struct SUIPrimitiveRenderNodeEntityComponentParams : public SDataCoreComponentParams
{
	virtual ~SUIPrimitiveRenderNodeEntityComponentParams() override = default;
	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override;
	virtual void PostLoad() override {}
	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override;
	virtual bool CanFreeOnReload() const override { return false; }

	static const CStringHash TypeNameHash();
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	DCString m_defaultMaterialName;
	float m_minimumBounds = 0.0f;
	float m_sortDistance = 0.0f;
	float m_fixedScaleMin = 0.0f;
	float m_fixedScaleMax = 0.0f;
	float m_cardStageRadius = 0.0f;
	EBuildingBlocksFlattenBehavior::Enum m_flattenBehavior = static_cast<EBuildingBlocksFlattenBehavior::Enum>(0);
	float m_interference = 0.0f;
};

class CEntityComponentUIPrimitiveRenderNode : public IEntityComponentUIPrimitiveRenderNode
{
public:
	template <typename T>
	struct SComponentThunk__RegisterUpdate0__
	{
		static void Invoke(T* pThis, const SEntityUpdateContext& rContext)
		{
			pThis->Update(rContext);
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvt_RegisterRuntimeImageSource
	{
		static void Invoke(CEntityComponentUIPrimitiveRenderNode* pComponent, const SCEvt_RegisterRuntimeImageSource& rEvent)
		{
			pComponent->HandleComponentEvent(rEvent);
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvt_UnregisterRuntimeImageSource
	{
		static void Invoke(CEntityComponentUIPrimitiveRenderNode* pComponent, const SCEvt_UnregisterRuntimeImageSource& rEvent)
		{
			pComponent->HandleComponentEvent(rEvent);
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvtControl_SetBounds
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIPrimitiveRenderNode* pRenderNodeComp = static_cast<CEntityComponentUIPrimitiveRenderNode*>(pComponent);
			const SCEvtControl_SetBounds* pBoundsEvent = static_cast<const SCEvtControl_SetBounds*>(pEvent);
			pRenderNodeComp->m_minimumBounds = pBoundsEvent->m_bounds;
			pRenderNodeComp->m_updateBoundsRequest = true;
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvtControl_SetForwardProxy
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIPrimitiveRenderNode* pRenderNodeComp = static_cast<CEntityComponentUIPrimitiveRenderNode*>(pComponent);
			const SCEvtControl_SetForwardProxy* pProxyEvent = static_cast<const SCEvtControl_SetForwardProxy*>(pEvent);
			pRenderNodeComp->m_forwardProxyPtr = gEnv->pEntitySystem->GetEntityPtr(pProxyEvent->m_entityId);
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvtControl_SetInterference
	{
		static void Invoke(CEntityComponentUIPrimitiveRenderNode* pComponent, const void* pEvent)
		{
			const SCEvtControl_SetInterference* pInterferenceEvent = static_cast<const SCEvtControl_SetInterference*>(pEvent);
			pComponent->SetInterference(pInterferenceEvent->m_interference);
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvt_RegisterRuntimeVolume
	{
		static void Invoke(CEntityComponentUIPrimitiveRenderNode* pComponent, const SCEvt_RegisterRuntimeVolume& rEvent)
		{
			EntityId entityId;
			pComponent->m_pEntityPtr.GetId(entityId);
			if (rEvent.m_entityId == entityId)
			{
				pComponent->m_runtimeVolumes[rEvent.m_rttoId] = rEvent.m_rttWrapperPtr;
				if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = rEvent.m_rttWrapperPtr.lock())
				{
					pComponent->AddAllRenderLayerNodesToRTTO(pWrapper->m_pRTTO.get(), 8u);
				}
			}
		}
	};

	template <typename T>
	struct CreateEventHandlerThunkSCEvt_UnregisterRuntimeVolume
	{
		static void Invoke(CEntityComponentUIPrimitiveRenderNode* pComponent, const SCEvt_UnregisterRuntimeVolume& rEvent)
		{
			pComponent->HandleComponentEvent(rEvent);
		}
	};

	struct SSlot : public IMaterialCacheEntry
	{
		enum eMaterialUpdateStatus : uint8
		{
			Unloaded = 2,
			Loading = 3,
			Unloading = 4,
			Loaded = 5,
			Pooled = 6,
			NUM = 7
		};

		SSlot(
			const char* filename,
			IBuildingBlocksRenderToTextureOwner* pRTTOwner,
			uint8 layer,
			uint8 renderLayer,
			RuntimeImageSource::Enum imageSource,
			const std::weak_ptr<SRenderToTextureObjectWrapper>& sourceImagePtr,
			IPickableObject* pParentPickable,
			bool sortViaPivot,
			bool enablePrimitiveDepthSort,
			CEntityComponentUIPrimitiveRenderNode* pHostComponent);
		virtual ~SSlot() override = default;

		virtual void OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr) override;
		virtual void OnLoadedMaterialFail() override;

		void UpdateImageSourcePtr(const std::weak_ptr<SRenderToTextureObjectWrapper>& sourceImagePtr);
		void CreateNode(
			float minimumSize,
			float sortDistance,
			float fixedScaleMin,
			float fixedScaleMax,
			bool isHolographic,
			IZone* pZone,
			const Matrix34_tpl<double>& rMatrix,
			bool isHidden);
		void DeleteNode();
		void OnEventXForm(const IEntity* rHostEnt);
		void OnEventMoveToZone(const IEntity* rHostEnt);
		QuatTS_tpl<double> GetWorldTransform() const;
		void UpdateInterferenceAmount(float slotInterference, float entityInterference);

		_smart_ptr<IMaterial> m_material;
		CIGCriticalSection m_lock;
		std::weak_ptr<SRenderToTextureObjectWrapper> m_imageSourcePtr;
		IBuildingBlocksRenderToTextureOwner* const m_pRTTOwner;
		IPickableObject* m_pParentPickable;
		IPickableObject* m_pPickableObject;
		CPrimitiveRenderNode* m_pRenderNode;
		CEntityComponentUIPrimitiveRenderNode* m_pHostComponent;
		unsigned int m_refCount;
		const RuntimeImageSource::Enum m_imageSource;
		const uint8 m_renderLayer;
		const bool m_sortViaPivot;
		const bool m_enablePrimitiveDepthSort;
		const uint8 m_layer;
		CryStringT<char> m_materialName;
		eMaterialUpdateStatus m_materialUpdateStatus;
		float m_interference;
	};

	CEntityComponentUIPrimitiveRenderNode();
	virtual ~CEntityComponentUIPrimitiveRenderNode() override = default;

	static const CIGInplaceTrie<EComponentTypeIndex>::SEntry& GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex;
		if (!s_componentTypeIndex.IsValid())
		{
			s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUISimpleRenderNode");
		}
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == IEntityComponentUIPrimitiveRenderNode::GetUniqueComponentId())
		{
			return true;
		}
		return IEntityComponentUIPrimitiveRenderNode::IsCompatible(componentId);
	}

	virtual void ProcessEvent(SEntityEvent& entEvent) override;
	virtual uint64 GetEventSubscriptions() const override;
	virtual float GetStreamingAndUpdateRadius() const override;

	virtual SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = EComponentUpdateActivatePolicy::Manual;
		updateFunction.pThunk = reinterpret_cast<void (*)(IComponent*, const SEntityUpdateContext&)>(&SComponentThunk__RegisterUpdate0__<CEntityComponentUIPrimitiveRenderNode>::Invoke);
		updateFunction.eAuthority = EComponentAuthority::All;
		updateFunction.nEnvironment = EEntityComponentEnvironment::All;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.nPass = EComponentUpdate_Update;
		updateFunction.Apply(SComponentRunAfterPass("EntityComponentRenderToTextureView"));
		return updateFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = reinterpret_cast<void (*)(IComponent*, const void*)>(&CreateEventHandlerThunkSCEvt_RegisterRuntimeImageSource<const CEntityComponentUIPrimitiveRenderNode&>::Invoke);
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvt_RegisterRuntimeImageSource::GetEventUniqueID();
		eventHandler.sEventType = "SCEvt_RegisterRuntimeImageSource";
		return eventHandler;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler1__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = reinterpret_cast<void (*)(IComponent*, const void*)>(&CreateEventHandlerThunkSCEvt_UnregisterRuntimeImageSource<const CEntityComponentUIPrimitiveRenderNode&>::Invoke);
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvt_UnregisterRuntimeImageSource::GetEventUniqueID();
		eventHandler.sEventType = "SCEvt_UnregisterRuntimeImageSource";
		return eventHandler;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler2__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = &CreateEventHandlerThunkSCEvtControl_SetBounds<const CEntityComponentUIPrimitiveRenderNode&>::Invoke;
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvtControl_SetBounds::GetEventUniqueID();
		eventHandler.sEventType = "SCEvtControl_SetBounds";
		return eventHandler;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler3__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = &CreateEventHandlerThunkSCEvtControl_SetForwardProxy<const CEntityComponentUIPrimitiveRenderNode&>::Invoke;
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvtControl_SetForwardProxy::GetEventUniqueID();
		eventHandler.sEventType = "SCEvtControl_SetForwardProxy";
		return eventHandler;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler4__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = reinterpret_cast<void (*)(IComponent*, const void*)>(&CreateEventHandlerThunkSCEvtControl_SetInterference<const CEntityComponentUIPrimitiveRenderNode&>::Invoke);
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvtControl_SetInterference::GetEventUniqueID();
		eventHandler.sEventType = "SCEvtControl_SetInterference";
		return eventHandler;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler5__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = reinterpret_cast<void (*)(IComponent*, const void*)>(&CreateEventHandlerThunkSCEvt_RegisterRuntimeVolume<const CEntityComponentUIPrimitiveRenderNode&>::Invoke);
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvt_RegisterRuntimeVolume::GetEventUniqueID();
		eventHandler.sEventType = "SCEvt_RegisterRuntimeVolume";
		return eventHandler;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler6__() const override
	{
		SComponentEventHandlerFunction eventHandler;
		eventHandler.eViewRatio = ECUS;
		eventHandler.nEventId = UNINITIALIZED_EVENT_ID;
		eventHandler.sEventType = nullptr;
		eventHandler.eAuthority = EComponentAuthority::All;
		eventHandler.pThunk = reinterpret_cast<void (*)(IComponent*, const void*)>(&CreateEventHandlerThunkSCEvt_UnregisterRuntimeVolume<const CEntityComponentUIPrimitiveRenderNode&>::Invoke);
		eventHandler.nEnvironment = EEntityComponentEnvironment::All;
		eventHandler.nPass = EComponentUpdate_Update;
		eventHandler.nPolicy = ALWAYS;
		eventHandler.nEventId = SCEvt_UnregisterRuntimeVolume::GetEventUniqueID();
		eventHandler.sEventType = "SCEvt_UnregisterRuntimeVolume";
		return eventHandler;
	}

	virtual void UnregisterFromExternalSystems() override;
	virtual void SetOnPropertyChangedCallbacks(const CigFunction<void(const char*, CigFunction<void(const STreeNodeDataUpdateEvent&)>)>& fnSetOnPropertyChangedCallback) override;

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUISimpleRenderNode");
		}
		return s_profileMarker;
	}

	virtual void Initialize() override;
	virtual void RegisterWithExternalSystems() override;

	virtual const char* GetDefaultMaterialName() const override;
	virtual float GetCardStageRadius() const override;
	virtual EBuildingBlocksFlattenBehavior::Enum GetFlattenBehavior() const override;
	virtual size_t GetTotalPrimitiveCount() const override;
	virtual unsigned int AddSlot(const char* materialName, bool enablePrimitiveDepthSort) override;
	virtual unsigned int AddSlot(
		const char* materialName,
		uint8 layer,
		IBuildingBlocksPreviewScene& rPreviewScene,
		bool makeUnique,
		RuntimeImageSource::Enum imageSource,
		unsigned int groupId,
		bool sortViaPivot,
		bool enablePrimitiveDepthSort) override;
	virtual void RemoveSlot(unsigned int slotId) override;
	virtual void AddPrimitive(unsigned int slotId, const IRenderPrimitive& rPrim) override;
	virtual void RemovePrimitive(unsigned int slotId, const IRenderPrimitive& rPrim) override;
	virtual void AddPickable(unsigned int slotId, IPickableObject& rPickable) override;
	virtual void RemovePickable(unsigned int slotId, IPickableObject& rPickable) override;
	virtual IPrimitiveRenderNode* GetRenderNode(unsigned int slotId) const override;
	virtual IPickableObject* GetPickableObject(unsigned int slotId) override;
	virtual void SetAsHolographicObject(bool isHolographic) override;
	virtual void ForEachSlot(const CigFunction<void(unsigned int, uint8, const _smart_ptr<IMaterial>&, const CCamera&, const QuatTS_tpl<double>&, const char*, IPrimitiveRenderNode*, IBuildingBlocksRenderToTextureOwner*)>& cb) const override;
	virtual void SetSlotInterference(unsigned int slotId, float interference) override;
	virtual void SetInterference(float interference) override;

private:
	void HandleComponentEvent(const SCEvt_RegisterRuntimeImageSource& rEvent);
	void HandleComponentEvent(const SCEvt_UnregisterRuntimeImageSource& rEvent);
	void HandleComponentEvent(const SCEvt_UnregisterRuntimeVolume& rEvent);
	void Update(const SEntityUpdateContext& rContext);
	void OnPropertiesChanged(const STreeNodeDataUpdateEvent& rEvent);
	void AddRenderLayerNodeToRuntimeImages(IPrimitiveRenderNode* pRenderNode, uint8 renderLayer);
	void RemoveRenderLayerNodeFromRuntimeImages(IPrimitiveRenderNode* pRenderNode, uint8 renderLayer);
	void AddAllRenderLayerNodesToRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer);
	void RemoveAllRenderLayerNodesFromRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer);
	void ForEachRuntimeRTTO(const CigFunction<void(IRenderToTextureObject*)>& cb);

	IEntityPtr m_forwardProxyPtr;
	std::unordered_map<CStringHash, SSlot*> m_slots;
	std::array<std::weak_ptr<SRenderToTextureObjectWrapper>, 15> m_runtimeImageSources;
	VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>> m_runtimeVolumes;
	CIGRWLock m_lock;
	unsigned int m_idCount;
	AABB_tpl<float> m_minimumBounds;
	bool m_updateEnabled;
	bool m_updateBoundsRequest;
	bool m_isHolographic;
	float m_interference;
};
