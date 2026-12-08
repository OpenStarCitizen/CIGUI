#pragma once

#include <Bindings/BindingsURL.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Events/ECUS/Events.h>
#include <CryCore/Events/UI/BindingsEvents.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CrySystem/ISystem.h>
#include <CryThreading/CigConcurrentAccessCheck.h>
#include <CryThreading/CigRWLock.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <array>
#include <list>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <utility>

class CBindingsDynamicNode;
class CBindingsDynamicURL;
struct IBindingsListener;
struct IBindingsNode;
struct IBindingsVariable;
struct IItemPort;
struct SBindingsVariantVariable;
struct SEntityEvent;
struct SEntityLink;
struct SEntityUpdateContext;

namespace EBuiltInVariables
{
	enum Enum : uint8
	{
		TimerSeconds = 0,
		ServerTime = 1,
		CameraDistance = 2,
		MouseValid = 3,
		MouseX = 4,
		MouseY = 5,
		AspectRatio = 6,
		Count = 7
	};
}

class CEntityComponentUIBindingsConsumer
	: public IEntityComponentUIBindingsConsumer
	, public IAttachableListener
{
	friend class CBindingsDynamicNode;

public:
	struct SComponentPtrComparePredicate
	{
		explicit SComponentPtrComparePredicate(EntityId id)
			: m_id(id)
		{
		}

		bool operator()(const std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>& entry) const
		{
			return entry.first == m_id;
		}

		const EntityId m_id;
	};

	struct SLinkedConsumerPair
	{
		TComponentPtr<IEntityComponentUIBindingsConsumer> m_componentPtr;
		CBindingsURL m_originURL;
	};

	struct SObserver
	{
		IBindingsNode* m_pVariableNode;
		IBindingsNode* m_pTimestampNode;
	};

	struct SURLResolver
	{
		int m_count;
		CBindingsURL m_resolvedURL;
	};

	struct SVisualizedIndex
	{
		uint64 m_count;
		uint16 m_index;
	};

	struct TPulledVariable
	{
		CBindingsURL m_url;
		uint32 m_count;
		TComponentPtr<IEntityComponentUIBindingsVendor> m_vendorPtr;
	};

	CEntityComponentUIBindingsConsumer();
	~CEntityComponentUIBindingsConsumer() override;

	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static int16 s_componentTypeIndex = -1;
		if (s_componentTypeIndex == -1)
		{
			s_componentTypeIndex = static_cast<int16>(gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsConsumer").m_value);
		}
		CIGInplaceTrie<EComponentTypeIndex>::SEntry entry;
		entry.m_value = static_cast<EComponentTypeIndex>(s_componentTypeIndex);
		return entry;
	}

	bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == IEntityComponentUIBindingsConsumer::GetUniqueComponentId())
		{
			return true;
		}
		return IEntityComponentUIBindingsConsumer::IsCompatible(componentId);
	}

	EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIBindingsConsumer");
		}
		return s_profileMarker;
	}

	SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = EComponentUpdateActivatePolicy::ManuallyActivated;
		updateFunction.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		updateFunction.nPass = EComponentUpdate_PreUpdate;
		updateFunction.eAuthority = 0;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.pThunk = [](IComponent* pComponent, const SEntityUpdateContext& rContext)
		{
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->PreUpdate(rContext);
		};
		return updateFunction;
	}

	SComponentUpdateFunction __RegisterUpdate1__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = EComponentUpdateActivatePolicy::ManuallyActivated;
		updateFunction.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		updateFunction.nPass = EComponentUpdate_PreRenderUpdate;
		updateFunction.eAuthority = 0;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.pThunk = [](IComponent* pComponent, const SEntityUpdateContext& rContext)
		{
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->PreRenderUpdate(rContext);
		};
		const SComponentRunAfterPass runAfter("EntityComponentUIBindingsVendor");
		updateFunction.Apply(runAfter);
		return updateFunction;
	}

	SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction handler;
		handler.eViewRatio = ECUS;
		handler.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		handler.nPass = EComponentUpdate_PreRenderUpdate;
		handler.nPolicy = ALWAYS;
		handler.eAuthority = 0;
		handler.nEventId = SCEvtControl_BindingsLinkVendor::GetEventUniqueID();
		handler.sEventType = "SCEvtControl_BindingsLinkVendor";
		handler.pThunk = [](IComponent* pComponent, const void* pEvent)
		{
			const SCEvtControl_BindingsLinkVendor* pTypedEvent = static_cast<const SCEvtControl_BindingsLinkVendor*>(pEvent);
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->LinkVendor(pTypedEvent->m_vendorEntityPtr->GetComponent<IEntityComponentUIBindingsVendor>());
		};
		return handler;
	}

	SComponentEventHandlerFunction __RegisterEventHandler1__() const override
	{
		SComponentEventHandlerFunction handler;
		handler.eViewRatio = ECUS;
		handler.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		handler.nPass = EComponentUpdate_PreRenderUpdate;
		handler.nPolicy = ALWAYS;
		handler.eAuthority = 0;
		handler.nEventId = SCEvtControl_BindingsUnlinkVendor::GetEventUniqueID();
		handler.sEventType = "SCEvtControl_BindingsUnlinkVendor";
		handler.pThunk = [](IComponent* pComponent, const void* pEvent)
		{
			const SCEvtControl_BindingsUnlinkVendor* pTypedEvent = static_cast<const SCEvtControl_BindingsUnlinkVendor*>(pEvent);
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->UnlinkVendor(pTypedEvent->m_vendorId);
		};
		return handler;
	}

	SComponentEventHandlerFunction __RegisterEventHandler2__() const override
	{
		SComponentEventHandlerFunction handler;
		handler.eViewRatio = ECUS;
		handler.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		handler.nPass = EComponentUpdate_PreRenderUpdate;
		handler.nPolicy = ALWAYS;
		handler.eAuthority = 0;
		handler.nEventId = SCEvtControl_BindingsLinkConsumer::GetEventUniqueID();
		handler.sEventType = "SCEvtControl_BindingsLinkConsumer";
		handler.pThunk = [](IComponent* pComponent, const void* pEvent)
		{
			const SCEvtControl_BindingsLinkConsumer* pTypedEvent = static_cast<const SCEvtControl_BindingsLinkConsumer*>(pEvent);
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->LinkConsumer(
				pTypedEvent->m_consumerEntityPtr->GetComponent<IEntityComponentUIBindingsConsumer>(),
				pTypedEvent->m_originURL);
		};
		return handler;
	}

	SComponentEventHandlerFunction __RegisterEventHandler3__() const override
	{
		SComponentEventHandlerFunction handler;
		handler.eViewRatio = ECUS;
		handler.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		handler.nPass = EComponentUpdate_PreRenderUpdate;
		handler.nPolicy = ALWAYS;
		handler.eAuthority = 0;
		handler.nEventId = SCEvtControl_BindingsUnlinkConsumer::GetEventUniqueID();
		handler.sEventType = "SCEvtControl_BindingsUnlinkConsumer";
		handler.pThunk = [](IComponent* pComponent, const void* pEvent)
		{
			const SCEvtControl_BindingsUnlinkConsumer* pTypedEvent = static_cast<const SCEvtControl_BindingsUnlinkConsumer*>(pEvent);
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->UnlinkConsumer(
				pTypedEvent->m_consumerEntityPtr->GetComponent<IEntityComponentUIBindingsConsumer>());
		};
		return handler;
	}

	SComponentEventHandlerFunction __RegisterEventHandler4__() const override
	{
		SComponentEventHandlerFunction handler;
		handler.eViewRatio = ECUS;
		handler.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		handler.nPass = EComponentUpdate_PreRenderUpdate;
		handler.nPolicy = ALWAYS;
		handler.eAuthority = 0;
		handler.nEventId = SCEvtControl_BindingsSetExclusiveUser::GetEventUniqueID();
		handler.sEventType = "SCEvtControl_BindingsSetExclusiveUser";
		handler.pThunk = [](IComponent* pComponent, const void* pEvent)
		{
			const SCEvtControl_BindingsSetExclusiveUser* pTypedEvent = static_cast<const SCEvtControl_BindingsSetExclusiveUser*>(pEvent);
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->m_exclusiveUserId = pTypedEvent->m_userId;
		};
		return handler;
	}

	SComponentEventHandlerFunction __RegisterEventHandler5__() const override
	{
		SComponentEventHandlerFunction handler;
		handler.eViewRatio = ECUS;
		handler.nEnvironment = HeadlessClient | Dedicated | Multiplayer | Editing | EditorWithAIOrPhysics | EditorGameMode | Service | 0x29;
		handler.nPass = EComponentUpdate_PreRenderUpdate;
		handler.nPolicy = ALWAYS;
		handler.eAuthority = 0;
		handler.nEventId = SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio::GetEventUniqueID();
		handler.sEventType = "SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio";
		handler.pThunk = [](IComponent* pComponent, const void* pEvent)
		{
			const SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio* pTypedEvent = static_cast<const SCEvtECUS_InRangeChanged_For_Aggregate_CompleteBounds_ECUSViewRatio*>(pEvent);
			static_cast<CEntityComponentUIBindingsConsumer*>(pComponent)->m_bAggregateCompleteBoundsInRange = pTypedEvent->m_bInRange;
		};
		return handler;
	}

	void ProcessEvent(SEntityEvent& entEvent) override;
	uint64 GetEventSubscriptions() const override;
	void UnregisterFromExternalSystems() override;
	void Done() override;
	void PostInitialize() override;
	void RegisterWithExternalSystems() override;

	TComponentPtr<IEntityComponentUIBindingsVendor> FindVariableVendor(uint32 variableID) const override;
	void AddVisualizedVariable(const CBindingsURL& rVariableURL) override;
	void RemoveVisualizedVariable(const CBindingsURL& rVariableURL) override;
	void AddVisualizedIndex(const CBindingsURL& rVariableURL, uint16 index) override;
	void RemoveVisualizedIndex(const CBindingsURL& rVariableURL, uint16 index) override;
	bool GetIsVariableVisible(const CBindingsURL& rVariableURL) const override;
	bool GetContainerIsIndexVisible(const CBindingsURL& rContainerURL, uint16 index) const override;
	bool GetContainerVisibleRange(const CBindingsURL& rContainerURL, uint16& rOUT_startIndex, uint16& rOUT_endIndex) const override;
	uint64 CreateVendorUID() const override;
	void SetPrimaryLinkage(bool setPrimary) override;
	bool HasPrimaryLinkage() const override;
	bool IsUserAllowedInteractions(IEntityPtr userPtr) const override;
	TComponentPtr<IEntityComponentUIBindingsConsumer> GetLinkedConsumer(const CBindingsURL& rOriginURL) const override;
	bool IsConsumerLinked(TComponentPtr<IEntityComponentUIBindingsConsumer> pSourceConsumer) const override;
	void UpdateCursorVariables(bool isValid, float cursorX, float cursorY) const override;
	IEntityComponentUIBindingsConsumer::SDebugGUI_Stats DebugGUI_GetStats() const override;
	void DebugGUI_ForEachLinkedConsumer(const CigFunction<void(const TComponentPtr<const IEntityComponentUIBindingsConsumer>&, const CBindingsURL&)>& cb) const override;
	void DebugGUI_ForEachLinkedVendor(const CigFunction<void(const TComponentPtr<const IEntityComponentUIBindingsVendor>&)>& cb) const override;
	void DebugGUI_ForEachObservedVariable(const CigFunction<void(const CBindingsURL&, uint64, bool)>& cb) const override;
	void DebugGUI_ForEachPulledVariable(const CigFunction<void(const CBindingsURL&, uint64, bool)>& cb) const override;

	IBindingsNode* FindListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) const override;
	IBindingsNode* GetOrCreateListenerNode(const CBindingsDynamicURL& rDynamicURL, bool isTimestamp) override;
	IBindingsNode* GetOrCreateListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) override;
	void AddVariableListener(const CBindingsDynamicURL& dynamicURL, IBindingsListener* pListener) override;
	void AddVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener) override;
	void RemoveVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener, bool shouldClear) override;
	void RegisterVariableListener(IBindingsNode& rVariableNode, const CBindingsURL& rVariableURL, IBindingsListener* pListener) override;
	void PublishVariable(const CBindingsURL& rVariableURL) override;
	void AddPulledVariable(const CBindingsURL& rVariableURL) override;
	void RemovePulledVariable(const CBindingsURL& rVariableURL) override;
	const IBindingsVariable* FindVariable(const CBindingsURL& rVariableURL) const override;
	const IBindingsVariable* FindVariable(uint32 variableID) const override;
	const IBindingsVariable* FindServiceVariable(const CBindingsURL&) const override { return nullptr; }
	const IBindingsVariable* FindServiceVariable(uint32) const override { return nullptr; }
	bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CryStringT<char>& newVariable) const override;
	bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, float newVariable) const override;
	bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, int64 newVariable, bool isAbsolute) const override;
	bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, bool newVariable) const override;
	const CBindingsURL& Resolve(const CBindingsURL& rDynamicURL) const override;
	bool CallTrigger(const CBindingsURL& rTriggerURL, IEntityPtr userPtr, const char* pParam, int level) const override;
	void DebugGUI_ForEachServiceVariable(const CigFunction<void(const IBindingsVariable&)>&) const override {}

	void OnSetItemPort(IItemPort* pPort) override;
	void OnClearItemPort(IItemPort* pPort, EItemPortModificationType eItemPortModificationType) override;

