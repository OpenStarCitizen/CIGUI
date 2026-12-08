#pragma once

#include <Bindings/BindingsURL.h>
#include <Bindings/BindingsVariables.h>
#include <Bindings/IBindingsRegistry.h>
#include <CryCore/Containers/CigHash.h>
#include <CryCore/Containers/PhmapAdapter.h>
#include <CryCore/Events/UI/BindingsEvents.h>
#include <CryCore/Multithreading/CigRWLock.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryString/CryString.h>
#include <CrySystem/TimeValue.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <eastl/allocator.h>
#include <memory>
#include <utility>
#include <vector>

struct IBindingsAddressedObject;
struct IBindingsTrigger;
struct IBindingsVariable;
struct SEntityEvent;
struct SEntityLink;
struct SEntityUpdateContext;
struct json_t;

struct SBindingsSpoofedVariable : public SBindingsVariantVariable
{
	virtual CTimeValue GetServerTimeChanged() const override;
	virtual bool Update(const IBindingsVariable& value) override;
	virtual void VisitAddresses(const CigFunction<void(const CBindingsURL&)>& rVisitorCb) const override;
	virtual void VisitMembers(const CBindingsURL& rParentURL, const CigFunction<void(const IBindingsVariable&, const CBindingsURL&, const char*)>& rVisitorCb) const override;

	virtual EMemberIndexMethod GetMemberIndexMethod() const override
	{
		return (m_arrayMembers.begin() != m_arrayMembers.end()) ? EMemberIndexMethod::eMIM_Index : EMemberIndexMethod::eMIM_None;
	}

	virtual size_t GetNumberOfMembers() const override
	{
		return m_arrayMembers.size();
	}

	CTimeValue m_serverTimeChanged;
	float m_trackViewTimestamp = 0.0f;
	std::vector<CBindingsURL> m_arrayMembers;
	TComponentPtr<const IEntityComponentUIBindingsVendor> m_vendorPtr;
};

class CEntityComponentUIBindingsVendor : public IEntityComponentUIBindingsVendor
{
public:
	template <typename TComponent>
	struct SComponentThunk__RegisterUpdate0__
	{
		static void Invoke(IComponent* pThis, const SEntityUpdateContext& rContext)
		{
			static_cast<TComponent*>(pThis)->PreRenderUpdate(rContext);
		}
	};

	CEntityComponentUIBindingsVendor();
	virtual ~CEntityComponentUIBindingsVendor() override = default;

	static EComponentTypeIndex GetUniqueComponentId()
	{
		static EComponentTypeIndex s_componentTypeIndex = EComponentTypeIndex::INVALID;
		if (s_componentTypeIndex == EComponentTypeIndex::INVALID)
		{
			s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsVendor").m_value;
		}
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId.m_value == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId.m_value == IEntityComponentUIBindingsVendor::GetUniqueComponentId())
		{
			return true;
		}
		return IComponent::IsCompatible(componentId);
	}

	virtual EProfiledSubsystem GetSubSystem() const override
	{
		return EProfiledSubsystem::PROFILE_UI;
	}

	virtual SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = EComponentUpdateActivatePolicy::ALWAYS;
		updateFunction.pThunk = &SComponentThunk__RegisterUpdate0__<CEntityComponentUIBindingsVendor>::Invoke;
		updateFunction.eAuthority = 0;
		updateFunction.nEnvironment = EEntitySystemEnvironment::ALL;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.nPass = EComponentUpdate::EComponentUpdate_PreRenderUpdate;
		updateFunction.Apply(SComponentRunAfterPass("SCItemTargetSelectorComponent"));
		updateFunction.Apply(SComponentRunAfterPass("SCItemWeaponComponent"));
		updateFunction.Apply(SComponentRunAfterPass("SCLocalPlayerMarkerTrackerComponent"));
		updateFunction.Apply(SComponentRunAfterPass("EntityComponentARMarkerTracking"));
		updateFunction.Apply(SComponentRunAfterPass("EntityComponentUIMap"));
		updateFunction.Apply(SComponentRunAfterPass("Actor"));
		return updateFunction;
	}

	virtual ILegacyEventSystem* GetLegacyEventSystem() const override
	{
		return &m_legacyEventSystem;
	}

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIBindingsVendor");
		}
		return s_profileMarker;
	}

	virtual void Initialize() override;
	virtual void PostInitialize() override;
	virtual void Done() override;
	virtual uint64 GetEventSubscriptions() const override;
	virtual void ProcessEvent(SEntityEvent& entEvent) override;
	virtual void RegisterWithExternalSystems() override;
	virtual void UnregisterFromExternalSystems() override;

	virtual const CBindingsURL& GetNamespace() const override;
	virtual const IBindingsVariable* Find(const CBindingsURL& rVariableURL) const override;
	virtual const IBindingsVariable* Find(unsigned int variableID) const override;
	virtual void RegisterObject(IBindingsAddressedObject& rBindingsObject, const char* pVariableName, const TComponentPtr<const IComponent>& targetPtr, unsigned short index) override;
	virtual void RegisterObjectRelative(IBindingsAddressedObject& rBindingsObject, const CBindingsURL& rVariableURL, const TComponentPtr<const IComponent>& targetPtr, unsigned short index) override;
	virtual void UnregisterObject(IBindingsAddressedObject& rBindingsObject) override;
	virtual void SetModifierTarget(IBindingsVariable& rBindingsVariable, const TComponentPtr<const IComponent>& targetPtr) override;
	virtual void UnregisterTrigger(IBindingsTrigger& rBindingsTrigger) override;
	virtual bool RequestTrigger(const CBindingsURL& rTriggerURL, IEntityPtr userPtr, const char* pParam) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CLocString& newVariable) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CLocIdentifierHash& newVariable) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CryStringT<char>& newVariable) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, bool newVariable) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, int64 newVariable, bool isAbsolute) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, float newVariable) const override;
	virtual void ForEachRegisteredVariable(const CigFunction<void(const IBindingsVariable*)>& cb) const override;
	virtual void RetainSpoofVariable(const CBindingsURL& rVariableURL) override;
	virtual bool ChangeSpoofVariable(const CBindingsURL& rVariableURL, const CLocString& newValue, float trackViewTimestamp) override;
	virtual bool ChangeSpoofVariable(const CBindingsURL& rVariableURL, const CryStringT<char>& newValue, float trackViewTimestamp) override;
	virtual bool ChangeSpoofVariable(const CBindingsURL& rVariableURL, bool newValue, float trackViewTimestamp) override;
	virtual bool ChangeSpoofVariable(const CBindingsURL& rVariableURL, int64 newValue, float trackViewTimestamp) override;
	virtual bool ChangeSpoofVariable(const CBindingsURL& rVariableURL, float newValue, float trackViewTimestamp) override;
	virtual void ReleaseSpoofVariable(const CBindingsURL& rVariableURL) override;
	virtual std::shared_ptr<IBindingsRegistry> GetRegistryPtr() override;
	virtual IEntityComponentUIBindingsVendor::SDebugGUI_Stats DebugGUI_GetStats() const override;
	virtual void DebugGUI_ForEachRegisteredTrigger(const CigFunction<void(const IBindingsTrigger*)>& cb) const override;
	virtual void DebugGUI_ForEachSpoofedVariable(const CigFunction<void(const IBindingsVariable*, int)>& cb) const override;
	virtual void DebugGUI_SaveContents(const char* pFilename) const override;
	virtual void DebugGUI_LoadContents(const char* pFilename) override;
	virtual void DebugGUI_ReleaseContents() override;

