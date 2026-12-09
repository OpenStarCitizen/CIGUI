#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ListSceneNode.h"

#include "BindingsDynamicURL.h"
#include "BindingsNodeBase.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/Policies/BuildingBlocks_UnidirectionalScrollerPolicy.h"
#include "CIGUI.h"
#include <Bindings/IBindingsVariable.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryInput/IInput.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksJobManager.h>
#include <algorithm>
#include <cstddef>
#include <cstring>

SStaticFieldUpdaterSettings CBuildingBlocks_ListSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_ListSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_ListSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_ListSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_ListSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_ListSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_ListSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_ListSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetListDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("arrayVariable", offsetof(SBuildingBlocks_WidgetListDef, m_arrayVariable)),
			SDataCoreFieldDesc::Create<DCString>("selectedVariable", offsetof(SBuildingBlocks_WidgetListDef, m_selectedVariable)),
			SDataCoreFieldDesc::Create<DCString>("hoverVariable", offsetof(SBuildingBlocks_WidgetListDef, m_hoverVariable)),
			SDataCoreFieldDesc::Create<DCString>("gamepadNavVariable", offsetof(SBuildingBlocks_WidgetListDef, m_gamepadNavVariable)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("target", offsetof(SBuildingBlocks_WidgetListDef, m_target)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ListNavigationType::Enum>("listNavigationType", offsetof(SBuildingBlocks_WidgetListDef, m_listNavigationType)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ActivationButtonAction::Enum>("selectionActivationEvent", offsetof(SBuildingBlocks_WidgetListDef, m_selectionActivationEvent)),
			SDataCoreFieldDesc::Create<bool>("useVirtualization", offsetof(SBuildingBlocks_WidgetListDef, m_useVirtualization)),
			SDataCoreFieldDesc::Create<uint16>("preCacheAmount", offsetof(SBuildingBlocks_WidgetListDef, m_preCacheAmount)),
			SDataCoreFieldDesc::Create<bool>("selectOnHighlight", offsetof(SBuildingBlocks_WidgetListDef, m_selectOnHighlight)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetListDef::TypeName(),
			&creator,
			defs,
			10u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetListDef));
	}
};

static _CBuildingBlocks_ListSceneNode_AutoRegister s___CBuildingBlocks_ListSceneNode_AutoRegister;

namespace
{
	void RecursiveCreateBindingsOperations(
		CBuildingBlocks_SceneNode& rNode,
		const CBindingsURL& rSelectedURL,
		const CBindingsURL& rContainerURL,
		uint16 index)
	{
		rNode.DestroyOperations();
		rNode.SetElementIndex(index, rSelectedURL, rContainerURL);
		rNode.ForEachChild(
			[&rSelectedURL, &rContainerURL, index](CBuildingBlocks_SceneNode* pChild) -> bool
			{
				if (pChild != nullptr)
				{
					RecursiveCreateBindingsOperations(*pChild, rSelectedURL, rContainerURL, index);
				}
				return true;
			},
			false);
	}
}

SBuildingBlocks_IndexVariableService::SBuildingBlocks_IndexVariableService(
	IBindingsVariableService* pParentService,
	const CBindingsURL& rNamespace)
	: m_pParentVariableService(pParentService)
	, m_namespace(rNamespace)
{
}

SBuildingBlocks_IndexVariableService::~SBuildingBlocks_IndexVariableService()
{
	for (std::pair<const CBindingsURL, IBindingsNode*>& entry : m_variableObservers)
	{
		if (entry.second != nullptr)
		{
			entry.second->ClearVariableNotifiers();
			delete entry.second;
			entry.second = nullptr;
		}
	}
	m_variableObservers.clear();
}

IBindingsNode* SBuildingBlocks_IndexVariableService::FindListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) const
{
	if (m_indexVariables.find(rVariableURL) != m_indexVariables.end())
	{
		CRY_ASSERT_DATA(nullptr, static_cast<EDevTeam>(34), rVariableURL.IsValid(), "[Bindings] %s : Attempting to create an invalid dynamic Node on IndexVariableService", "SBuildingBlocks_IndexVariableService::FindListenerNode");
		const std::unordered_map<CBindingsURL, IBindingsNode*>::const_iterator it = m_variableObservers.find(rVariableURL);
		if (it != m_variableObservers.end())
		{
			return it->second;
		}
		return nullptr;
	}

	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->FindListenerNode(rVariableURL, isTimestamp) : nullptr;
}

IBindingsNode* SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode(const CBindingsDynamicURL& rDynamicURL, bool isTimestamp)
{
	const CBindingsURL& rVariableURL = rDynamicURL.GetStaticURL();
	if (!rVariableURL.IsValid())
	{
		CRY_ASSERT_DATA(nullptr, static_cast<EDevTeam>(34), false, "[Bindings] %s : Attempting to create an invalid dynamic Node on IndexVariableService", "SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode");
		return nullptr;
	}

	if (m_indexVariables.find(rVariableURL) != m_indexVariables.end())
	{
		IBindingsNode*& rpNode = m_variableObservers[rVariableURL];
		if (rpNode == nullptr)
		{
			rpNode = new CBindingsNodeBase();
		}
		return rpNode;
	}

	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->GetOrCreateListenerNode(rDynamicURL, isTimestamp) : nullptr;
}

IBindingsNode* SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp)
{
	if (!rVariableURL.IsValid())
	{
		CRY_ASSERT_DATA(nullptr, static_cast<EDevTeam>(34), false, "[Bindings] %s : Attempting to create an invalid dynamic Node on IndexVariableService", "SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode");
		return nullptr;
	}

	if (m_indexVariables.find(rVariableURL) != m_indexVariables.end())
	{
		IBindingsNode*& rpNode = m_variableObservers[rVariableURL];
		if (rpNode == nullptr)
		{
			rpNode = new CBindingsNodeBase();
		}
		return rpNode;
	}

	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->GetOrCreateListenerNode(rVariableURL, isTimestamp) : nullptr;
}

void SBuildingBlocks_IndexVariableService::AddVariableListener(const CBindingsDynamicURL& rVariableURL, IBindingsListener* pListener)
{
	const CBindingsURL& rStaticURL = rVariableURL.GetStaticURL();
	const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::const_iterator varIt = m_indexVariables.find(rStaticURL);
	if (varIt != m_indexVariables.end())
	{
		if (IBindingsNode* const pNode = GetOrCreateListenerNode(rStaticURL, false))
		{
			RegisterVariableListener(*pNode, rStaticURL, pListener);
			pListener->OnVariableUpdated(varIt->second, rStaticURL);
		}
		return;
	}

	if (m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->AddVariableListener(rVariableURL, pListener);
	}
}

