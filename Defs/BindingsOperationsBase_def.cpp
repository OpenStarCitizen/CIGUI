#include "StdAfx.h"
#include "Defs/BindingsOperations_def.h"
#include "BindingsOperationsNode.h"
#include <algorithm>

IBindingsNode* SBindingsOperations_BaseDef::CreateOperation(const CBindingsURL& rNamespace, IBuildingBlocksCanvasEnvironment* pEnvironment) const
{
	return new CBindingsOperations_StandardNode(*this, rNamespace, *pEnvironment);
}

size_t SBindingsOperations_BaseDef::GetOperationTargetCount() const
{
	return m_opTargets.size();
}

const SBuildingBlocks_NodeDef* SBindingsOperations_BaseDef::GetOperationTarget(size_t index) const
{
	if (index < m_opTargets.size())
	{
		return m_opTargets[index];
	}
	return nullptr;
}

bool SBindingsOperations_BaseDef::HasCyclicTarget(std::vector<const SBuildingBlocks_NodeDef*, TempAllocator<const SBuildingBlocks_NodeDef*>>& comparisonVector) const
{
	for (size_t i = 0; i < m_opTargets.size(); ++i)
	{
		const SBuildingBlocks_NodeDef* pTarget = m_opTargets[i];
		if (pTarget != nullptr)
		{
			if (pTarget == this || std::find(comparisonVector.begin(), comparisonVector.end(), pTarget) != comparisonVector.end())
			{
				return true;
			}
			if (std::find(comparisonVector.begin(), comparisonVector.end(), this) == comparisonVector.end())
			{
				comparisonVector.push_back(this);
			}
			if (pTarget->HasCyclicTarget(comparisonVector))
			{
				return true;
			}
		}
	}

	std::vector<const SBuildingBlocks_NodeDef*, TempAllocator<const SBuildingBlocks_NodeDef*>>::iterator it = std::find(comparisonVector.begin(), comparisonVector.end(), this);
	if (it != comparisonVector.end())
	{
		comparisonVector.erase(it);
	}
	return false;
}

void SBindingsOperations_BaseDef::ClearTargets()
{
	m_opTargets.clear();
}

void SBindingsOperations_BaseDef::DebugGUI_FetchOperationText(
	const std::vector<SBindingsVariantVariable>& rArgs,
	const SBindingsVariantVariable& rOutput,
	CryStackStringT<char, 512>& rNameResult,
	CryStackStringT<char, 512>& rTooltipResult) const
{
	rNameResult = GetTypeName() + 23;
	rNameResult += " =";
}