private:
	class CRegistry : public IBindingsRegistry
	{
	public:
		explicit CRegistry(CEntityComponentUIBindingsVendor& rVendor);
		virtual ~CRegistry() override = default;

		virtual void RegisterObjectRelative(IBindingsAddressedObject& rBindingsObject, const CBindingsURL& rVariableURL, const TComponentPtr<const IComponent>& targetPtr, unsigned short index) override;
		virtual void UnregisterObject(IBindingsAddressedObject& rBindingsObject) override;
		virtual void SetDirty(unsigned int variableID) override;
		virtual void CheckAccess(const CBindingsURL& rURL) const override;
		virtual bool InsertVariable(IBindingsVariable& rBindingsVariable, const CBindingsURL& rVariableURL) override;
		virtual void RemoveVariable(IBindingsVariable& rBindingsVariable) override;
		virtual bool InsertTrigger(IBindingsTrigger& rBindingsTrigger, const CBindingsURL& rVariableURL) override;
		virtual void RemoveTrigger(IBindingsTrigger& rBindingsTrigger) override;

		cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_variables;
		cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsTrigger*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_triggers;
		unsigned int m_accessThreadId;
		CEntityComponentUIBindingsVendor* m_rVendor;
		CIGRWLock m_lock;
	};

	void PreRenderUpdate(const SEntityUpdateContext& ctx);
	IBindingsVariable* InternalFind(unsigned int variableID);
	TComponentPtr<const IComponent> GetVariableTarget(unsigned int variableID) const;
	void RequestUpdate();
	void SetDirty(unsigned int variableID);
	void VariableRegister(const IBindingsVariable& rBindingsVariable, const CBindingsURL& rVariableURL);
	void VariableUnregister(const IBindingsVariable& rBindingsVariable);
	void OnEntityLink(const SEntityLink* pLink);
	void OnEntityDelink(const SEntityLink* pLink);
	bool ChangeSpoofValue(const CBindingsURL& rVariableURL, const IBindingsVariable& newVal, float trackViewTimestamp);
	void DebugGUI_ReadJson(json_t* pRoot, const CBindingsURL& rNamespace);

	template <typename TModifyEvent>
	bool RequestModifyVariableInternal(const CBindingsURL& rVariableURL, TModifyEvent& rEvent) const;

	std::shared_ptr<CRegistry> m_registryPtr;
	CBindingsURL m_namespaceURL;
	cig::phmap_adapter::flat_hash_set<unsigned int, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_dirtyVariables;
	cig::phmap_adapter::flat_hash_set<unsigned int, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_zeroVariables;
	cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_spoofVariables;
	SCEvtNotify_BindingsUpdateVariables m_evtUpdatedVars;
	SCEvtNotify_BindingsZeroVariables m_evtUnregisteredVars;
	mutable CIGRWLock m_lock;

	struct
	{
		std::vector<CBindingsURL> m_spoofedContent;
		uint64 m_updateTicks = 0;
		unsigned int m_lastUpdateID = 0;
	} m_debugGUI;
};
