#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_VariableService.h"

#include "BindingsDynamicURL.h"
#include "BindingsHelpers.h"
#include "BindingsNodeBase.h"
#include "BuildingBlocks/BuildingBlocks_EditBoxSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksCanvas_def.inl"
#include "Defs/BuildingBlocksStaticVariables_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/IBindingsListener.h>
#include <Bindings/IBindingsNode.h>
#include <Bindings/IBindingsVariable.h>
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <cstdint>
#include <utility>

CBuildingBlocks_VariableService::CBuildingBlocks_VariableService(
	IEntityComponentUIBindingsConsumer* const pRootConsumer,
	const SBuildingBlocks_CanvasDef* rCanvasDef,
	IBindingsVariableService* const pParentService,
	const CBindingsURL& rNamespace)
	: m_rCanvasDef(rCanvasDef)
	, m_pRootConsumer(pRootConsumer)
	, m_pParentService(pParentService)
{
	m_registryPtr = std::make_shared<CRegistry>();
	ChangeNamespace(rNamespace);
}

CBuildingBlocks_VariableService::~CBuildingBlocks_VariableService()
{
	for (std::pair<const CBindingsURL, IBindingsNode*>& entry : m_variableObservers)
	{
		entry.second->ClearVariableNotifiers();
		delete entry.second;
		entry.second = nullptr;
	}
}

IBindingsNode* CBuildingBlocks_VariableService::FindListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) const
{
	if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(rVariableURL.GetID()))
	{
		return FindServiceListenerNode(pServiceVariable);
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->FindListenerNode(rVariableURL, isTimestamp);
	}

	return nullptr;
}

IBindingsNode* CBuildingBlocks_VariableService::FindServiceListenerNode(const IBindingsVariable* pVariable) const
{
	const std::unordered_map<CBindingsURL, IBindingsNode*>::const_iterator it = m_variableObservers.find(pVariable->GetURL());
	if (it == m_variableObservers.end())
	{
		return nullptr;
	}
	return it->second;
}

IBindingsNode* CBuildingBlocks_VariableService::GetOrCreateListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp)
{
	if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(rVariableURL.GetID()))
	{
		return GetOrCreateServiceListenerNode(pServiceVariable);
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->GetOrCreateListenerNode(rVariableURL, isTimestamp);
	}

	return nullptr;
}

IBindingsNode* CBuildingBlocks_VariableService::GetOrCreateListenerNode(const CBindingsDynamicURL& rDynamicURL, bool isTimestamp)
{
	if (FindServiceVariable(rDynamicURL.GetStaticURL().GetID()) != nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : dynamic URLs are not supported for static variables ('%s')",
			"CBuildingBlocks_VariableService::GetOrCreateListenerNode",
			rDynamicURL.GetStaticURL().GetDebugName());
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->GetOrCreateListenerNode(rDynamicURL, isTimestamp);
	}

	return nullptr;
}

IBindingsNode* CBuildingBlocks_VariableService::GetOrCreateServiceListenerNode(const IBindingsVariable* pVariable)
{
	IBindingsNode*& rpNode = m_variableObservers[pVariable->GetURL()];
	if (rpNode == nullptr)
	{
		rpNode = new CBindingsNodeBase();
	}
	return rpNode;
}

void CBuildingBlocks_VariableService::AddVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener)
{
	if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(rVariableURL.GetID()))
	{
		if (IBindingsNode* const pListenerNode = GetOrCreateServiceListenerNode(pServiceVariable))
		{
			pListener->AddVariableNotifier(*this, pServiceVariable->GetURL());
			pListenerNode->AddListener(pListener);
		}
		if (pListener != nullptr)
		{
			pListener->OnVariableUpdated(*pServiceVariable, pServiceVariable->GetURL());
		}
	}
	else if (m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->AddVariableListener(rVariableURL, pListener);
	}
}