void SBuildingBlocks_IndexVariableService::AddVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener)
{
	const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::const_iterator varIt = m_indexVariables.find(rVariableURL);
	if (varIt != m_indexVariables.end())
	{
		if (IBindingsNode* const pNode = GetOrCreateListenerNode(rVariableURL, false))
		{
			RegisterVariableListener(*pNode, rVariableURL, pListener);
			pListener->OnVariableUpdated(varIt->second, rVariableURL);
		}
		return;
	}

	if (m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->AddVariableListener(rVariableURL, pListener);
	}
}

void SBuildingBlocks_IndexVariableService::RemoveVariableListener(
	const CBindingsURL& rVariableURL,
	IBindingsListener* pListener,
	bool shouldClear)
{
	if (m_indexVariables.find(rVariableURL) != m_indexVariables.end())
	{
		const std::unordered_map<CBindingsURL, IBindingsNode*>::iterator it = m_variableObservers.find(rVariableURL);
		if (it != m_variableObservers.end())
		{
			IBindingsNode* const pNode = it->second;
			if (pNode != nullptr && pNode->RemoveListener(pListener) && !pNode->HasListeners())
			{
				delete pNode;
				m_variableObservers.erase(it);
			}
		}

		if (shouldClear && pListener != nullptr)
		{
			pListener->RemoveVariableNotifier(rVariableURL);
		}
		return;
	}

	if (m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->RemoveVariableListener(rVariableURL, pListener, shouldClear);
	}
}

void SBuildingBlocks_IndexVariableService::RegisterVariableListener(
	IBindingsNode& rVariableNode,
	const CBindingsURL& rVariableURL,
	IBindingsListener* pListener)
{
	if (m_indexVariables.find(rVariableURL) != m_indexVariables.end())
	{
		pListener->AddVariableNotifier(*this, rVariableURL);
		rVariableNode.AddListener(pListener);
		return;
	}

	if (m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->RegisterVariableListener(rVariableNode, rVariableURL, pListener);
	}
}

void SBuildingBlocks_IndexVariableService::PublishVariable(const CBindingsURL& rVariableURL)
{
	if (m_pParentVariableService == nullptr)
	{
		return;
	}

	const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::const_iterator varIt = m_indexVariables.find(rVariableURL);
	if (varIt != m_indexVariables.end())
	{
		if (IBindingsNode* const pNode = FindListenerNode(rVariableURL, false))
		{
			pNode->PublishVariable(varIt->second);
		}
		return;
	}

	m_pParentVariableService->PublishVariable(rVariableURL);
}

void SBuildingBlocks_IndexVariableService::AddPulledVariable(const CBindingsURL& rVariableURL)
{
	if (m_indexVariables.find(rVariableURL) == m_indexVariables.end() && m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->AddPulledVariable(rVariableURL);
	}
}

void SBuildingBlocks_IndexVariableService::RemovePulledVariable(const CBindingsURL& rVariableURL)
{
	if (m_indexVariables.find(rVariableURL) == m_indexVariables.end() && m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->RemovePulledVariable(rVariableURL);
	}
}

const IBindingsVariable* SBuildingBlocks_IndexVariableService::FindVariable(const CBindingsURL& rVariableURL) const
{
	if (const IBindingsVariable* const pVar = FindServiceVariable(rVariableURL))
	{
		return pVar;
	}
	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->FindVariable(rVariableURL) : nullptr;
}

const IBindingsVariable* SBuildingBlocks_IndexVariableService::FindVariable(unsigned int variableID) const
{
	if (const IBindingsVariable* const pVar = FindServiceVariable(variableID))
	{
		return pVar;
	}
	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->FindVariable(variableID) : nullptr;
}

const IBindingsVariable* SBuildingBlocks_IndexVariableService::FindServiceVariable(const CBindingsURL& rVariableURL) const
{
	const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::const_iterator it = m_indexVariables.find(rVariableURL);
	if (it != m_indexVariables.end())
	{
		return &it->second;
	}
	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->FindServiceVariable(rVariableURL) : nullptr;
}

const IBindingsVariable* SBuildingBlocks_IndexVariableService::FindServiceVariable(unsigned int variableID) const
{
	const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::const_iterator it = m_indexVariables.find(CBindingsURL(variableID));
	if (it != m_indexVariables.end())
	{
		return &it->second;
	}
	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->FindServiceVariable(variableID) : nullptr;
}

bool SBuildingBlocks_IndexVariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	const CryStringT<char>& newVariable) const
{
	if (m_pParentVariableService != nullptr)
	{
		return m_pParentVariableService->RequestModifyVariable(rModifierURL, userPtr, newVariable);
	}
	return false;
}

bool SBuildingBlocks_IndexVariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	float newVariable) const
{
	if (m_pParentVariableService != nullptr)
	{
		return m_pParentVariableService->RequestModifyVariable(rModifierURL, userPtr, newVariable);
	}
	return false;
}

bool SBuildingBlocks_IndexVariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	int64 newVariable,
	bool isAbsolute) const
{
	if (m_pParentVariableService != nullptr)
	{
		return m_pParentVariableService->RequestModifyVariable(rModifierURL, userPtr, newVariable, isAbsolute);
	}
	return false;
}

bool SBuildingBlocks_IndexVariableService::RequestModifyVariable(
	const CBindingsURL& rModifierURL,
	IEntityPtr userPtr,
	bool newVariable) const
{
	if (m_pParentVariableService != nullptr)
	{
		return m_pParentVariableService->RequestModifyVariable(rModifierURL, userPtr, newVariable);
	}
	return false;
}

const CBindingsURL& SBuildingBlocks_IndexVariableService::Resolve(const CBindingsURL& rDynamicID) const
{
	if (m_pParentVariableService != nullptr)
	{
		return m_pParentVariableService->Resolve(rDynamicID);
	}
	return rDynamicID;
}

bool SBuildingBlocks_IndexVariableService::CallTrigger(
	const CBindingsURL& rVariableURL,
	IEntityPtr userPtr,
	const char* pParam,
	int __formal) const
{
	if (m_pParentVariableService != nullptr)
	{
		return m_pParentVariableService->CallTrigger(rVariableURL, userPtr, pParam, __formal);
	}
	return false;
}

void SBuildingBlocks_IndexVariableService::DebugGUI_ForEachServiceVariable(
	const CigFunction<void(const IBindingsVariable*)>& cb,
	bool includeAncestors,
	bool includeUnobserved) const
{
	if (includeAncestors && m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->DebugGUI_ForEachServiceVariable(cb, true, includeUnobserved);
	}

	for (const std::pair<const CBindingsURL, SBindingsVariantVariable>& entry : m_indexVariables)
	{
		if (includeUnobserved || m_variableObservers.find(entry.first) != m_variableObservers.end())
		{
			cb(&entry.second);
		}
	}
}

