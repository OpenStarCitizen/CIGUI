#include "StdAfx.h"
#include "Defs/BuildingBlocksStaticVariables_def.inl"

#include "BindingsDynamicURL.h"
#include "BindingsHelpers.h"
#include "BindingsServiceVariable.h"
#include <Bindings/BindingsLinearContainer.h>
#include <Bindings/IBindingsRegistry.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <random>

CBindingsURL SBuildingBlocks_StaticVariableBaseDef::GetURL(const CBindingsURL& rNamespace) const
{
	if (m_name.empty())
	{
		return CBindingsURL();
	}

	return CBindingsDynamicURL(rNamespace, m_name.c_str()).GetStaticURL();
}

uint16 SBuildingBlocks_StaticArrayDataBaseDef::GetVariableCount() const
{
	return static_cast<uint16>(GetArraySize());
}

uint16 SBuildingBlocks_StaticArrayEntryDef::GetVariableCount() const
{
	uint16 maxArraySize = 0;
	for (uint32 i = 0; i < m_structureVariables.m_Count; ++i)
	{
		if (const SBuildingBlocks_StaticArrayDataBaseDef* pDataDef = m_structureVariables[i].GetPtr())
		{
			maxArraySize = std::max<uint16>(maxArraySize, static_cast<uint16>(pDataDef->GetArraySize()));
		}
	}

	uint16 totalCount = 0;
	for (uint32 i = 0; i < m_structureVariables.m_Count; ++i)
	{
		if (const SBuildingBlocks_StaticArrayDataBaseDef* pDataDef = m_structureVariables[i].GetPtr())
		{
			totalCount += std::max<uint16>(maxArraySize, pDataDef->GetVariableCount());
		}
	}

	return totalCount;
}

uint16 SBuildingBlocks_StaticArrayEntryDef::GetArrayCount() const
{
	uint16 maxArraySize = 0;
	for (uint32 i = 0; i < m_structureVariables.m_Count; ++i)
	{
		if (const SBuildingBlocks_StaticArrayDataBaseDef* pDataDef = m_structureVariables[i].GetPtr())
		{
			maxArraySize = std::max<uint16>(maxArraySize, static_cast<uint16>(pDataDef->GetArraySize()));
		}
	}

	return static_cast<uint16>(maxArraySize + 1);
}

bool SBuildingBlocks_StaticArrayEntryDef::HasDuplicates() const
{
	if (m_structureVariables.m_Count == 0)
	{
		return false;
	}

	std::vector<uint32, TempAllocator<uint32>> uniqueMap;
	for (uint32 i = 0; i < m_structureVariables.m_Count; ++i)
	{
		if (const SBuildingBlocks_StaticArrayDataBaseDef* pDataDef = m_structureVariables[i].GetPtr())
		{
			const CBindingsURL dataDefURL(pDataDef->m_name.c_str());
			const uint32 dataDefID = dataDefURL.GetID();
			if (std::find(uniqueMap.begin(), uniqueMap.end(), dataDefID) != uniqueMap.end())
			{
				return true;
			}
			uniqueMap.push_back(dataDefID);
			if (pDataDef->HasDuplicates())
			{
				return true;
			}
		}
	}

	return false;
}

void SBuildingBlocks_StaticArrayEntryDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (!rNamespaceURL.IsValid() || m_structureVariables.m_Count == 0)
	{
		return;
	}

	size_t fixedCount = 0;
	for (uint32 i = 0; i < m_structureVariables.m_Count; ++i)
	{
		if (const SBuildingBlocks_StaticArrayDataBaseDef* pDataDef = m_structureVariables[i].GetPtr())
		{
			fixedCount = std::max(fixedCount, pDataDef->GetArraySize());
		}
	}

	rArrayStorage.emplace_back();
	CBindingsLinearContainer& rArray = rArrayStorage.back();
	rArray.Register(rRegistry, rNamespaceURL, targetPtr, 0);
	rArray.resize(fixedCount);

	for (uint32 i = 0; i < m_structureVariables.m_Count; ++i)
	{
		if (const SBuildingBlocks_StaticArrayDataBaseDef* pDataDef = m_structureVariables[i].GetPtr())
		{
			pDataDef->GetVariables(rRegistry, rNamespaceURL, rVariableStorage, rArrayStorage, fixedCount, targetPtr);
		}
	}
}

void SBuildingBlocks_StaticVariableBooleanDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable(m_value));
	if (result.second)
	{
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableBooleanDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableIntegerDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable(m_value));
	if (result.second)
	{
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableIntegerDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableIntegerConstantDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	CBindingsURL variableURL;
	SBindingsServiceVariable serviceVariable;

	if (m_value != static_cast<EBindingsIntegerConstants::Enum>(0))
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable InvalidIndex had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableIntegerConstantDef::GetVariables");
		return;
	}

	variableURL = CBindingsURL("InvalidIndex");
	serviceVariable = 0xFFFF;
	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), serviceVariable);
	if (result.second)
	{
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableIntegerConstantDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableCanvasDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableCanvasDef::GetVariables",
			variableURL.c_str());
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
	const CryFixedStringT<37> guidString = m_value.GetGUIDString();
	const CryStringT<char> guidValue(guidString.c_str(), guidString.length());
	SBindingsServiceVariable& rVariable = result.first->second;
	rVariable = guidValue;
	rVariable.Register(rRegistry, variableURL, targetPtr, 0);
	rVariable.SetCanModify(false);
}

