#include "StdAfx.h"
#include "Defs/BindingsOperationsVariables_def.inl"

#include "BindingsDynamicURL.h"
#include <Bindings/BindingsURL.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryString.h>
#include <CrySystem/ISystem.h>

void BindingsOperations_CreateStaticBinding(
	const DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>>& path,
	const DCString& bindingName,
	CryStringT<char>& rOUT_fullPath)
{
	if (bindingName.empty() || path.m_Count == 0)
	{
		return;
	}

	CryStackStringT<char, 512> result;
	for (uint32 i = 0; i < path.m_Count; ++i)
	{
		const SBindingsOperations_PathBaseDef* pElement = path[i].GetPtr();
		if (pElement != nullptr)
		{
			const char* pValue = pElement->GetValue();
			if (pValue == nullptr || *pValue == '0')
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] Bindings variable '%s' has invalid path value",
					bindingName.c_str());
			}
			else
			{
				result += pValue;
				result += CBindingsURL::GetPathDelineatorString();
			}
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] Bindings variable '%s' has invalid path element",
				bindingName.c_str());
		}
	}

	result += bindingName.c_str();
	rOUT_fullPath = result.c_str();
}

bool BindingsOperations_BuildDynamicURL(
	const DCString& bindingName,
	const DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>>& path,
	bool inheritsNamespace,
	const CBindingsURL& rNamespaceURL,
	CBindingsDynamicURL& rOUT_dynamicURL)
{
	if (path.m_Count == 0)
	{
		rOUT_dynamicURL.Initialize(rNamespaceURL, bindingName.c_str());
		return rOUT_dynamicURL.IsDynamic();
	}

	bool hasDynamicSegment = false;
	for (uint32 i = 0; i < path.m_Count; ++i)
	{
		if (path[i].GetPtr()->GetMethod() != ePM_StaticValue)
		{
			hasDynamicSegment = true;
			break;
		}
	}

	if (!hasDynamicSegment)
	{
		return false;
	}

	const size_t segmentCount = path.m_Count;
	rOUT_dynamicURL.m_namespaceURL = rNamespaceURL;
	rOUT_dynamicURL.m_inheritNamespace = inheritsNamespace;
	rOUT_dynamicURL.m_pathStorage.resize(segmentCount + 1);

	for (size_t i = 0; i < segmentCount; ++i)
	{
		const SBindingsOperations_PathBaseDef* pPathElem = path[static_cast<uint32>(i)].GetPtr();
		rOUT_dynamicURL.m_pathStorage[i].first = pPathElem->GetValue();
		rOUT_dynamicURL.m_pathStorage[i].second = pPathElem->GetMethod();
	}

	rOUT_dynamicURL.m_pathStorage[segmentCount].first = bindingName.c_str();
	rOUT_dynamicURL.m_pathStorage[segmentCount].second = ePM_StaticValue;
	return true;
}

void BindingsOperations_ModifyInheritsNamespaceByPath(
	const DCString& bindingName,
	const CryStringT<char>& fullPath,
	bool& rOUT_inheritsNamespace,
	const char*& rOUT_pBindingName)
{
	if (!fullPath.empty())
	{
		rOUT_pBindingName = fullPath.c_str();
		return;
	}

	if (bindingName.empty())
	{
		rOUT_pBindingName = "";
		return;
	}

	rOUT_pBindingName = bindingName.c_str();
	if (*bindingName.c_str() == CBindingsURL::GetPathDelineatorChar())
	{
		++rOUT_pBindingName;
		rOUT_inheritsNamespace = false;
	}
}

const char* SBindingsOperations_PathBaseDef::GetValue() const
{
	CryFatalError("Please override this function");
	return "";
}

EBindingsPathMethod SBindingsOperations_PathBaseDef::GetMethod() const
{
	CryFatalError("Please override this function");
	return ePM_StaticValue;
}

void SBindingsOperations_PathArrayIndexNumberDef::PostLoad()
{
	m_value.Format("[%04llu]", static_cast<uint64>(m_index));
}

const char* SBindingsOperations_PathArrayIndexNumberDef::GetValue() const
{
	return m_value.c_str();
}