void SBuildingBlocks_IndexVariableService::ResizeIndexedItemMap(uint16 newCount)
{
	CryStackStringT<char, 512> itemPathFormat("[%04llu]");
	itemPathFormat.append("/%s");
	CryStackStringT<char, 512> formattedPath;

	const size_t currentSize = m_indexVariables.size();
	if (static_cast<size_t>(newCount) < currentSize)
	{
		for (uint16 idx = newCount; static_cast<size_t>(idx) < m_indexVariables.size(); ++idx)
		{
			formattedPath.Format(itemPathFormat.c_str(), static_cast<uint64>(idx), "__listindex__");
			const CBindingsURL itemURL(m_namespace, formattedPath.c_str());
			const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::iterator varIt = m_indexVariables.find(itemURL);
			if (varIt != m_indexVariables.end())
			{
				const std::unordered_map<CBindingsURL, IBindingsNode*>::const_iterator obsIt = m_variableObservers.find(itemURL);
				if (obsIt == m_variableObservers.end() || obsIt->second == nullptr || !obsIt->second->HasListeners())
				{
					m_indexVariables.erase(varIt);
				}
			}
		}
	}
	else if (static_cast<size_t>(newCount) > currentSize)
	{
		for (uint16 idx = static_cast<uint16>(currentSize); idx < newCount; ++idx)
		{
			formattedPath.Format(itemPathFormat.c_str(), static_cast<uint64>(idx), "__listindex__");
			const CBindingsURL itemURL(m_namespace, formattedPath.c_str());
			SBindingsVariantVariable varValue;
			varValue.SetValue(static_cast<int64>(idx));
			const std::pair<std::unordered_map<CBindingsURL, SBindingsVariantVariable>::iterator, bool> inserted =
				m_indexVariables.emplace(itemURL, varValue);
			if (inserted.second)
			{
				inserted.first->second.SetURL(itemURL);
			}
		}
	}
}

void SBuildingBlocks_IndexVariableService::ClearIndexedItemMap()
{
	m_indexVariables.clear();
}

void SBuildingBlocks_IndexVariableService::SetNamespace(const CBindingsURL& rNamespace)
{
	m_namespace = rNamespace;
}

SBuildingBlocksIndexEnvironment::SBuildingBlocksIndexEnvironment(
	IBuildingBlocksCanvasEnvironment& rParentEnv,
	const CBindingsURL& rNamespace,
	int layer)
	: SBuildingBlocks_BaseEnvironment(rParentEnv, layer)
	, m_pIndexVariableService(new SBuildingBlocks_IndexVariableService(rParentEnv.GetVariableService(), rNamespace))
{
}

SBuildingBlocksIndexEnvironment::~SBuildingBlocksIndexEnvironment()
{
	delete m_pIndexVariableService;
	m_pIndexVariableService = nullptr;
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetListDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ListSceneNode(*this, rEnvironment, rNamespaceURL);
}

void SBuildingBlocks_WidgetListDef::ClearCloneTarget()
{
	m_target = DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>();
}

void SBuildingBlocks_WidgetListDef::GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const
{
	if (const SBuildingBlocks_WidgetBaseDef* const pTarget = m_target.Get())
	{
		rTargets.push_back(pTarget);
	}
}

const char* SBuildingBlocks_WidgetListDef::Development_GetURLDescriptor(size_t index) const
{
	const DCString* const urls[4] =
	{
		&m_arrayVariable,
		&m_selectedVariable,
		&m_hoverVariable,
		&m_gamepadNavVariable
	};
	if (index < 4)
	{
		return urls[index]->c_str();
	}
	return SBuildingBlocks_WidgetDisplayBaseDef::Development_GetURLDescriptor(index - 4);
}

void CBuildingBlocks_ListSceneNode::StaticInitialize()
{
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(52)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ListSceneNode, m_localArrayVariable), 0uLL, 512u, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(53)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ListSceneNode, m_localSelectedVariable), 0uLL, 1024u, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(54)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ListSceneNode, m_localHoverVariable), 0uLL, 2048u, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(55)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ListSceneNode, m_localGamepadNavVariable), 0uLL, 4096u, 0u, 0u, 0u, 0u);
}

CBuildingBlocks_ListSceneNode::CBuildingBlocks_ListSceneNode(
	const SBuildingBlocks_WidgetListDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localArrayVariable(rDef.m_arrayVariable.c_str())
	, m_localSelectedVariable(rDef.m_selectedVariable.c_str())
	, m_localHoverVariable(rDef.m_hoverVariable.c_str())
	, m_localGamepadNavVariable(rDef.m_gamepadNavVariable.c_str())
	, m_rListDef(&rDef)
{
	m_selectionActivationEvent = rDef.m_selectionActivationEvent;
	ObtainInputEventObject();
	RequestProcessPreparePhase(0x1F00u);
	m_pElementsEnvironment = std::make_unique<SBuildingBlocksIndexEnvironment>(*m_pEnvironment, CBindingsURL(), m_rDef->m_layer);

	if (m_pEnvironment->IsNodeCachingEnabled() && m_rListDef->m_preCacheAmount != 0)
	{
		IBuildingBlocksJobManager& rJobManager = GetEffectiveEnvironment().GetJobManager();
		for (uint16 i = 0; i < m_rListDef->m_preCacheAmount; ++i)
		{
			rJobManager.AddJob(
				*this,
				[this]() -> void
				{
					if (const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rListDef->m_target.Get())
					{
						CBuildingBlocks_SceneNode* pNode = GetEffectiveEnvironment().CreateNode(
							*pTargetDef,
							nullptr,
							CBindingsURL(),
							IBuildingBlocksCanvasEnvironment::eDIF_None);
						if (pNode != nullptr && !m_pElementsEnvironment->AddNodeToCache(pNode))
						{
							CBuildingBlocks_SceneNode::DeleteNode(pNode);
						}
					}
				});
		}
	}

	if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab
		|| m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab)
	{
		if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
			? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
			: nullptr)
		{
			pActionMapMgr->AddExtraActionListener(this, "CBuildingBlocks_ListSceneNode::CBuildingBlocks_ListSceneNode", 's', true, -1);
		}
	}
}

CBuildingBlocks_ListSceneNode::~CBuildingBlocks_ListSceneNode()
{
	if (m_populateJobId != 0)
	{
		GetEffectiveEnvironment().GetJobManager().CancelJob(*this, m_populateJobId);
		m_populateJobId = 0;
	}

	if (m_rListDef != nullptr
		&& (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab
			|| m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab))
	{
		if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
			? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
			: nullptr)
		{
			pActionMapMgr->RemoveExtraActionListener(this);
		}
	}

	ClearElementNodes();
}

