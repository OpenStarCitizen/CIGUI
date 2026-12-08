#include "StdAfx.h"
#include "EntityComponentUserArrays.h"

#include "Defs/BuildingBlocksStaticVariables_def.inl"
#include <CryCore/Events/UI/BindingsEvents.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryLocalization/ILocalizationManager.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <algorithm>

struct SUserArrayElementDef : public IDataCoreStructure
{
	DC_DECLARE_STRUCT(SUserArrayElementDef);

	int m_intVar = 0;
	float m_floatVar = 0.0f;
	DCString m_stringVar;
	CLocIdentifier m_locVar;
	DataCoreArray<SUserArrayElementDef> m_array;
};

struct SUserArraysComponentParams : public SDataCoreComponentParams
{
	DC_DECLARE_COMPONENT_PARAMS(SUserArraysComponentParams, "EntityComponentUserArrays");

	DCString m_name;
	int m_itemsPerPage = 0;
	DataCoreArray<SUserArrayElementDef> m_array;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_StaticVariableArrayDef>> m_alternateArray;
};

BINDINGS_BEGIN_STRUCT(SBindingsUserStructure, "UserStructure")
	BINDINGS_STRUCT_MEMBER("intVar", m_intVar)
	BINDINGS_STRUCT_MEMBER("floatVar", m_floatVar)
	BINDINGS_STRUCT_MEMBER("locVar", m_locVar)
	BINDINGS_STRUCT_MEMBER("stringVar", m_stringVar)
	BINDINGS_STRUCT_MEMBER("array", m_array)
BINDINGS_END_STRUCT()

DC_BEGIN_STRUCT_REGISTRATION(SUserArrayElementDef, "UserArrayElement")
	DC_REGISTER_MEMBER("intVar", m_intVar)
	DC_REGISTER_MEMBER("floatVar", m_floatVar)
	DC_REGISTER_MEMBER("stringVar", m_stringVar)
	DC_REGISTER_MEMBER("locVar", m_locVar)
	DC_REGISTER_MEMBER("array", m_array)
DC_END_STRUCT_REGISTRATION()

DC_BEGIN_COMPONENT_PARAMS_REGISTRATION(SUserArraysComponentParams, "UserArraysComponentParams", "DataForgeComponentParams")
	DC_REGISTER_MEMBER("name", m_name)
	DC_REGISTER_MEMBER("itemsPerPage", m_itemsPerPage)
	DC_REGISTER_MEMBER("array", m_array)
	DC_REGISTER_MEMBER("alternateArray", m_alternateArray)
DC_END_STRUCT_REGISTRATION()

REGISTER_DATACORE_COMPONENT(CEntityComponentUserArrays, EntityComponentUserArrays, SUserArraysComponentParams, "UserArraysComponentParams", 0x2);

DC_DECLARE_AUTO_REGISTER(CEntityComponentUserArrays)
{
	RegisterBindingsStructure<SBindingsUserStructure>();
	DC_REGISTER_STRUCT("UserArrayElement", SUserArrayElementDef);
}

namespace
{
void PopulateArrayImpl(
	const DataCoreArray<SUserArrayElementDef>& arrayDef,
	CBindingsArray<SBindingsUserStructure>& rBindingsArray,
	int itemsPerPage,
	int pageNumber)
{
	const unsigned int totalCount = arrayDef.size();
	if (totalCount == 0)
	{
		return;
	}

	const int startIndex = pageNumber * itemsPerPage;
	size_t targetSize = totalCount;
	if (itemsPerPage > 0)
	{
		const int remaining = static_cast<int>(totalCount) - startIndex;
		targetSize = static_cast<size_t>(std::min(itemsPerPage, remaining));
	}

	if (rBindingsArray.size() != targetSize)
	{
		rBindingsArray.resize(targetSize);
	}

	for (size_t i = 0; i < targetSize; ++i)
	{
		const SUserArrayElementDef& elemDef = arrayDef[startIndex + i];
		SBindingsUserStructure& elem = rBindingsArray[i];

		elem.m_floatVar = elemDef.m_floatVar;
		elem.m_intVar = elemDef.m_intVar;
		elem.m_stringVar = CryStringT<char>(elemDef.m_stringVar.c_str());

		if (elemDef.m_locVar.Compare("@LOC_EMPTY") != 0)
		{
			elem.m_locVar = CLocString(elemDef.m_locVar);
		}
		else
		{
			elem.m_locVar = CLocString::CreateFormatted(L"%s", elemDef.m_stringVar.c_str());
		}

		PopulateArrayImpl(elemDef.m_array, elem.m_array, 0, 0);
	}
}

SBindingsServiceVariable* FindServiceVariableForUpdate(
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& variableList,
	unsigned int id,
	EBindingsVariableType targetType,
	unsigned char transformFlag,
	bool& outTypeMatched)
{
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator it = variableList.find(id);
	if (it == variableList.end())
	{
		outTypeMatched = false;
		return nullptr;
	}
	SBindingsServiceVariable& var = it->second;
	outTypeMatched = (var.m_type == targetType);
	if (!outTypeMatched)
	{
		var.Clear();
		var.m_type = targetType;
		var.m_transformFlags = transformFlag;
	}
	return &var;
}
}

