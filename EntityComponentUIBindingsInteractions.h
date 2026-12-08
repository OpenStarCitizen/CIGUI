#pragma once

#include <Bindings/BindingsTriggerBase.h>
#include <Bindings/BindingsVariables.h>
#include <CryCore/Containers/CigEventSystem.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryCore/Serialization/SerializedRemoteMethod.h>
#include <CryCore/StringHash.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryString/CryString.h>
#include <ICIGUI/IInteractionStateMachine.h>
#include <eastl/map.h>
#include <map>
#include <vector>

struct IBindingsTrigger;
struct IEntityComponentUIBindingsVendor;
struct SInteractionStateType;
struct SDCTag;
struct SCEvtControl_BuildingBlocksSetState;
struct SCEvtControl_BuildingBlocksPerformInteraction;

class CBindingsTriggerSetState : public CBindingsTriggerBase
{
public:
	CBindingsTriggerSetState(unsigned int stateType, unsigned int state)
		: m_stateType(stateType)
		, m_state(state)
	{
	}

	virtual void Call(IEntityPtr userPtr, const char* pParam) override;

private:
	unsigned int m_stateType;
	unsigned int m_state;
};

class CBindingsTriggerPerformInteraction : public CBindingsTriggerBase
{
public:
	explicit CBindingsTriggerPerformInteraction(unsigned int interaction)
		: m_interaction(interaction)
	{
	}

	virtual void Call(IEntityPtr userPtr, const char* pParam) override;

private:
	unsigned int m_interaction;
};

class CInteractionStateBindingsBase
{
public:
	CInteractionStateBindingsBase(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor);
	virtual ~CInteractionStateBindingsBase() = default;

	virtual void SetState(const CStringHash& state) = 0;
	virtual void OnSetState(const CStringHash& state);
	virtual void UpdateAutoStateTime(float addedTimeSeconds);

protected:
	CBindingsVariableInt m_bvTimeChanged;
	CBindingsVariableInt m_TimeToNextState;
};

class CInteractionStateBindingsName : public CInteractionStateBindingsBase
{
public:
	CInteractionStateBindingsName(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor);
	virtual ~CInteractionStateBindingsName() override = default;

	virtual void SetState(const CStringHash& state) override;

private:
	CBindingsVariableString m_bvName;
	std::map<CStringHash, CryStringT<char>> m_stateNameStorage;
};

class CInteractionStateBindingsActive : public CInteractionStateBindingsBase
{
public:
	CInteractionStateBindingsActive(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor);
	virtual ~CInteractionStateBindingsActive() override = default;

	virtual void SetState(const CStringHash& state) override;

private:
	std::map<CStringHash, CBindingsVariableBool> m_stateActiveStorage;
};

class CInteractionStateBindingsUiTag : public CInteractionStateBindingsBase
{
public:
	CInteractionStateBindingsUiTag(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor);
	virtual ~CInteractionStateBindingsUiTag() override = default;

	virtual void SetState(const CStringHash& state) override;

private:
	CBindingsVariableString m_bvUiTagGuid;
	CBindingsVariableString m_bvUiTagName;
	eastl::map<CStringHash, DataCoreRecordRef<SDCTag>, cig::less<CStringHash>, eastl::allocator> m_stateTagStorage;
};

class CEntityComponentUIBindingsInteractions
	: public IComponent
	, public IInteractionStateMachineListener
{
public:
	CEntityComponentUIBindingsInteractions();
	virtual ~CEntityComponentUIBindingsInteractions() override = default;

	static EComponentTypeIndex GetUniqueComponentId()
	{
		static EComponentTypeIndex s_componentTypeIndex = EComponentTypeIndex::INVALID;
		if (s_componentTypeIndex == EComponentTypeIndex::INVALID)
		{
			s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsInteractions").m_value;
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
		return EProfiledSubsystem::PROFILE_UI;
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
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIBindingsInteractions");
		}
		return s_profileMarker;
	}

	virtual void PostInitialize() override;
	virtual void Done() override;

private:
	virtual void OnInteractionStateChange(const CStringHash& stateTypeName, const CStringHash& stateName, const CTagList& stateTags) override;
	virtual void OnInteractionStateTimeChange(const CStringHash& stateTypeName, const CStringHash& stateName, const CTagList& stateTags) override;

	void RmAuthoritySetState(const CSerializedRemoteMethodCallContext& ctx, EntityId userId, unsigned int stateType, unsigned int state);
	void RmAuthorityPerformInteraction(const CSerializedRemoteMethodCallContext& ctx, EntityId userId, unsigned int interaction);

	void SetState(const SCEvtControl_BuildingBlocksSetState& evt);
	void PerformInteraction(const SCEvtControl_BuildingBlocksPerformInteraction& evt);

	std::vector<IBindingsTrigger*> m_triggers;
	std::map<unsigned int, CInteractionStateBindingsBase*> m_interactionStateBindings;
	CSerializedRemoteMethod<void(EntityId, unsigned int, unsigned int)> m_rmAuthoritySetState;
	CSerializedRemoteMethod<void(EntityId, unsigned int)> m_rmAuthorityPerformInteraction;
	mutable ILegacyEventSystem m_legacyEventSystem;
};