void CBuildingBlocks_ListSceneNode::OnPrepareUpdatePreStyle()
{
	if (IsDirty(0x10000uLL)
		&& m_rListDef->m_useVirtualization
		&& !m_elementNodes.empty()
		&& GetScrollPolicyAsEnum() == 1)
	{
		if (CBuildingBlocks_UnidirectionalScrollerPolicy* const pScroller = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
		{
			const uint64 nextVirtualIndex = pScroller->GetVirtualIndex();
			if (m_virtualIndex != nextVirtualIndex)
			{
				uint64 currentIdx = nextVirtualIndex;
				for (CBuildingBlocks_SceneNode* const pNode : m_elementNodes)
				{
					CryStackStringT<char, 512> indexStr;
					indexStr.Format("[%04llu]", static_cast<unsigned long long>(currentIdx));
					const CBindingsURL itemURL(m_arrayURL, indexStr.c_str());
					pNode->DestroyOperations();
					pNode->ChangeNamespace(itemURL);
					pNode->SetElementIndex(static_cast<uint16>(currentIdx), m_selectedIndexURL, m_arrayURL);
					pNode->SetSelected(currentIdx == m_selectedIndex);
					RecursiveCreateBindingsOperations(*pNode, m_selectedIndexURL, m_arrayURL, static_cast<uint16>(currentIdx));
					++currentIdx;
				}
				m_virtualIndex = nextVirtualIndex;
			}
		}
	}

	if (HasProcessPreparePhase(0x1000u))
	{
		UpdateGamepadNavVariable();
	}
	if (HasProcessPreparePhase(0x400u))
	{
		UpdateSelectedVariable();
	}
	if (HasProcessPreparePhase(0x800u))
	{
		UpdateHoverVariable();
	}
	if (HasProcessPreparePhase(0x200u))
	{
		UpdateArrayVariable();
	}

	if (HasProcessPreparePhase(0x1000u))
	{
		IInputEventObject* pParentEventObj = nullptr;
		if (m_gamepadNavURL.IsValid()
			|| static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) != 0xFFFFu)
		{
			pParentEventObj = g_pCIGUI->GetInputFocusManager()->GetRootInputEventObject();
		}
		ObtainInputEventObject()->SetParent(pParentEventObj);
	}

	if (HasProcessPreparePhase(0x2000u))
	{
		Populate();
	}
}