void CBuildingBlocks_VariableService::AddVariableListener(const CBindingsDynamicURL& rVariableURL, IBindingsListener* pListener)
{
	if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(rVariableURL.GetStaticURL().GetID()))
	{
		if (IBindingsNode* const pListenerNode = GetOrCreateServiceListenerNode(pServiceVariable))
		{
			pListener->AddVariableNotifier(*this, pServiceVariable->GetURL());
			pListenerNode->AddListener(pListener);
		}
		if (pListener != nullptr)
		{
			pListener->OnVariableUpdated(*pServiceVariable, pServiceVariable->GetURL());
		}
	}
	else if (m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->AddVariableListener(rVariableURL, pListener);
	}
}

void CBuildingBlocks_VariableService::RemoveVariableListener(
	const CBindingsURL& rVariableURL,
	IBindingsListener* pListener,
	bool shouldClear)
{
	if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(rVariableURL.GetID()))
	{
		const CBindingsURL serviceURL = pServiceVariable->GetURL();
		const std::unordered_map<CBindingsURL, IBindingsNode*>::iterator it = m_variableObservers.find(serviceURL);
		if (it != m_variableObservers.end())
		{
			IBindingsNode* const pNode = it->second;
			if (pNode != nullptr && pNode->RemoveListener(pListener) && !pNode->HasListeners())
			{
				delete pNode;
				m_variableObservers.erase(it);
			}
		}

		if (shouldClear)
		{
			pListener->RemoveVariableNotifier(serviceURL);
		}
	}
	else if (m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->RemoveVariableListener(rVariableURL, pListener, shouldClear);
	}
}

void CBuildingBlocks_VariableService::RegisterVariableListener(
	IBindingsNode& rVariableNode,
	const CBindingsURL& rVariableURL,
	IBindingsListener* pListener)
{
	if (FindServiceVariable(rVariableURL.GetID()) != nullptr)
	{
		pListener->AddVariableNotifier(*this, rVariableURL);
		rVariableNode.AddListener(pListener);
	}
	else if (m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->RegisterVariableListener(rVariableNode, rVariableURL, pListener);
	}
}

void CBuildingBlocks_VariableService::PublishVariable(const CBindingsURL& rVariableURL)
{
	if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(rVariableURL.GetID()))
	{
		if (IBindingsNode* const pListenerNode = FindServiceListenerNode(pServiceVariable))
		{
			pListenerNode->PublishVariable(*pServiceVariable);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[Bindings] %s : '%s' variable is not observed on Service",
				"CBuildingBlocks_VariableService::PublishVariable",
				rVariableURL.GetDebugName());
		}
	}
	else if (m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->PublishVariable(rVariableURL);
	}
}

void CBuildingBlocks_VariableService::AddPulledVariable(const CBindingsURL& rVariableURL)
{
	if (FindServiceVariable(rVariableURL.GetID()) != nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : Attempting to add static variable '%s' as a pulled binding! Static variables should not be pulled.",
			"CBuildingBlocks_VariableService::AddPulledVariable",
			rVariableURL.GetDebugName());
	}
	else if (m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->AddPulledVariable(rVariableURL);
	}
}

void CBuildingBlocks_VariableService::RemovePulledVariable(const CBindingsURL& rVariableURL)
{
	if (FindServiceVariable(rVariableURL.GetID()) == nullptr && m_pRootConsumer != nullptr)
	{
		m_pRootConsumer->RemovePulledVariable(rVariableURL);
	}
}

const IBindingsVariable* CBuildingBlocks_VariableService::FindVariable(unsigned int variableID) const
{
	const IBindingsVariable* pResult = FindServiceVariable(variableID);
	if (pResult == nullptr && m_pRootConsumer != nullptr)
	{
		pResult = m_pRootConsumer->FindVariable(variableID);
	}
	return pResult;
}

const IBindingsVariable* CBuildingBlocks_VariableService::FindVariable(const CBindingsURL& rVariableURL) const
{
	const IBindingsVariable* pResult = FindServiceVariable(rVariableURL.GetID());
	if (pResult == nullptr && m_pRootConsumer != nullptr)
	{
		pResult = m_pRootConsumer->FindVariable(rVariableURL.GetID());
	}
	return pResult;
}

