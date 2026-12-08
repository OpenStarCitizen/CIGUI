#pragma once

#include <Bindings/BindingsArray.h>
#include <Bindings/BindingsVariables.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <ICIGUI/ILiteralStringProviderComponent.h>

struct SLiteralStringUserVariable : public IDataCoreStructure
{
	DCString m_name;
	DCString m_defaultValue;

	virtual ~SLiteralStringUserVariable() override = default;
	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override { return nullptr; }
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override { return CStringHash(); }
};

struct SLiteralStringProviderComponentParams : public SDataCoreComponentParams
{
	DataCoreArray<SLiteralStringUserVariable> m_strings;

	virtual ~SLiteralStringProviderComponentParams() override = default;
	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override { return "DataForgeComponentParams"; }
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override { return CStringHash("DataForgeComponentParams"); }
	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override;
};

class CLiteralStringProviderComponent : public ILiteralStringProviderComponent
{
public:
	CLiteralStringProviderComponent() = default;
	virtual ~CLiteralStringProviderComponent() override = default;

	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("LiteralStringProviderComponent");
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == ILiteralStringProviderComponent::GetUniqueComponentId())
		{
			return true;
		}
		return ILiteralStringProviderComponent::IsCompatible(componentId);
	}

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "LiteralStringProviderComponent");
		return s_profileMarker;
	}

	virtual void PostInitialize() override;
	virtual uint64 GetEventSubscriptions() const override;
	virtual void ProcessEvent(SEntityEvent& event) override;
	virtual void SetLiteralString(const int index, const char* newString) override;

private:
	CBindingsArray<CBindingsVariableLocalization> m_bvOutputLocStrings;
};
