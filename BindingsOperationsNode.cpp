#include "StdAfx.h"
#include "BindingsOperationsNode.h"

#include "BindingsDynamicURL.h"
#include "Defs/BindingsOperations_def.h"
#include "Defs/BuildingBlocksNode_def.inl"
#include <Bindings/BindingsDebugHelpers.h>
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IDebugGUI_BuildingBlocksInstance.h>
#include <limits>

CBindingsOperations_StandardNode::CBindingsOperations_StandardNode(
	const SBindingsOperations_BaseDef& rDef,
	const CBindingsURL& rNamespace,
	const IBuildingBlocksCanvasEnvironment& rEnvironment)
	: m_pDef(nullptr)
	, m_pEnvironment(nullptr)
	, m_variablesMask(0)
	, m_targetMask(0)
	, m_useCount(0)
{
	StartUse(rDef, rNamespace, rEnvironment);
}

void CBindingsOperations_StandardNode::StartUse(
	const SBindingsOperations_BaseDef& rDef,
	const CBindingsURL& rNamespace,
	const IBuildingBlocksCanvasEnvironment& rEnvironment)
{
	if (m_pDef != nullptr)
	{
		CRY_ASSERT(&rDef == m_pDef);
		CRY_ASSERT(m_useCount < std::numeric_limits<uint8>::max());
		++m_useCount;
		return;
	}

	m_useCount = 1;
	m_pDef = &rDef;
	m_pEnvironment = &rEnvironment;
	m_value.SetURL(rDef.m_nodeURL);

	const size_t targetCount = rDef.GetOperationTargetCount();
	m_argumentsList.resize(targetCount);

	for (size_t i = 0; i < targetCount; ++i)
	{
		const SBuildingBlocks_NodeDef* pOperationTarget = rDef.GetOperationTarget(i);
		if (pOperationTarget != nullptr)
		{
			CBindingsDynamicURL dynamicPath;
			CBindingsURL nodeURL;
			if (pOperationTarget->BuildDynamicURL(dynamicPath, rNamespace))
			{
				nodeURL = dynamicPath.GetStaticURL();
			}
			else if (pOperationTarget->BindingInheritsNamespace())
			{
				nodeURL = CBindingsURL(rNamespace, pOperationTarget->BindingGetName());
			}
			else
			{
				nodeURL = pOperationTarget->m_nodeURL;
			}

			m_argumentsList[i].SetURL(nodeURL);
			m_targetMask |= static_cast<uint8>(1 << i);
		}
		else
		{
			rDef.WriteOperationValue(i, m_argumentsList[i]);
		}
	}
}

void CBindingsOperations_StandardNode::StopUse()
{
	CRY_ASSERT(m_pDef);
	CRY_ASSERT(m_useCount);

	if (--m_useCount == 0)
	{
		m_pDef = nullptr;
		m_pEnvironment = nullptr;
		for (const IBindingsListener::SVariableNotifier& notifier : m_variableNotifiers)
		{
			notifier.m_rService->RemoveVariableListener(notifier.m_url, this, false);
		}
		m_variableNotifiers.clear();
	}
}

bool CBindingsOperations_StandardNode::InUse() const
{
	return m_useCount != 0;
}

void CBindingsOperations_StandardNode::OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	if (m_pDef == nullptr)
	{
		return;
	}

	CRY_ASSERT(m_useCount);

	const size_t argCount = m_argumentsList.size();
	if (argCount == 1)
	{
		m_argumentsList[0].Copy(rVariable);
	}
	else if (argCount > 1)
	{
		if (m_targetMask == 0)
		{
			m_argumentsList[0].Copy(rVariable);
		}
		else
		{
			const uint32 varID = rStaticURL.GetID();
			bool found = false;
			for (size_t i = 0; i < argCount; ++i)
			{
				if (varID == m_argumentsList[i].GetID())
				{
					m_argumentsList[i].Update(rVariable);
					found = true;
					m_variablesMask |= static_cast<uint8>(1 << i);
				}
			}

			if (!found)
			{
				CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[Bindings] '%s' was sent a variable which isn't an input variable", m_pDef->m_nodeURL.c_str());
				return;
			}

			if (m_variablesMask != m_targetMask)
			{
				return;
			}
		}
	}

	m_pDef->PerformOperation(m_argumentsList, m_value, m_pEnvironment);
	if (m_prevValue.Update(m_value))
	{
		PublishVariable(m_value);
		m_prevValue.CopyValue(m_value);
	}
}

void CBindingsOperations_StandardNode::DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const
{
	if (m_pDef != nullptr)
	{
		rResult.m_hasListeners = !m_listeners.empty();
		m_pDef->DebugGUI_FetchOperationText(m_argumentsList, m_value, rResult.m_title, rResult.m_tooltip);
		rResult.m_valueName = Bindings_DebugGetValueString(m_value);
		rResult.m_col = Bindings_DebugGetTypeColor(m_value.GetTransformFlags());
	}
	else
	{
		rResult.m_col = ColorF(0.663f, 0.663f, 0.663f, 1.0f);
		rResult.m_title = "<unused>";
	}
}