const IBindingsVariable* CBuildingBlocks_VariableService::FindServiceVariable(unsigned int variableID) const
{
	if (!m_registryPtr->m_variables.empty())
	{
		const std::unordered_map<unsigned int, IBindingsVariable*>::const_iterator it = m_registryPtr->m_variables.find(variableID);
		if (it != m_registryPtr->m_variables.end() && it->second != nullptr)
		{
			return it->second;
		}
	}

	if (m_pParentService != nullptr)
	{
		return m_pParentService->FindServiceVariable(variableID);
	}

	return nullptr;
}

const IBindingsVariable* CBuildingBlocks_VariableService::FindServiceVariable(const CBindingsURL& rVariableURL) const
{
	return FindServiceVariable(rVariableURL.GetID());
}

bool CBuildingBlocks_VariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	bool newVariable) const
{
	if (FindServiceVariable(rModifierURL.GetID()) != nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : Attempted to modify static boolean variable '%s'! Static variables cannot be modified.",
			"CBuildingBlocks_VariableService::RequestModifyVariable",
			rModifierURL.GetDebugName());
		return false;
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->RequestModifyVariable(rModifierURL, userPtr, newVariable);
	}

	return false;
}

bool CBuildingBlocks_VariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	int64 newVariable,
	bool isAbsolute) const
{
	if (FindServiceVariable(rModifierURL.GetID()) != nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : Attempted to modify static integer variable '%s'! Static variables cannot be modified.",
			"CBuildingBlocks_VariableService::RequestModifyVariable",
			rModifierURL.GetDebugName());
		return false;
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->RequestModifyVariable(rModifierURL, userPtr, newVariable, isAbsolute);
	}

	return false;
}

bool CBuildingBlocks_VariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	float newVariable) const
{
	if (FindServiceVariable(rModifierURL.GetID()) != nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : Attempted to modify static number variable '%s'! Static variables cannot be modified.",
			"CBuildingBlocks_VariableService::RequestModifyVariable",
			rModifierURL.GetDebugName());
		return false;
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->RequestModifyVariable(rModifierURL, userPtr, newVariable);
	}

	return false;
}

bool CBuildingBlocks_VariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	const CryStringT<char>& newVariable) const
{
	if (FindServiceVariable(rModifierURL.GetID()) != nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : Attempted to modify static string variable '%s'! Static variables cannot be modified.",
			"CBuildingBlocks_VariableService::RequestModifyVariable",
			rModifierURL.GetDebugName());
		return false;
	}

	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->RequestModifyVariable(rModifierURL, userPtr, newVariable);
	}

	return false;
}

const CBindingsURL& CBuildingBlocks_VariableService::Resolve(const CBindingsURL& rDynamicID) const
{
	if (m_pRootConsumer != nullptr)
	{
		return m_pRootConsumer->Resolve(rDynamicID);
	}
	return rDynamicID;
}

bool CBuildingBlocks_VariableService::CallTrigger(
	const CBindingsURL& rVariableURL,
	IEntityPtr userPtr,
	const char* pParam,
	int __formal) const
{
	if (m_pRootConsumer == nullptr)
	{
		return false;
	}

	CBindingsURL triggerURL(rVariableURL);
	const IBindingsVariable* pRedirectVar = FindServiceVariable(rVariableURL.GetID());
	if (pRedirectVar == nullptr)
	{
		pRedirectVar = m_pRootConsumer->FindVariable(rVariableURL.GetID());
	}

	if (pRedirectVar != nullptr && pRedirectVar->GetTransformFlags() == eBTF_AsTrigger)
	{
		triggerURL = CBindingsURL(static_cast<uint32>(pRedirectVar->AsInteger()));
	}

	if (m_pCurrentlyFocusedEditBox != nullptr)
	{
		if (triggerURL.GetID() == CBuildingBlocks_EditBoxSceneNode::s_editBoxCutTrigger)
		{
			m_pCurrentlyFocusedEditBox->TriggerCut();
			return true;
		}
		if (triggerURL.GetID() == CBuildingBlocks_EditBoxSceneNode::s_editBoxCopyTrigger)
		{
			m_pCurrentlyFocusedEditBox->TriggerCopy();
			return true;
		}
		if (triggerURL.GetID() == CBuildingBlocks_EditBoxSceneNode::s_editBoxPasteTrigger)
		{
			m_pCurrentlyFocusedEditBox->TriggerPaste();
			return true;
		}
		if (triggerURL.GetID() == CBuildingBlocks_EditBoxSceneNode::s_editBoxConfirmTrigger)
		{
			m_pCurrentlyFocusedEditBox->TriggerConfirm();
			return true;
		}
		if (triggerURL.GetID() == CBuildingBlocks_EditBoxSceneNode::s_editBoxClearTrigger)
		{
			m_pCurrentlyFocusedEditBox->m_variableValue.clear();
			m_pCurrentlyFocusedEditBox->ChangeVariable(true);
			if (CBuildingBlocks_SceneNode* const pTextBoxNode = m_pCurrentlyFocusedEditBox->m_pTextBoxNode)
			{
				const CLocString& rHelperString = m_pCurrentlyFocusedEditBox->GetField(EBuildingBlocksLocalizationField::EditBoxHelperString);
				if (!rHelperString.empty())
				{
					pTextBoxNode->UpdateLocalizationField(static_cast<EBuildingBlocksLocalizationField::Enum>(1), rHelperString);
					pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
				}
			}
			return true;
		}
	}

	return m_pRootConsumer->CallTrigger(triggerURL, userPtr, pParam, 0);
}