void CBuildingBlocks_ListSceneNode::OnPreUpdate()
{
	if (IsDirty(0x2000uLL) && m_hoverIndexURL.IsValid())
	{
		uint16 nextHoverIndex = static_cast<uint16>(-1);
		for (CBuildingBlocks_SceneNode* const pNode : m_elementNodes)
		{
			if (pNode != nullptr && pNode->HasBoolFlag(1u))
			{
				nextHoverIndex = GetInitialElementIndex(pNode->GetElementIndex());
				break;
			}
		}

		if (m_hoverIndex != nextHoverIndex)
		{
			if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
			{
				pService->RequestModifyVariable(m_hoverIndexURL, GetEffectiveEnvironment().GetHostPtr(), static_cast<int64>(nextHoverIndex), true);
			}
			m_hoverIndex = nextHoverIndex;
			if (GetScrollPolicyAsEnum() == 1)
			{
				if (CBuildingBlocks_UnidirectionalScrollerPolicy* const pScroller = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
				{
					pScroller->ScrollToElementIndex(m_hoverIndex);
				}
			}
		}
	}

	if (m_gamepadNavURL.IsValid() && HasProcessPreparePhase(0x100u))
	{
		if (fabsf(m_analogLeftXAxis) > FLT_EPSILON || fabsf(m_analogLeftYAxis) > FLT_EPSILON)
		{
			Vec3 stickDir(m_analogLeftXAxis, -m_analogLeftYAxis, 0.0f);
			stickDir.Normalize();

			const float outerRadius = (m_calculatedSize.x + m_appliedInnerRadius) - m_postTransformSizeOffset.x;
			const float midRadius = (outerRadius + m_appliedInnerRadius) * 0.5f;
			const float originX = (m_calculatedPosition.x + m_calculatedSize.x) - outerRadius;
			const float originY = m_calculatedSize.y * 0.5f;
			const Vec3 canvasLoc(
				(stickDir.x * midRadius) + originX,
				(stickDir.y * midRadius) + originY,
				stickDir.z * midRadius);

			for (CBuildingBlocks_SceneNode* const pNode : m_elementNodes)
			{
				if (pNode == nullptr)
				{
					continue;
				}
				Vec3 localPos(NAN, NAN, NAN);
				if (pNode->GetCanvasToLocalCoordinates(canvasLoc, localPos)
					&& pNode->CalculateRadialPointOver(localPos, nullptr))
				{
					if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
					{
						pService->RequestModifyVariable(m_gamepadNavURL, GetEffectiveEnvironment().GetHostPtr(), static_cast<int64>(pNode->GetElementIndex()), true);
					}
					break;
				}
			}
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnPostUpdate()
{
	if (IsDirty(0x200uLL) && m_rListDef->m_useVirtualization)
	{
		Populate();
	}
}

void CBuildingBlocks_ListSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL == m_arrayURL)
	{
		if (rVariable.GetURL() != rStaticURL)
		{
			if (rVariable.GetURL() != m_cachedDynamicURL && m_cachedDynamicURL.IsValid())
			{
				ClearElementNodes();
			}
			m_cachedDynamicURL = rVariable.GetURL();
		}

		RequestProcessPreparePhase(0x2000u);
		return;
	}

	if (rStaticURL == m_selectedIndexURL)
	{
		const int64 nextSelected = rVariable.AsInteger();
		if (nextSelected >= 0)
		{
			SetSelectedIndex(static_cast<uint16>(nextSelected));
		}
		return;
	}

	if (rStaticURL == m_hoverIndexURL)
	{
		const int64 nextHovered = rVariable.AsInteger();
		if (nextHovered >= 0)
		{
			SetHoveredIndex(static_cast<uint16>(nextHovered));
		}
		return;
	}

	if (rStaticURL == m_gamepadNavURL)
	{
		const int64 navIdx = rVariable.AsInteger();
		if (m_gamepadNavIndex != navIdx)
		{
			const STag hoverTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
			if (CBuildingBlocks_SceneNode* const pPrevElem = FindElement(static_cast<uint16>(m_gamepadNavIndex)))
			{
				pPrevElem->RemoveTag(hoverTag);
			}
			if (CBuildingBlocks_SceneNode* const pNextElem = FindElement(static_cast<uint16>(navIdx)))
			{
				pNextElem->AddTag(hoverTag);
			}
			m_gamepadNavIndex = navIdx;
		}
	}
}

void CBuildingBlocks_ListSceneNode::Populate()
{
	IBuildingBlocksJobManager& rJobManager = GetEffectiveEnvironment().GetJobManager();
	if (m_populateJobId != 0)
	{
		rJobManager.CancelJob(*this, m_populateJobId);
	}

	m_populateJobId = rJobManager.AddJob(
		*this,
		[this]() -> void
		{
			if (!m_isPopulating)
			{
				IBindingsVariableService* const pService = GetEffectiveEnvironment().GetVariableService();
				if (pService != nullptr)
				{
					if (const IBindingsVariable* const pVar = pService->FindVariable(m_arrayURL))
					{
						CIG_PROFILE_SCOPE_ENTITY("CBuildingBlocks_ListSceneNode.Populate", GetEffectiveEnvironment().GetHostProfileHandle(), "%s", m_rDef->m_name.c_str());
						StartPopulate();
						if (m_rListDef->m_useVirtualization)
						{
							PopulateWithVirtualizationImpl(*pVar);
						}
						else
						{
							PopulateWithoutVirtualizationImpl(*pVar);
						}
						EndPopulate();
					}
				}
			}
			m_populateJobId = 0;
		});
}

uint16 CBuildingBlocks_ListSceneNode::GetInitialElementIndex(uint16 elementIndex) const
{
	if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
	{
		if (pService->FindVariable(m_arrayURL) != nullptr)
		{
			if (m_rListDef != nullptr && m_rListDef->m_useVirtualization)
			{
				return static_cast<uint16>(m_virtualIndex + elementIndex);
			}
			return elementIndex;
		}
	}
	return CBuildingBlocks_SceneNode::GetInitialElementIndex(elementIndex);
}

void CBuildingBlocks_ListSceneNode::StartPopulate()
{
	m_isPopulating = true;
	if (m_selectedNode != nullptr)
	{
		m_selectedNode->SetSelected(false);
		m_selectedNode = nullptr;
	}
}

void CBuildingBlocks_ListSceneNode::EndPopulate()
{
	const uint16 elemCount = static_cast<uint16>(m_elementNodes.size());
	uint16 nextSelected = m_selectedIndex;
	if (m_selectedIndex != static_cast<uint16>(-1) && m_selectedIndex > elemCount)
	{
		nextSelected = (elemCount == 0) ? static_cast<uint16>(-1) : static_cast<uint16>(elemCount - 1);
		m_selectedIndex = nextSelected;
	}
	SetSelectedIndex(nextSelected);
	SetBoolFlag(0x4000u, true);
	RequestProcessPreparePhase(0x40u);
	m_isPopulating = false;
}

void CBuildingBlocks_ListSceneNode::PopulateWithVirtualizationImpl(const IBindingsVariable& variable)
{
	const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rListDef->m_target.Get();
	if (pTargetDef == nullptr)
	{
		return;
	}

	if (variable.GetMemberIndexMethod() != IBindingsVariable::EMemberIndexMethod::Linear)
	{
		CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] %s attempting virtualization with Non-linear container %s", Development_GetAssetName(), m_arrayURL.GetDebugName());
		return;
	}

	if (m_contentSize.x <= 0.0f || m_contentSize.y <= 0.0f)
	{
		CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] %s : %s has an invalid virtual container size", "CBuildingBlocks_ListSceneNode::PopulateWithVirtualizationImpl", GetName());
		return;
	}

	const CBindingsURL containerURL = variable.GetURL();
	uint64 visualElements = 0;
	bool shouldRebuild = m_elementNodes.empty();
	if (!shouldRebuild)
	{
		if (IBuildingBlocksLayoutPolicy* const pLayout = GetLayoutPolicy())
		{
			visualElements = pLayout->CalculateVisualElementCount();
		}

		const uint64 targetCount = (m_realChildCount < visualElements) ? m_realChildCount : visualElements;
		if (targetCount != m_elementNodes.size())
		{
			for (CBuildingBlocks_SceneNode*& rpNode : m_elementNodes)
			{
				m_pEnvironment->DestroyNode(rpNode);
			}
			m_elementNodes.clear();
			shouldRebuild = (visualElements != 0);
		}
	}

	if (!shouldRebuild)
	{
		return;
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		pFlashService->FlushDestroyList();
	}

	if (m_pElementsEnvironment != nullptr && m_pElementsEnvironment->GetIndexVariableService() != nullptr)
	{
		const uint16 indexedCount = (variable.GetMemberIndexMethod() == IBindingsVariable::EMemberIndexMethod::Linear)
			? static_cast<uint16>(variable.AsInteger())
			: static_cast<uint16>(0);
		m_pElementsEnvironment->GetIndexVariableService()->ResizeIndexedItemMap(indexedCount);
	}

	const bool calculateVisualCount = (visualElements == 0);
	uint16 currentIndex = 0;
	m_realChildCount = static_cast<uint64>(variable.AsInteger());
	variable.VisitAddresses(
		[this, pTargetDef, &containerURL, &currentIndex, &visualElements, calculateVisualCount](const CBindingsURL& rAddr) -> void
		{
			if (!calculateVisualCount && static_cast<uint64>(currentIndex) >= visualElements)
			{
				return;
			}
			if (static_cast<uint64>(currentIndex) < m_virtualIndex)
			{
				++currentIndex;
				return;
			}

			CBuildingBlocks_SceneNode* const pSceneNode = m_pElementsEnvironment->CreateNode(
				*pTargetDef,
				this,
				rAddr,
				IBuildingBlocksCanvasEnvironment::eDIF_None);
			if (pSceneNode == nullptr)
			{
				CRY_ASSERT(false);
				return;
			}

			RecursiveCreateBindingsOperations(*pSceneNode, m_selectedIndexURL, containerURL, currentIndex);
			m_elementNodes.push_back(pSceneNode);
			if (calculateVisualCount)
			{
				if (IBuildingBlocksLayoutPolicy* const pLayout = GetLayoutPolicy())
				{
					visualElements = pLayout->CalculateVisualElementCount();
				}
			}
			++currentIndex;
		});
}