void CEntityComponentUserArrays::PostInitialize()
{
	const SUserArraysComponentParams& params = static_cast<const SUserArraysComponentParams&>(GetDataCoreParams());
	PopulateArrayImpl(params.m_array, m_userArray, params.m_itemsPerPage, m_bvPageNumber.AsInteger());

	TComponentPtr<const IEntityComponentUIBindingsVendor> pVendor = GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>();
	if (pVendor)
	{
		size_t totalVariables = 0;
		size_t totalArrays = 0;
		for (const DataCoreOptional<SBuildingBlocks_StaticVariableArrayDef>& optArray : params.m_alternateArray)
		{
			const SBuildingBlocks_StaticVariableArrayDef* pArrayDef = optArray.GetPtr();
			totalVariables += pArrayDef->GetVariableCount();
			totalArrays += pArrayDef->GetArrayCount();
		}

		m_variableList.reserve(totalVariables);
		m_arrayList.reserve(totalArrays);

		const TComponentPtr<const IComponent> selfPtr = GetComponentPtr();
		if (!params.m_alternateArray.empty())
		{
			const std::shared_ptr<IBindingsRegistry> pRegistry = pVendor->GetRegistry();
			if (pRegistry != nullptr)
			{
				const CBindingsURL& baseURL = pVendor->GetBaseURL();
				for (const DataCoreOptional<SBuildingBlocks_StaticVariableArrayDef>& optArray : params.m_alternateArray)
				{
					optArray.GetPtr()->GetVariables(pRegistry, baseURL, m_variableList, m_arrayList, selfPtr);
				}
			}
		}

		if (gEnv->bClient)
		{
			const char* pComponentName = gEnv->pEntityComponentSystem->GetComponentName(CEntityComponentUserArrays::GetUniqueComponentId());
			m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserArrays, SCEvtControl_BindingsModifyBool>(this, &CEntityComponentUserArrays::OnBindingsModifyBool, pComponentName);
			m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserArrays, SCEvtControl_BindingsModifyFloat>(this, &CEntityComponentUserArrays::OnBindingsModifyFloat, pComponentName);
			m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserArrays, SCEvtControl_BindingsModifyInt>(this, &CEntityComponentUserArrays::OnBindingsModifyInt, pComponentName);
			m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserArrays, SCEvtControl_BindingsModifyString>(this, &CEntityComponentUserArrays::OnBindingsModifyString, pComponentName);
			m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserArrays, SCEvtControl_BindingsModifyLocString>(this, &CEntityComponentUserArrays::OnBindingsModifyLocString, pComponentName);
		}

		CryStackStringT<char, 512> urlName;
		for (int i = 0; i < 2; ++i)
		{
			urlName.Format("toggleOptional%c", 'A' + i);
			pVendor->RegisterVariable(m_toggleOptional[i], urlName.c_str(), GetComponentPtr(), -1);

			urlName.Format("userOptional%c", 'A' + i);
			pVendor->RegisterVariable(m_userOptional[i], urlName.c_str(), GetComponentPtr(), -1);
		}

		pVendor->RegisterVariable(m_userArray, params.m_name.c_str(), nullptr, -1);

		if (params.m_itemsPerPage > 0)
		{
			const CBindingsURL arrayURL(params.m_name.c_str());
			pVendor->RegisterVariable(m_bvPageNumber, CBindingsURL(arrayURL, "pageNumber"), nullptr, -1);

			m_bvNumPages = static_cast<int>(params.m_array.size() / static_cast<size_t>(params.m_itemsPerPage)) + 1;
			pVendor->RegisterVariable(m_bvNumPages, CBindingsURL(arrayURL, "numPages"), nullptr, -1);

			pVendor->RegisterVariable(m_btFirstPage, CBindingsURL(arrayURL, "FirstPage"), pVendor, -1);
			pVendor->RegisterVariable(m_btPreviousPage, CBindingsURL(arrayURL, "PreviousPage"), pVendor, -1);
			pVendor->RegisterVariable(m_btNextPage, CBindingsURL(arrayURL, "NextPage"), pVendor, -1);
			pVendor->RegisterVariable(m_btLastPage, CBindingsURL(arrayURL, "LastPage"), pVendor, -1);
		}
	}

	const char* pComponentName = gEnv->pEntityComponentSystem->GetComponentName(CEntityComponentUserArrays::GetUniqueComponentId());
	m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserArrays, SCEvtControl_BindingsTrigger>(this, &CEntityComponentUserArrays::OnBindingsTrigger, pComponentName);
}