void SBuildingBlocks_StaticVariableFontStyleDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
	if (result.second)
	{
		const CryFixedStringT<37> guidString = m_value.GetGUIDString();
		const CryStringT<char> guidValue(guidString.c_str(), guidString.length());
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable = guidValue;
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableFontStyleDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableNumberDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable(m_value));
	if (result.second)
	{
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableNumberDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableStringDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
	if (result.second)
	{
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable = m_value.c_str();
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableStringDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableLocalizationDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (!variableURL.IsValid())
	{
		return;
	}

	const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
		rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
	if (result.second)
	{
		SBindingsServiceVariable& rVariable = result.first->second;
		rVariable = CLocString(m_value);
		rVariable.Register(rRegistry, variableURL, targetPtr, 0);
		rVariable.SetCanModify(false);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
			"SBuildingBlocks_StaticVariableLocalizationDef::GetVariables",
			variableURL.c_str());
	}
}

void SBuildingBlocks_StaticVariableArrayDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty())
	{
		return;
	}

	const CBindingsURL variableURL = GetURL(rNamespaceURL);
	if (variableURL.IsValid())
	{
		m_value.GetVariables(rRegistry, variableURL, rVariableStorage, rArrayStorage, targetPtr);
	}
}

bool SBuildingBlocks_StaticVariableArrayDef::HasDuplicates() const
{
	return m_value.HasDuplicates();
}

uint16 SBuildingBlocks_StaticVariableArrayDef::GetVariableCount() const
{
	return m_value.GetVariableCount();
}

uint16 SBuildingBlocks_StaticVariableArrayDef::GetArrayCount() const
{
	return m_value.GetArrayCount();
}

void SBuildingBlocks_StaticArrayDataBooleanDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const bool value = (i < m_values.m_Count) ? m_values[static_cast<uint32>(i)] : false;
		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable(value));
		if (result.second)
		{
			SBindingsServiceVariable& rVariable = result.first->second;
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataBooleanDef::GetVariables",
				variableURL.c_str());
		}
	}
}

void SBuildingBlocks_StaticArrayDataIntegerDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const int64 value = (i < m_values.m_Count) ? m_values[static_cast<uint32>(i)] : 0;
		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable(value));
		if (result.second)
		{
			SBindingsServiceVariable& rVariable = result.first->second;
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataIntegerDef::GetVariables",
				variableURL.c_str());
		}
	}
}

void SBuildingBlocks_StaticArrayDataNumberDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const float value = (i < m_values.m_Count) ? m_values[static_cast<uint32>(i)] : 0.0f;
		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable(value));
		if (result.second)
		{
			SBindingsServiceVariable& rVariable = result.first->second;
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataNumberDef::GetVariables",
				variableURL.c_str());
		}
	}
}

void SBuildingBlocks_StaticArrayDataStringDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
		if (result.second)
		{
			const char* value = (i < m_values.m_Count) ? m_values[static_cast<uint32>(i)].c_str() : "";
			SBindingsServiceVariable& rVariable = result.first->second;
			rVariable = value;
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataStringDef::GetVariables",
				variableURL.c_str());
		}
	}
}

void SBuildingBlocks_StaticArrayDataLocalizationDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
		if (result.second)
		{
			SBindingsServiceVariable& rVariable = result.first->second;
			if (i < m_values.m_Count)
			{
				rVariable = CLocString(m_values[static_cast<uint32>(i)]);
			}
			else
			{
				rVariable = CLocString(Bindings_GetInvalidLocalization());
			}
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataLocalizationDef::GetVariables",
				variableURL.c_str());
		}
	}
}

void SBuildingBlocks_StaticArrayDataArrayDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL arrayEntryURL(arrayIndexURL, m_name.c_str());

		if (i >= m_values.m_Count)
		{
			rArrayStorage.emplace_back();
			rArrayStorage.back().Register(rRegistry, arrayEntryURL, targetPtr, 0);
		}
		else
		{
			m_values[static_cast<uint32>(i)].GetVariables(rRegistry, arrayEntryURL, rVariableStorage, rArrayStorage, targetPtr);
		}
	}
}

uint16 SBuildingBlocks_StaticArrayDataArrayDef::GetVariableCount() const
{
	uint16 count = 0;
	for (uint32 i = 0; i < m_values.m_Count; ++i)
	{
		count += m_values[i].GetVariableCount();
	}
	return count;
}

uint16 SBuildingBlocks_StaticArrayDataArrayDef::GetArrayCount() const
{
	uint16 count = 0;
	for (uint32 i = 0; i < m_values.m_Count; ++i)
	{
		count += m_values[i].GetArrayCount();
	}
	return count;
}