void CBuildingBlocks_ListSceneNode::PopulateWithoutVirtualizationImpl(const IBindingsVariable& variable)
{
	const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rListDef->m_target.Get();
	if (pTargetDef == nullptr)
	{
		return;
	}

	const uint16 newCount = static_cast<uint16>(variable.AsInteger());
	if (newCount == 0)
	{
		m_selectedIndex = static_cast<uint16>(-1);
		ClearElementNodes();
		return;
	}

	std::unordered_map<CBindingsURL, CBuildingBlocks_SceneNode*> nodeMap;
	nodeMap.reserve(m_elementNodes.size());
	for (CBuildingBlocks_SceneNode* const pSceneNode : m_elementNodes)
	{
		if (pSceneNode != nullptr)
		{
			pSceneNode->SetElementIndex(0xFFFFu, CBindingsURL(), CBindingsURL());
			nodeMap.try_emplace(pSceneNode->GetNamespace(), pSceneNode);
		}
		else
		{
			CRY_ASSERT(pSceneNode);
		}
	}

	if (newCount > m_elementNodes.size())
	{
		m_elementNodes.reserve(newCount);
	}

	uint16 currentIndex = 0;
	const CBindingsURL containerURL = variable.GetURL().IsValid()
		? variable.GetURL()
		: CBindingsURL(m_namespaceURL, GetField(EBuildingBlocksStringField::VariableInput0).c_str());

	if (m_pElementsEnvironment != nullptr && m_pElementsEnvironment->GetIndexVariableService() != nullptr)
	{
		const uint16 indexedCount = (variable.GetMemberIndexMethod() == IBindingsVariable::EMemberIndexMethod::Linear)
			? newCount
			: static_cast<uint16>(0);
		m_pElementsEnvironment->GetIndexVariableService()->ResizeIndexedItemMap(indexedCount);
	}

	variable.VisitAddresses(
		[this, pTargetDef, &containerURL, &nodeMap, &currentIndex](const CBindingsURL& rAddr) -> void
		{
			const std::unordered_map<CBindingsURL, CBuildingBlocks_SceneNode*>::iterator foundIt = nodeMap.find(rAddr);
			if (foundIt != nodeMap.end())
			{
				CBuildingBlocks_SceneNode* const pExisting = foundIt->second;
				nodeMap.erase(foundIt);
				pExisting->SetElementIndex(currentIndex, m_selectedIndexURL, containerURL);
				RecursiveCreateBindingsOperations(*pExisting, m_selectedIndexURL, containerURL, currentIndex);
				++currentIndex;
				return;
			}

			CBuildingBlocks_SceneNode* const pSceneNode = m_pElementsEnvironment->CreateNode(
				*pTargetDef,
				this,
				rAddr,
				IBuildingBlocksCanvasEnvironment::eDIF_None);
			CRY_ASSERT(pSceneNode);
			if (pSceneNode != nullptr)
			{
				pSceneNode->SetElementIndex(currentIndex, m_selectedIndexURL, containerURL);
				RecursiveCreateBindingsOperations(*pSceneNode, m_selectedIndexURL, containerURL, currentIndex);
				m_elementNodes.push_back(pSceneNode);
				++currentIndex;
			}
		});

	CRY_ASSERT(currentIndex == newCount);
	m_realChildCount = newCount;

	std::vector<CBuildingBlocks_SceneNode*> newElements(newCount, nullptr);
	for (CBuildingBlocks_SceneNode* pSceneNode : m_elementNodes)
	{
		CRY_ASSERT(pSceneNode);
		if (pSceneNode != nullptr)
		{
			const uint16 index = pSceneNode->GetElementIndex();
			if (index == 0xFFFFu)
			{
				if (!m_pElementsEnvironment->AddNodeToCache(pSceneNode) && pSceneNode != nullptr)
				{
					pSceneNode->DeleteResources();
					pSceneNode->SetParent(nullptr);
					delete pSceneNode;
				}
			}
			else
			{
				CRY_ASSERT(index < newCount);
				newElements[index] = pSceneNode;
			}
		}
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		pFlashService->FlushDestroyList();
	}

	m_elementNodes = std::move(newElements);

	if (m_selectedIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			const IBindingsVariable* const pSelectedVar = pService->FindVariable(m_selectedIndexURL);
			const uint16 selectedIdx = (pSelectedVar != nullptr) ? static_cast<uint16>(pSelectedVar->AsInteger()) : static_cast<uint16>(0);
			SetSelectedIndex(selectedIdx);
		}
	}
}

void CBuildingBlocks_ListSceneNode::ClearElementNodes()
{
	if (!m_elementNodes.empty())
	{
		for (CBuildingBlocks_SceneNode*& rpNode : m_elementNodes)
		{
			m_pEnvironment->DestroyNode(rpNode);
		}
		m_elementNodes.clear();
	}

	if (m_pElementsEnvironment != nullptr && m_pElementsEnvironment->GetIndexVariableService() != nullptr)
	{
		m_pElementsEnvironment->GetIndexVariableService()->ClearIndexedItemMap();
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		pFlashService->FlushDestroyList();
	}

	m_selectedNode = nullptr;
	m_realChildCount = 0;
}

void CBuildingBlocks_ListSceneNode::OnPreCullChildrenNodes()
{
	m_elementNodes.clear();
	if (m_selectedNode != nullptr)
	{
		m_selectedNode->SetSelected(false);
		m_selectedNode = nullptr;
	}

	if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab
		|| m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab)
	{
		if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
			? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
			: nullptr)
		{
			pActionMapMgr->RemoveExtraActionListener(this);
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnUncullChildrenNodes()
{
	if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab
		|| m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab)
	{
		if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
			? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
			: nullptr)
		{
			pActionMapMgr->AddExtraActionListener(this, "CBuildingBlocks_ListSceneNode::OnUncullChildrenNodes", 's', true, -1);
		}
	}
	Populate();
}

bool CBuildingBlocks_ListSceneNode::GetIsNavigable() const
{
	if (!m_elementNodes.empty() && !GetField(EBuildingBlocksBooleanField::Disabled))
	{
		return true;
	}
	return CBuildingBlocks_SceneNode::GetIsNavigable();
}

bool CBuildingBlocks_ListSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	if (!GetIsNavigable())
	{
		return false;
	}

	bool found = false;
	for (CBuildingBlocks_SceneNode* const pNode : m_elementNodes)
	{
		if (pNode != nullptr && pNode->GetNavigableElements(rOUT_elements))
		{
			found = true;
		}
	}
	return found || CBuildingBlocks_SceneNode::GetNavigableElements(rOUT_elements);
}