void CBuildingBlocks_VariableService::DebugGUI_ForEachServiceVariable(
	const CigFunction<void(const IBindingsVariable*)>& cb,
	bool includeAncestors,
	bool includeUnobserved) const
{
	if (includeAncestors && m_pParentService != nullptr)
	{
		m_pParentService->DebugGUI_ForEachServiceVariable(cb, true, includeUnobserved);
	}

	if (includeUnobserved)
	{
		for (const std::pair<const unsigned int, SBindingsServiceVariable>& entry : m_serviceVariables)
		{
			cb(&entry.second);
		}
	}
	else
	{
		for (const std::pair<const CBindingsURL, IBindingsNode*>& entry : m_variableObservers)
		{
			if (const IBindingsVariable* const pServiceVariable = FindServiceVariable(entry.first.GetID()))
			{
				cb(pServiceVariable);
			}
		}
	}
}

void CBuildingBlocks_VariableService::ChangeNamespace(const CBindingsURL& rNamespace)
{
	const uint16 staticVarCount = m_rCanvasDef->GetStaticVariableCount();
	const uint16 staticArrayCount = m_rCanvasDef->GetStaticArrayCount();
	TComponentPtr<const IComponent> targetPtr;

	if (staticVarCount != 0 || staticArrayCount != 0)
	{
		m_serviceVariables.reserve(staticVarCount);
		m_serviceArrays.reserve(staticArrayCount);

		for (const DataCoreOptional<SBuildingBlocks_StaticVariableBaseDef>& varDef : m_rCanvasDef->m_staticVariables)
		{
			if (const SBuildingBlocks_StaticVariableBaseDef* const pVarDef = varDef.get())
			{
				pVarDef->GetVariables(m_registryPtr, rNamespace, m_serviceVariables, m_serviceArrays, targetPtr);
			}
		}
	}
}

void CBuildingBlocks_VariableService::AddServiceVariable(const CBindingsURL& rVariableURL, const SBindingsServiceVariable& rVariable)
{
	const std::pair<
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator,
		bool> result = m_serviceVariables.emplace(rVariableURL.GetID(), rVariable);

	if (!result.second)
	{
		cigHandleCodeAssertStaticMessage(
			"result.second;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:449;already registered");
	}

	const TComponentPtr<const IComponent> targetPtr;
	result.first->second.Register(m_registryPtr, rVariableURL, targetPtr, 0);
}