bool SBuildingBlocks_StaticArrayDataArrayDef::HasDuplicates() const
{
	for (uint32 i = 0; i < m_values.m_Count; ++i)
	{
		if (m_values[i].HasDuplicates())
		{
			return true;
		}
	}
	return false;
}

void SBuildingBlocks_StaticArrayDataIntegerRangeDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	const float step = (m_numElements > 1)
		? (static_cast<float>(m_rangeEnd - m_rangeStart) / static_cast<float>(m_numElements - 1))
		: 0.0f;

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
		if (result.second)
		{
			const int value = static_cast<int>(static_cast<float>(i) * step + static_cast<float>(m_rangeStart));
			SBindingsServiceVariable& rVariable = result.first->second;
			rVariable = value;
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataIntegerRangeDef::GetVariables",
				variableURL.c_str());
		}
	}
}

void SBuildingBlocks_StaticArrayDataNumberRangeRandomDef::GetVariables(
	const std::shared_ptr<IBindingsRegistry>& rRegistry,
	const CBindingsURL& rArrayNamespaceURL,
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
	std::vector<CBindingsLinearContainer>& rArrayStorage,
	size_t fixedCount,
	TComponentPtr<const IComponent>& targetPtr) const
{
	if (m_name.empty() || !rArrayNamespaceURL.IsValid() || fixedCount == 0)
	{
		return;
	}

	std::mt19937 generator(static_cast<unsigned int>(m_randomSeed));
	std::uniform_real_distribution<float> varianceDist(-m_randomVariance, m_randomVariance);

	const float step = (m_numElements > 1)
		? ((m_rangeEnd - m_rangeStart) / static_cast<float>(m_numElements - 1))
		: 0.0f;
	const float falloffStart = m_rangeStart + m_falloff;
	const float falloffEnd = m_rangeEnd - m_falloff;
	float prevValue = m_rangeStart - m_randomVariance;

	for (size_t i = 0; i < fixedCount; ++i)
	{
		CryStackStringT<char, 512> annotationName;
		annotationName.Format("[%04llu]", static_cast<unsigned long long>(i));
		const CBindingsURL arrayIndexURL(rArrayNamespaceURL, annotationName.c_str());
		const CBindingsURL variableURL(arrayIndexURL, m_name.c_str());

		const std::pair<cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator, bool> result =
			rVariableStorage.emplace(variableURL.GetID(), SBindingsServiceVariable());
		if (result.second)
		{
			float value = m_rangeStart + static_cast<float>(i) * step;
			if (i != 0 && value >= falloffStart && value <= falloffEnd)
			{
				value += varianceDist(generator);
			}
			if (!m_allowOverlap)
			{
				value = std::max(value, prevValue);
			}
			prevValue = value;
			if (!m_allowOutsideRange)
			{
				value = std::clamp(value, m_rangeStart, m_rangeEnd);
			}

			SBindingsServiceVariable& rVariable = result.first->second;
			rVariable = value;
			rVariable.Register(rRegistry, variableURL, targetPtr, 0);
			rVariable.SetCanModify(false);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Static variable '%s' had duplicate URL entry in variable map. This shouldn't happen!",
				"SBuildingBlocks_StaticArrayDataNumberRangeRandomDef::GetVariables",
				variableURL.c_str());
		}
	}
}

DC_DECLARE_AUTO_REGISTER(BuildingBlocksStaticVariables_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableBase", SBuildingBlocks_StaticVariableBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataBase", SBuildingBlocks_StaticArrayDataBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayEntry", SBuildingBlocks_StaticArrayEntryDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableBoolean", SBuildingBlocks_StaticVariableBooleanDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableInteger", SBuildingBlocks_StaticVariableIntegerDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableNumber", SBuildingBlocks_StaticVariableNumberDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableString", SBuildingBlocks_StaticVariableStringDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableLocalization", SBuildingBlocks_StaticVariableLocalizationDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableIntegerConstant", SBuildingBlocks_StaticVariableIntegerConstantDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableCanvas", SBuildingBlocks_StaticVariableCanvasDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableFontStyle", SBuildingBlocks_StaticVariableFontStyleDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticVariableArray", SBuildingBlocks_StaticVariableArrayDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataBoolean", SBuildingBlocks_StaticArrayDataBooleanDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataInteger", SBuildingBlocks_StaticArrayDataIntegerDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataNumber", SBuildingBlocks_StaticArrayDataNumberDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataString", SBuildingBlocks_StaticArrayDataStringDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataLocalization", SBuildingBlocks_StaticArrayDataLocalizationDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataArray", SBuildingBlocks_StaticArrayDataArrayDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataIntegerRange", SBuildingBlocks_StaticArrayDataIntegerRangeDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StaticArrayDataNumberRangeRandom", SBuildingBlocks_StaticArrayDataNumberRangeRandomDef);
}