void CBuildingBlocks_ListSceneNode::SetSelectedIndex(uint16 index, IEntityPtr userPtr)
{
	m_selectedIndex = index;
	if (index == static_cast<uint16>(-1))
	{
		if (m_selectedNode != nullptr)
		{
			m_selectedNode->SetSelected(false);
			m_selectedNode = nullptr;
		}
	}
	else if (static_cast<size_t>(index) < m_elementNodes.size())
	{
		if (GetScrollPolicyAsEnum() == 1)
		{
			if (CBuildingBlocks_UnidirectionalScrollerPolicy* const pScroller = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
			{
				pScroller->ScrollToElementIndex(m_selectedIndex);
			}
		}

		if (m_selectedNode != nullptr)
		{
			m_selectedNode->SetSelected(false);
		}

		CBuildingBlocks_SceneNode* const pElem = FindElement(index);
		if (pElem != nullptr)
		{
			m_selectedNode = pElem;
			pElem->SetSelected(true);
		}
	}
}

void CBuildingBlocks_ListSceneNode::SetHoveredIndex(uint16 index, IEntityPtr userPtr)
{
	const STag navigationTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
	for (CBuildingBlocks_SceneNode* const pSceneNode : m_elementNodes)
	{
		if (pSceneNode != nullptr)
		{
			if (pSceneNode->GetElementIndex() == m_hoverIndex)
			{
				pSceneNode->RemoveTag(navigationTag);
				break;
			}
		}
		else
		{
			CRY_ASSERT(pSceneNode);
		}
	}

	for (CBuildingBlocks_SceneNode* const pSceneNode : m_elementNodes)
	{
		if (pSceneNode != nullptr)
		{
			if (pSceneNode->GetElementIndex() == index)
			{
				pSceneNode->AddTag(navigationTag);
				break;
			}
		}
		else
		{
			CRY_ASSERT(pSceneNode);
		}
	}

	m_hoverIndex = index;
	if (GetScrollPolicyAsEnum() == 1)
	{
		if (CBuildingBlocks_UnidirectionalScrollerPolicy* const pScroller = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
		{
			pScroller->ScrollToElementIndex(index);
		}
	}
}

CBuildingBlocks_SceneNode* CBuildingBlocks_ListSceneNode::FindElement(uint16 index) const
{
	const uint16 initialIndex = GetInitialElementIndex(0);
	if (index < initialIndex)
	{
		return nullptr;
	}

	const size_t localIdx = static_cast<size_t>(index - initialIndex);
	if (localIdx >= m_elementNodes.size())
	{
		return nullptr;
	}

	CBuildingBlocks_SceneNode* const pSceneNode = m_elementNodes[localIdx];
	CRY_ASSERT(pSceneNode);
	return pSceneNode;
}

void CBuildingBlocks_ListSceneNode::UpdateArrayVariable()
{
	const CryStringT<char>& rField = GetField(static_cast<EBuildingBlocksStringField::Enum>(52));
	if (m_arrayURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			pService->RemoveVariableListener(m_arrayURL, this, true);
		}
		m_arrayURL = CBindingsURL();
	}

	ClearElementNodes();
	m_arrayURL.Clear();

	if (!rField.empty())
	{
		if (IBindingsVariableService* const pService = GetEffectiveEnvironment().GetVariableService())
		{
			const CBindingsDynamicURL dynamicURL(m_namespaceURL, rField.c_str());
			m_arrayURL = dynamicURL.GetStaticURL();
			CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), !(HasVariableNotifier(m_arrayURL)), "[BuildingBlocks] URL '%s' already watched", m_arrayURL.GetDebugName());
			pService->AddVariableListener(dynamicURL, this);
		}
	}
}

void CBuildingBlocks_ListSceneNode::UpdateSelectedVariable()
{
	const CryStringT<char>& rField = GetField(static_cast<EBuildingBlocksStringField::Enum>(53));
	if (m_selectedIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			pService->RemoveVariableListener(m_selectedIndexURL, this, true);
		}
		m_selectedIndexURL = CBindingsURL();
	}

	if (!rField.empty())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			const CBindingsDynamicURL dynamicURL(m_namespaceURL, rField.c_str());
			m_selectedIndexURL = dynamicURL.GetStaticURL();
			CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), !(HasVariableNotifier(m_selectedIndexURL)), "[BuildingBlocks] URL '%s' already watched", m_selectedIndexURL.GetDebugName());
			pService->AddVariableListener(dynamicURL, this);
		}
	}
}

void CBuildingBlocks_ListSceneNode::UpdateHoverVariable()
{
	const CryStringT<char>& rField = GetField(static_cast<EBuildingBlocksStringField::Enum>(54));
	if (m_hoverIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			pService->RemoveVariableListener(m_hoverIndexURL, this, true);
		}
		m_hoverIndexURL = CBindingsURL();
	}

	if (!rField.empty())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			m_hoverIndexURL = GetValidatedElementVariable(*pService, rField);
			if (m_hoverIndexURL.IsValid())
			{
				CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), !(HasVariableNotifier(m_hoverIndexURL)), "[BuildingBlocks] URL '%s' already watched", m_hoverIndexURL.GetDebugName());
				pService->AddVariableListener(m_hoverIndexURL, this);
			}
		}
	}
}

void CBuildingBlocks_ListSceneNode::UpdateGamepadNavVariable()
{
	const CryStringT<char>& rField = GetField(static_cast<EBuildingBlocksStringField::Enum>(55));
	if (m_gamepadNavURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			pService->RemoveVariableListener(m_gamepadNavURL, this, true);
		}
		m_gamepadNavURL = CBindingsURL();
	}

	if (!rField.empty())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			const CBindingsDynamicURL dynamicURL(m_namespaceURL, rField.c_str());
			m_gamepadNavURL = dynamicURL.GetStaticURL();
			CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), !(HasVariableNotifier(m_gamepadNavURL)), "[BuildingBlocks] URL '%s' already watched", m_gamepadNavURL.GetDebugName());
			pService->AddVariableListener(dynamicURL, this);
		}
	}
}

CBindingsURL CBuildingBlocks_ListSceneNode::GetValidatedElementVariable(
	IBindingsVariableService& rVariableService,
	const CryStringT<char>& rUrlStr) const
{
	if (rUrlStr.empty())
	{
		return CBindingsURL();
	}

	const CBindingsURL resolvedURL = Bindings_CreateRelativePathURL(m_namespaceURL, rUrlStr.c_str());
	if (!resolvedURL.IsValid())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] Invalid Url");
		return CBindingsURL();
	}

	const IBindingsVariable* const pVar = rVariableService.FindVariable(resolvedURL);
	if (pVar == nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"List '$$' requested variable '$$' which doesn't exist");
		return CBindingsURL();
	}

	if (pVar->GetType() != IBindingsVariable::eVT_Integer)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] List '%s' requested element variable '%s' which isn't an Integer",
			GetName(),
			rUrlStr.c_str());
		return CBindingsURL();
	}

	return resolvedURL;
}

void CBuildingBlocks_ListSceneNode::OnSetFocused(bool bFocused)
{
	g_pCIGUI->GetInputFocusManager()->SetDpadNavigationEnabled(!bFocused, GetName());
}