bool CBuildingBlocks_VariableService::ChangeServiceVariable(const CBindingsURL& rVariableURL, const SBindingsServiceVariable& rNewVariable)
{
	const cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator it = m_serviceVariables.find(rVariableURL.GetID());
	if (it == m_serviceVariables.end())
	{
		return false;
	}

	if (it->second.GetTransformFlags() != rNewVariable.GetTransformFlags())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"it->second.GetTransformFlags() == newVariable.GetTransformFlags();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:463;[BuildingBlocks] %s : Variable at address '%s' type mismatch",
			"CBuildingBlocks_VariableService::ChangeServiceVariable",
			rVariableURL.GetDebugName());
	}

	if (!it->second.CanModify())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"it->second.CanModify();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:464;[BuildingBlocks] %s : Variable at address '%s' can not be modified",
			"CBuildingBlocks_VariableService::ChangeServiceVariable",
			rVariableURL.GetDebugName());
	}

	it->second = rNewVariable;
	if (IBindingsNode* const pListenerNode = FindServiceListenerNode(&it->second))
	{
		pListenerNode->PublishVariable(it->second);
	}

	return true;
}

bool CBuildingBlocks_VariableService::RemoveServiceVariable(const CBindingsURL& rVariableURL)
{
	const cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator it = m_serviceVariables.find(rVariableURL.GetID());
	if (it == m_serviceVariables.end())
	{
		return false;
	}

	if (it->second.IsRegistered())
	{
		it->second.Unregister();
	}

	if (IBindingsNode* const pListenerNode = FindServiceListenerNode(&it->second))
	{
		pListenerNode->ClearVariableNotifiers();
	}

	m_serviceVariables.erase(it);
	return true;
}

void CBuildingBlocks_VariableService::CreateOrModifyVariable(const CBindingsURL& rVariableURL, const CLocString& rValue)
{
	SBindingsServiceVariable* pVariable = nullptr;
	const std::unordered_map<unsigned int, IBindingsVariable*>::const_iterator regIt = m_registryPtr->m_variables.find(rVariableURL.GetID());
	if (regIt == m_registryPtr->m_variables.end())
	{
		const cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator serviceVarIt = m_serviceVariables.find(rVariableURL.GetID());
		if (serviceVarIt == m_serviceVariables.end())
		{
			const std::pair<
				cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator,
				bool> inserted = m_serviceVariables.emplace(rVariableURL.GetID(), SBindingsServiceVariable());
			if (!inserted.second)
			{
				return;
			}
			inserted.first->second = rValue;
			pVariable = &inserted.first->second;
		}
		else
		{
			pVariable = &serviceVarIt->second;
			if (!pVariable->CanModify())
			{
				cigHandleCodeAssertDynamicMessageImpl(
					"serviceVarIt->second.CanModify();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:512;[BuildingBlocks] %s : Variable at address '%s' can not be modified",
					"CBuildingBlocks_VariableService::CreateOrModifyVariable",
					rVariableURL.GetDebugName());
			}
		}

		if (pVariable == nullptr)
		{
			return;
		}

		const TComponentPtr<const IComponent> targetPtr;
		pVariable->Register(m_registryPtr, rVariableURL, targetPtr, 0);
	}
	else
	{
		pVariable = static_cast<SBindingsServiceVariable*>(regIt->second);
		if (pVariable == nullptr)
		{
			return;
		}
	}

	if ((pVariable->GetTransformFlags() & eBTF_AsLocalization) == 0)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"(pVariable->GetTransformFlags() & eBTF_AsLocalization) > 0;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:530;[BuildingBlocks] %s : Attempted to modify a non-Static service variable '%s' with a Localization value.",
			"CBuildingBlocks_VariableService::CreateOrModifyVariable",
			rVariableURL.GetDebugName());
	}

	if (pVariable->AsLocalization() != rValue)
	{
		SBindingsServiceVariable updatedValue;
		updatedValue = rValue;
		pVariable->CopyValue(updatedValue);

		if (m_pRootConsumer != nullptr)
		{
			if (IBindingsNode* const pListenerNode = m_pRootConsumer->FindListenerNode(rVariableURL, false))
			{
				pListenerNode->PublishVariable(*pVariable);
			}
		}
	}
}