private:
	void PreUpdate(const SEntityUpdateContext& ctx);
	void PreRenderUpdate(const SEntityUpdateContext& ctx);
	void OnEntityLink(SEntityLink* rLink);
	void OnBindingsConsumerLinked(const SCEvtNotify_BindingsContentLinked& evt);
	void OnBindingsConsumerUnlinked(const SCEvtNotify_BindingsContentUnlinked& evt);
	void OnBindingsUpdateVariables(const SCEvtNotify_BindingsUpdateVariables& evt);
	void OnBindingsZeroVariables(const SCEvtNotify_BindingsZeroVariables& evt);
	bool RemoveVisualizedVariableImpl(const CBindingsURL& rVariableURL);
	bool AddVisualizedIndexImpl(const CBindingsURL& rVariableURL, uint16 index);
	bool RemoveVisualizedIndexImpl(const CBindingsURL& rVariableURL, uint16 index);
	void RemoveDynamicToResolved(const CBindingsURL& rDynamicURL);
	void LinkVendor(TComponentPtr<IEntityComponentUIBindingsVendor> pVendor);
	void UnlinkVendor(EntityId vendorId);
	void LinkConsumer(TComponentPtr<IEntityComponentUIBindingsConsumer> consumerPtr, const CBindingsURL& originURL);
	void UnlinkConsumer(TComponentPtr<IEntityComponentUIBindingsConsumer> consumerPtr);

	CIGExclusiveAccessCheck m_stateAccess;
	mutable CIGRWLock m_lock;
	std::list<TPulledVariable> m_pulledVariables;
	std::unordered_map<CBindingsURL, uint64> m_visualizedVariables;
	std::unordered_set<CBindingsURL> m_changedVisualizedVariables;
	std::unordered_map<CBindingsURL, std::list<SVisualizedIndex>> m_visualizedIndices;
	std::unordered_set<CBindingsURL> m_changedVisualizedIndices;
	std::unordered_map<CBindingsURL, SURLResolver> m_dynamicToResolved;
	std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>> m_linkedVendors;
	std::list<SLinkedConsumerPair> m_linkedConsumers;
	std::unordered_map<CBindingsURL, SObserver> m_variableObservers;
	std::unordered_map<EBuiltInVariables::Enum, IBindingsNode*> m_builtInNodes;
	std::array<std::unique_ptr<SBindingsVariantVariable>, 7> m_builtInVariables;
	EntityId m_exclusiveUserId;
	uint64 m_perfTimePull;
	uint64 m_perfTimePush;
	uint32 m_perfUpdateStampPull;
	uint32 m_perfUpdateStampPush;
	bool m_contentWasLinked;
	bool m_contentWasUnlinked;
	bool m_updateEnabled;
	bool m_bAggregateCompleteBoundsInRange;
	int m_primaryLinkageCounter;
};
