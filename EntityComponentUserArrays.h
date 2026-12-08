#pragma once

#include <Bindings/BindingsArray.h>
#include <Bindings/BindingsLinearContainer.h>
#include <Bindings/BindingsOptional.h>
#include <Bindings/BindingsStruct.h>
#include <Bindings/BindingsTriggerBase.h>
#include <Bindings/BindingsVariable.h>
#include <Bindings/BindingsServiceVariable.h>
#include <CryCore/Containers/CigEventSystem.h>
#include <CryCore/Containers/phmap_adapter.h>
#include <CryEntitySystem/IComponent.h>
#include <vector>

struct SCEvtControl_BindingsModifyBool;
struct SCEvtControl_BindingsModifyFloat;
struct SCEvtControl_BindingsModifyInt;
struct SCEvtControl_BindingsModifyLocString;
struct SCEvtControl_BindingsModifyString;
struct SCEvtControl_BindingsTrigger;

struct SBindingsUserStructure : public CBindingsStruct
{
	SBindingsUserStructure()
		: CBindingsStruct()
		, m_intVar(0)
		, m_floatVar(0.0f)
		, m_locVar()
		, m_stringVar()
		, m_array()
	{
	}

	virtual ~SBindingsUserStructure() override = default;

	virtual const SBindingsStructDef* GetStructureDef() const override;
	virtual const char* GetTypeName() const override;

	CBindingsVariableInt m_intVar;
	CBindingsVariableFloat m_floatVar;
	CBindingsVariableLocalization m_locVar;
	CBindingsVariableString m_stringVar;
	CBindingsArray<SBindingsUserStructure> m_array;
};

class CEntityComponentUserArrays : public IComponent
{
public:
	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUserArrays");
		return s_componentTypeIndex;
	}

	CEntityComponentUserArrays()
		: IComponent()
		, m_userArray()
		, m_userOptional{}
		, m_toggleOptional{}
		, m_variableList()
		, m_arrayList()
		, m_bvPageNumber(0)
		, m_bvNumPages(0)
		, m_btFirstPage()
		, m_btPreviousPage()
		, m_btNextPage()
		, m_btLastPage()
		, m_legacyEventSystem()
	{
		m_bvPageNumber = 0;
		m_bvPageNumber.SetDirty(false);
		m_bvNumPages = 0;
		m_bvNumPages.SetDirty(false);
	}

	virtual ~CEntityComponentUserArrays() override = default;

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == CEntityComponentUserArrays::GetUniqueComponentId())
		{
			return true;
		}
		return IComponent::IsCompatible(componentId);
	}

	virtual ILegacyEventSystem* GetLegacyEventSystem() const override
	{
		return const_cast<ILegacyEventSystem*>(&m_legacyEventSystem);
	}

	virtual bool NeedLegacyEventHandler() const override { return true; }

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUserArrays");
		return s_profileMarker;
	}

	virtual void PostInitialize() override;

private:
	void OnBindingsTrigger(const SCEvtControl_BindingsTrigger& evt);
	void OnBindingsModifyBool(const SCEvtControl_BindingsModifyBool& evt);
	void OnBindingsModifyInt(const SCEvtControl_BindingsModifyInt& evt);
	void OnBindingsModifyFloat(const SCEvtControl_BindingsModifyFloat& evt);
	void OnBindingsModifyString(const SCEvtControl_BindingsModifyString& evt);
	void OnBindingsModifyLocString(const SCEvtControl_BindingsModifyLocString& evt);

	CBindingsArray<SBindingsUserStructure> m_userArray;
	CBindingsOptional<SBindingsUserStructure> m_userOptional[2];
	CBindingsTriggerBase m_toggleOptional[2];
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_variableList;
	std::vector<CBindingsLinearContainer> m_arrayList;
	CBindingsVariableInt m_bvPageNumber;
	CBindingsVariableInt m_bvNumPages;
	CBindingsTriggerBase m_btFirstPage;
	CBindingsTriggerBase m_btPreviousPage;
	CBindingsTriggerBase m_btNextPage;
	CBindingsTriggerBase m_btLastPage;
	ILegacyEventSystem m_legacyEventSystem;
};