void CBuildingBlocks_ListSceneNode::OnAction(EGameActions::Enum actionId, int activationMode, float value)
{
	int64 delta = 0;
	if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab)
	{
		if (actionId == static_cast<EGameActions::Enum>(923))
		{
			delta = 1;
		}
		else if (actionId == static_cast<EGameActions::Enum>(924))
		{
			delta = -1;
		}
		else
		{
			return;
		}
	}
	else if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab)
	{
		if (actionId == static_cast<EGameActions::Enum>(925))
		{
			delta = 1;
		}
		else if (actionId == static_cast<EGameActions::Enum>(926))
		{
			delta = -1;
		}
		else
		{
			return;
		}
	}
	else
	{
		return;
	}

	if (!m_selectedIndexURL.IsValid())
	{
		const int maxIdx = static_cast<int>(m_elementNodes.size()) - 1;
		const int nextIdx = static_cast<int>(delta) + static_cast<int>(m_selectedIndex);
		if (nextIdx >= 0)
		{
			SetSelectedIndex(static_cast<uint16>(nextIdx < maxIdx ? nextIdx : maxIdx));
		}
		else
		{
			SetSelectedIndex(0);
		}
		return;
	}

	if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
	{
		if (m_elementNodes.size() > 1)
		{
			pService->RequestModifyVariable(m_selectedIndexURL, GetEffectiveEnvironment().GetUserPtr(), delta, false);
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (!HasBoolFlag(0x200u))
	{
		return;
	}

	int delta = 0;
	switch (actionId)
	{
	case EGameActions::ui_left:
	case EGameActions::ui_up:
		delta = -1;
		break;
	case EGameActions::ui_right:
	case EGameActions::ui_down:
		delta = 1;
		break;
	case EGameActions::ui_select:
		if (m_rListDef->m_selectOnHighlight)
		{
			if (m_selectedNode != nullptr)
			{
				m_selectedNode->FakeLeftClick(gEnv->pGame->GetClientActor(), true);
			}
		}
		else if (m_pEnvironment->GetVariableService() != nullptr)
		{
			if (m_hoverIndex != static_cast<uint16>(-1) && static_cast<size_t>(m_hoverIndex) < m_elementNodes.size())
			{
				if (CBuildingBlocks_SceneNode* const pNode = FindElement(m_hoverIndex))
				{
					pNode->FakeLeftClick(gEnv->pGame->GetClientActor(), true);
				}
			}
		}
		return;
	default:
		return;
	}

	if (m_elementNodes.empty())
	{
		return;
	}

	IBindingsVariableService* const pService = m_pEnvironment->GetVariableService();
	if (pService == nullptr)
	{
		return;
	}

	const bool bSelectOnHighlight = m_rListDef->m_selectOnHighlight;
	const uint16 currentIdx = bSelectOnHighlight ? m_selectedIndex : m_hoverIndex;
	const int elemCount = static_cast<int>(m_elementNodes.size());
	int nextIdx = 0;
	if (static_cast<int>(currentIdx) <= elemCount)
	{
		nextIdx = delta + static_cast<int>(currentIdx);
	}

	if (nextIdx >= 0 && nextIdx < elemCount)
	{
		if (bSelectOnHighlight)
		{
			if (m_selectedIndexURL.IsValid())
			{
				pService->RequestModifyVariable(m_selectedIndexURL, m_pEnvironment->GetUserPtr(), static_cast<int64>(nextIdx), true);
			}
			else
			{
				SetSelectedIndex(static_cast<uint16>(nextIdx));
			}
		}
		else
		{
			if (m_hoverIndexURL.IsValid())
			{
				pService->RequestModifyVariable(m_hoverIndexURL, m_pEnvironment->GetUserPtr(), static_cast<int64>(nextIdx), true);
			}
			else
			{
				SetHoveredIndex(static_cast<uint16>(nextIdx));
			}
		}
		return;
	}

	g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
}

void CBuildingBlocks_ListSceneNode::OnAnalogChange(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
{
	if (GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) > 0.0f)
	{
		if (rKeyEvent.keyId == eKI_XI_ThumbLX)
		{
			m_analogLeftXAxis = rKeyEvent.value;
		}
		else if (rKeyEvent.keyId == eKI_XI_ThumbLY)
		{
			m_analogLeftYAxis = rKeyEvent.value;
		}
		else
		{
			return;
		}
		RequestProcessPreparePhase(0x100u);
	}
}

void CBuildingBlocks_ListSceneNode::OnMouseWheel(float wheelDelta, IEntityPtr userPtr)
{
	if (GetScrollPolicyAsEnum() == 1)
	{
		if (CBuildingBlocks_UnidirectionalScrollerPolicy* const pScroller = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
		{
			IBuildingBlocksScrollPolicy& rScrollPolicy = *pScroller;
			if (rScrollPolicy.GetMouseWheelSelection() && !rScrollPolicy.IsThrottled())
			{
				if (!m_selectedIndexURL.IsValid())
				{
					uint16 nextIdx = m_selectedIndex;
					if (nextIdx == static_cast<uint16>(-1))
					{
						nextIdx = 0;
						m_selectedIndex = 0;
					}
					SetSelectedIndex(static_cast<uint16>(nextIdx + 1));
				}
				else if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
				{
					if (m_elementNodes.size() > 1)
					{
						if (const IBindingsVariable* const pVar = pService->FindVariable(m_selectedIndexURL))
						{
							const int64 currentIdx = pVar->AsInteger();
							const int64 maxIdx = static_cast<int64>(m_elementNodes.size()) - 1;
							const int64 step = (wheelDelta > 0.0f) ? 1 : -1;
							const int64 nextIdx = currentIdx + step;
							int64 clampedIdx = 0;
							if (nextIdx >= 0)
							{
								clampedIdx = (nextIdx < maxIdx) ? nextIdx : maxIdx;
							}
							pService->RequestModifyVariable(m_selectedIndexURL, userPtr, clampedIdx, true);
						}
					}
				}
				rScrollPolicy.SetThrottleTime();
			}
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	UpdateGamepadNavVariable();
	UpdateSelectedVariable();
	UpdateHoverVariable();
	UpdateArrayVariable();
}

void CBuildingBlocks_ListSceneNode::OnClearNamespace()
{
	CBuildingBlocks_SceneNode::OnClearNamespace();
}

size_t CBuildingBlocks_ListSceneNode::GetVirtualChildCount() const
{
	return (m_realChildCount > m_elementNodes.size())
		? (m_realChildCount - m_elementNodes.size())
		: 0uLL;
}

void CBuildingBlocks_ListSceneNode::OnRevived()
{
	RequestProcessPreparePhase(0x1F00u);
	if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab
		|| m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab)
	{
		if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
			? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
			: nullptr)
		{
			pActionMapMgr->AddExtraActionListener(this, "CBuildingBlocks_ListSceneNode::OnRevived", 's', true, -1);
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnKilled()
{
	if (m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::PrimaryTab
		|| m_rListDef->m_listNavigationType == EBuildingBlocks_ListNavigationType::SecondaryTab)
	{
		if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
			? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
			: nullptr)
		{
			pActionMapMgr->RemoveExtraActionListener(this);
		}
	}
}