void CEntityComponentUserArrays::OnBindingsTrigger(const SCEvtControl_BindingsTrigger& evt)
{
	bool bPageChanged = false;

	if (evt.m_id == m_btFirstPage.GetVariableID())
	{
		if (m_bvPageNumber.AsInteger() > 0)
		{
			m_bvPageNumber = 0;
			bPageChanged = true;
		}
	}
	else if (evt.m_id == m_btPreviousPage.GetVariableID())
	{
		if (m_bvPageNumber.AsInteger() > 0)
		{
			--m_bvPageNumber;
			bPageChanged = true;
		}
	}
	else if (evt.m_id == m_btNextPage.GetVariableID())
	{
		if (m_bvPageNumber.AsInteger() < m_bvNumPages.AsInteger() - 1)
		{
			++m_bvPageNumber;
			bPageChanged = true;
		}
	}
	else if (evt.m_id == m_btLastPage.GetVariableID())
	{
		m_bvPageNumber = m_bvNumPages.AsInteger() - 1;
		bPageChanged = true;
	}

	if (bPageChanged)
	{
		m_userArray.clear();
		const SUserArraysComponentParams& params = static_cast<const SUserArraysComponentParams&>(GetDataCoreParams());
		PopulateArrayImpl(params.m_array, m_userArray, params.m_itemsPerPage, m_bvPageNumber.AsInteger());
	}

	CryStackStringT<char, 512> temp;
	for (int i = 0; i < 2; ++i)
	{
		if (evt.m_id == m_toggleOptional[i].GetVariableID())
		{
			if (m_userOptional[i].IsSet())
			{
				m_userOptional[i].reset();
			}
			else
			{
				m_userOptional[i].reset(new SBindingsUserStructure());
				m_userOptional[i]->m_floatVar = static_cast<float>(i) * 1.23f;
				m_userOptional[i]->m_intVar = i;

				temp.Format("@Crus_HistMarker_Title_%02d", i + 1);
				const char* pLocLabel = "@LOC_BADSTRING";
				if (temp.c_str() != nullptr)
				{
					pLocLabel = (temp.c_str()[0] == '@') ? temp.c_str() : "@LOC_BADTOKEN";
				}
				const CLocIdentifierRef locIdRef(pLocLabel);
				m_userOptional[i]->m_locVar = CLocString(locIdRef);
			}
			break;
		}
	}
}

void CEntityComponentUserArrays::OnBindingsModifyBool(const SCEvtControl_BindingsModifyBool& evt)
{
	bool typeMatched = false;
	if (SBindingsServiceVariable* pVar = FindServiceVariableForUpdate(m_variableList, evt.m_id, eBVT_Boolean, 1, typeMatched))
	{
		if (typeMatched && pVar->m_variant.b == evt.m_value)
		{
			return;
		}
		pVar->m_variant.b = evt.m_value;
		pVar->SetDirty(false);
	}
}

void CEntityComponentUserArrays::OnBindingsModifyInt(const SCEvtControl_BindingsModifyInt& evt)
{
	bool typeMatched = false;
	if (SBindingsServiceVariable* pVar = FindServiceVariableForUpdate(m_variableList, evt.m_id, eBVT_Integer, 2, typeMatched))
	{
		if (typeMatched && pVar->m_variant.i == evt.m_value)
		{
			return;
		}
		pVar->m_variant.i = evt.m_value;
		pVar->SetDirty(false);
	}
}

void CEntityComponentUserArrays::OnBindingsModifyFloat(const SCEvtControl_BindingsModifyFloat& evt)
{
	bool typeMatched = false;
	if (SBindingsServiceVariable* pVar = FindServiceVariableForUpdate(m_variableList, evt.m_id, eBVT_Float, 4, typeMatched))
	{
		if (typeMatched && pVar->m_variant.f == evt.m_value)
		{
			return;
		}
		pVar->m_variant.f = evt.m_value;
		pVar->SetDirty(false);
	}
}

void CEntityComponentUserArrays::OnBindingsModifyString(const SCEvtControl_BindingsModifyString& evt)
{
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator it = m_variableList.find(evt.m_id);
	if (it != m_variableList.end())
	{
		SBindingsServiceVariable& var = it->second;
		const char* pValue = evt.m_value.c_str();
		if (pValue == nullptr)
		{
			pValue = "";
		}

		if (var.m_type == eBVT_String)
		{
			if (*var.m_variant.s != pValue)
			{
				*var.m_variant.s = pValue;
				var.SetDirty(false);
			}
		}
		else
		{
			var.Clear();
			var.m_type = eBVT_String;
			var.m_transformFlags = 8;
			var.m_variant.s = new CryStringT<char>(pValue);
			var.SetDirty(false);
		}
	}
}

void CEntityComponentUserArrays::OnBindingsModifyLocString(const SCEvtControl_BindingsModifyLocString& evt)
{
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator it = m_variableList.find(evt.m_id);
	if (it != m_variableList.end())
	{
		it->second = CLocString(evt.m_value);
	}
}
