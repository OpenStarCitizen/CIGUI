#pragma once

#include <CryCore/Containers/CigEventSystem.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryCore/Serialization/SerializedRemoteMethod.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryString/CryString.h>
#include <vector>

struct IBindingsTrigger;

struct SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent
{
	static EventID GetEventUniqueID()
	{
		static EventID s_idx = UNINITIALIZED_EVENT_ID;
		if (s_idx == UNINITIALIZED_EVENT_ID)
		{
			s_idx = InitializeUniqueEventID(&s_idx, "C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsSubsumption.h", 0x16u);
		}
		return s_idx;
	}

	static const char* GetPrefix();

	static inline EProfiledSubsystem s_eSubsystem = static_cast<EProfiledSubsystem>(255);

	SEventCallstack* m_pCallstack;
	CryStringT<char> eventName;
	float eventRange;
};

struct SCEvtControl_BuildingBlocksTriggerSubsumptionCallback
{
	static EventID GetEventUniqueID()
	{
		static EventID s_idx = UNINITIALIZED_EVENT_ID;
		if (s_idx == UNINITIALIZED_EVENT_ID)
		{
			s_idx = InitializeUniqueEventID(&s_idx, "C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsSubsumption.h", 0x22u);
		}
		return s_idx;
	}

	static const char* GetURLName();

	static inline EProfiledSubsystem s_eSubsystem = static_cast<EProfiledSubsystem>(255);

	SEventCallstack* m_pCallstack;
	const char* m_interactionName;
};

class CEntityComponentUIBindingsSubsumption : public IComponent
{
public:
	template <typename TComponent>
	struct CreateEventHandlerThunkSCEvtControl_BuildingBlocksTriggerSubsumptionCallback
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIBindingsSubsumption* pSelf = static_cast<CEntityComponentUIBindingsSubsumption*>(pComponent);
			const SCEvtControl_BuildingBlocksTriggerSubsumptionCallback* pCallbackEvent = static_cast<const SCEvtControl_BuildingBlocksTriggerSubsumptionCallback*>(pEvent);
			const CryStringT<char> interactionName(pCallbackEvent->m_interactionName);
			pSelf->m_rmAuthoritySubsumptionCallbackEvent(interactionName);
		}
	};

	CEntityComponentUIBindingsSubsumption();
	virtual ~CEntityComponentUIBindingsSubsumption() override = default;

	static EComponentTypeIndex GetUniqueComponentId()
	{
		static EComponentTypeIndex s_componentTypeIndex = EComponentTypeIndex::INVALID;
		if (s_componentTypeIndex == EComponentTypeIndex::INVALID)
		{
			s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsSubsumption").m_value;
		}
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId.m_value == GetUniqueComponentId())
		{
			return true;
		}
		return IComponent::IsCompatible(componentId);
	}

	virtual EProfiledSubsystem GetSubSystem() const override
	{
		return static_cast<EProfiledSubsystem>(115);
	}

	virtual ILegacyEventSystem* GetLegacyEventSystem() const override
	{
		return &m_legacyEventSystem;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction result;
		result.eViewRatio = ECUS::ECUS;
		result.nEventId = SCEvtControl_BuildingBlocksTriggerSubsumptionCallback::GetEventUniqueID();
		result.sEventType = "SCEvtControl_BuildingBlocksTriggerSubsumptionCallback";
		result.eAuthority = 0;
		result.pThunk = &CreateEventHandlerThunkSCEvtControl_BuildingBlocksTriggerSubsumptionCallback<const CEntityComponentUIBindingsSubsumption&>::Invoke;
		result.nEnvironment = EEntitySystemEnvironment::ALL;
		result.nPass = EComponentUpdate::EComponentUpdate_PreRenderUpdate;
		result.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return result;
	}

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIBindingsSubsumption");
		}
		return s_profileMarker;
	}

	virtual void PostInitialize() override;
	virtual void Done() override;

private:
	void TriggerSubsumptionBroadcastEvent(const SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent& params);
	void RmAuthoritySubsumptionBroadcastEvent(const CryStringT<char>& eventName, IEntityPtr pUserPtr, float eventRange);
	void RmAuthoritySubsumptionCallbackEvent(const CryStringT<char>& interactionName);

	CSerializedRemoteMethod<void(const CryStringT<char>&)> m_rmAuthoritySubsumptionCallbackEvent;
	CSerializedRemoteMethod<void(const CryStringT<char>&, IEntityPtr, float)> m_rmAuthoritySubsumptionBroadcastEvent;
	std::vector<IBindingsTrigger*> m_triggers;
	mutable ILegacyEventSystem m_legacyEventSystem;
};
