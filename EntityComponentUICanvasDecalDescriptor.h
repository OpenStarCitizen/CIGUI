#pragma once

#include <CryCore/Containers/CigEventSystem.h>
#include <CryCore/Events/UI/BindingsEvents.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <ICIGUI/IEntityComponentUICanvasDecal.h>

struct IEntityComponentUIBindingsConsumer;
struct SBuildingBlocks_CanvasDef;
struct SEntityEvent;

class CEntityComponentUICanvasDecalDescriptor : public IEntityComponentUICanvasDecal
{
public:
	template <typename TComponent>
	struct CreateEventHandlerThunkSCEvtNotify_BindingsVendorLinked
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			static_cast<CEntityComponentUICanvasDecalDescriptor*>(pComponent)->RefreshVendorUID();
		}
	};

	template <typename TComponent>
	struct CreateEventHandlerThunkSCEvtNotify_BindingsVendorUnlinked
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			static_cast<CEntityComponentUICanvasDecalDescriptor*>(pComponent)->RefreshVendorUID();
		}
	};

	CEntityComponentUICanvasDecalDescriptor() = default;
	virtual ~CEntityComponentUICanvasDecalDescriptor() override = default;

	static EComponentTypeIndex GetUniqueComponentId()
	{
		static EComponentTypeIndex s_componentTypeIndex = EComponentTypeIndex::INVALID;
		if (s_componentTypeIndex == EComponentTypeIndex::INVALID)
		{
			s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUICanvasDecalDescriptor").m_value;
		}
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId.m_value == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId.m_value == IEntityComponentUICanvasDecal::GetUniqueComponentId())
		{
			return true;
		}
		return IComponent::IsCompatible(componentId);
	}

	virtual EProfiledSubsystem GetSubSystem() const override
	{
		return EProfiledSubsystem::PROFILE_UI;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction result;
		result.eViewRatio = ECUS::ECUS;
		result.nEventId = SCEvtNotify_BindingsVendorLinked::GetEventUniqueID();
		result.sEventType = "SCEvtNotify_BindingsVendorLinked";
		result.eAuthority = 0;
		result.pThunk = &CreateEventHandlerThunkSCEvtNotify_BindingsVendorLinked<const CEntityComponentUICanvasDecalDescriptor&>::Invoke;
		result.nEnvironment = EEntitySystemEnvironment::ALL;
		result.nPass = EComponentUpdate::EComponentUpdate_Update;
		result.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return result;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler1__() const override
	{
		SComponentEventHandlerFunction result;
		result.eViewRatio = ECUS::ECUS;
		result.nEventId = SCEvtNotify_BindingsVendorUnlinked::GetEventUniqueID();
		result.sEventType = "SCEvtNotify_BindingsVendorUnlinked";
		result.eAuthority = 0;
		result.pThunk = &CreateEventHandlerThunkSCEvtNotify_BindingsVendorUnlinked<const CEntityComponentUICanvasDecalDescriptor&>::Invoke;
		result.nEnvironment = EEntitySystemEnvironment::ALL;
		result.nPass = EComponentUpdate::EComponentUpdate_Update;
		result.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return result;
	}

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUICanvasDecalDescriptor");
		}
		return s_profileMarker;
	}

	virtual void ProcessEvent(SEntityEvent& entEvent) override;

	virtual uint64 GetEventSubscriptions() const override
	{
		return BIT64(ENTITY_EVENT_LINK) | BIT64(ENTITY_EVENT_DELINK);
	}

	virtual TDecalCanvasDescID GetUID() const override;
	virtual const SBuildingBlocks_CanvasDef& GetCanvas() const override;
	virtual IEntityComponentUIBindingsConsumer* GetBindingsConsumer() const override;
	virtual const char* GetDevelopmentName() const override;
	virtual bool IsValid() const override;

protected:
	virtual void RegisterWithExternalSystems() override;
	virtual void UnregisterFromExternalSystems() override;

private:
	void RefreshVendorUID();

	TDecalCanvasDescID m_UID;
};