void CBuildingBlocks_VariableService::SetContextMenuTriggers(
	const SBuildingBlocks_ContextMenuPolicyDef& rPolicyDef,
	const CBindingsURL& rNamespaceURL)
{
	m_contextMenuURL = CBindingsURL(rNamespaceURL, rPolicyDef.m_namespace.c_str());

	const size_t itemCount = rPolicyDef.m_menuItems.size();
	m_contextMenuItemData.Reserve(itemCount);

	for (const SBuildingBlocks_ContextMenuItem& menuItem : rPolicyDef.m_menuItems)
	{
		if (menuItem.m_locString.GetKeyString() != "@LOC_EMPTY")
		{
			m_contextMenuItemData.PushBack(SContextMenuItemSetup(CLocString(menuItem.m_locString)));
			if (!menuItem.m_triggerURL.empty())
			{
				const CBindingsURL triggerURL = Bindings_CreateRelativePathURL(rNamespaceURL, menuItem.m_triggerURL.c_str());
				m_contextMenuItemData.Back().m_triggerID = static_cast<int64>(triggerURL.GetID());
			}
		}
	}

	if (!m_contextMenuItemData.IsEmpty())
	{
		const TComponentPtr<const IComponent> targetPtr;
		m_contextMenuItemData.Register(m_registryPtr, m_contextMenuURL, targetPtr, 0);
	}
}

void CBuildingBlocks_VariableService::ClearContextMenuTriggers()
{
	m_contextMenuItemData.Unregister();
	m_contextMenuItemData.Clear();
	m_triggerIntercepts.clear();
}

void CBuildingBlocks_VariableService::SetCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox)
{
	if (m_pCurrentlyFocusedEditBox != nullptr && m_pCurrentlyFocusedEditBox != pEditBox)
	{
		m_pCurrentlyFocusedEditBox->SetFocused(false);
	}
	m_pCurrentlyFocusedEditBox = pEditBox;
}

const CBuildingBlocks_EditBoxSceneNode* CBuildingBlocks_VariableService::GetCurrentSelectedEditBox() const
{
	return m_pCurrentlyFocusedEditBox;
}

void CBuildingBlocks_VariableService::ClearCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox)
{
	if (m_pCurrentlyFocusedEditBox == pEditBox)
	{
		m_pCurrentlyFocusedEditBox = nullptr;
	}
}

bool CBuildingBlocks_VariableService::CRegistry::InsertVariable(
	IBindingsVariable& rBindingsVariable,
	const CBindingsURL& rVariableURL)
{
	if (rVariableURL.GetID() == static_cast<uint32>(-1))
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:602;[Bindings] '%s' - Attempting to register a Variable with an invalid address",
			"CBuildingBlocks_VariableService::CRegistry::InsertVariable");
		return false;
	}

	CIGWAutoLock lock(m_lock);
	const std::unordered_map<unsigned int, IBindingsVariable*>::const_iterator it = m_variables.find(rVariableURL.GetID());
	if (it == m_variables.end())
	{
		m_variables[rVariableURL.GetID()] = &rBindingsVariable;
		return true;
	}

	if (it->second == &rBindingsVariable)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] '%s' - '%s' Variable already registered",
			"CBuildingBlocks_VariableService::CRegistry::InsertVariable",
			rVariableURL.GetDebugName());
	}
	else
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:616;[Bindings] '%s' - Attempting to register Variable '%s' and address is already in use",
			"CBuildingBlocks_VariableService::CRegistry::InsertVariable",
			rVariableURL.GetDebugName());
	}

	return false;
}

void CBuildingBlocks_VariableService::CRegistry::RemoveVariable(IBindingsVariable& rBindingsVariable)
{
	if (rBindingsVariable.GetURL().GetID() == static_cast<uint32>(-1))
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:629;[Bindings] '%s' - Attempting to unregister a Variable with an invalid address",
			"CBuildingBlocks_VariableService::CRegistry::RemoveVariable");
		return;
	}

	CIGWAutoLock lock(m_lock);
	const std::unordered_map<unsigned int, IBindingsVariable*>::const_iterator it = m_variables.find(rBindingsVariable.GetID());
	if (it == m_variables.end())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VariableService.cpp:637;[Bindings] : '%s' - '%s' Variable is not registered to this Vendor",
			"CBuildingBlocks_VariableService::CRegistry::RemoveVariable",
			rBindingsVariable.GetURL().GetDebugName());
		return;
	}

	m_variables.erase(it);
}
