#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ListSceneNode.h"

#include "BindingsDynamicURL.h"
#include "BindingsNodeBase.h"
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

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:178;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:179;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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
	if (!rVariableURL.IsValid())
	{
		cigHandleDataAssertDynamicMessageImpl(
			nullptr,
			static_cast<EDevTeam>(34),
			"rVariableURL.IsValid();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:126;[Bindings] %s : Attempting to create an invalid dynamic Node on IndexVariableService",
			"SBuildingBlocks_IndexVariableService::FindListenerNode");
		return nullptr;
	}

	const std::unordered_map<CBindingsURL, IBindingsNode*>::const_iterator it = m_variableObservers.find(rVariableURL);
	if (it != m_variableObservers.end())
	{
		return it->second;
	}

	return (m_pParentVariableService != nullptr) ? m_pParentVariableService->FindListenerNode(rVariableURL, isTimestamp) : nullptr;
}

IBindingsNode* SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode(const CBindingsDynamicURL& rDynamicURL, bool isTimestamp)
{
	const CBindingsURL& rVariableURL = rDynamicURL.GetStaticURL();
	if (!rVariableURL.IsValid())
	{
		cigHandleDataAssertDynamicMessageImpl(
			nullptr,
			static_cast<EDevTeam>(34),
			"rVariableURL.IsValid();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:145;[Bindings] %s : Attempting to create an invalid dynamic Node on IndexVariableService",
			"SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode");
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
		cigHandleDataAssertDynamicMessageImpl(
			nullptr,
			static_cast<EDevTeam>(34),
			"staticURL.IsValid();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:168;[Bindings] %s : Attempting to create an invalid dynamic Node on IndexVariableService",
			"SBuildingBlocks_IndexVariableService::GetOrCreateListenerNode");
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
			pListener->AddVariableNotifier(*this, rStaticURL);
			pNode->AddListener(pListener);
		}
		if (pListener != nullptr)
		{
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
			pListener->AddVariableNotifier(*this, rVariableURL);
			pNode->AddListener(pListener);
		}
		if (pListener != nullptr)
		{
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
	const std::unordered_map<CBindingsURL, SBindingsVariantVariable>::const_iterator varIt = m_indexVariables.find(rVariableURL);
	if (varIt != m_indexVariables.end())
	{
		const std::unordered_map<CBindingsURL, IBindingsNode*>::const_iterator obsIt = m_variableObservers.find(rVariableURL);
		if (obsIt != m_variableObservers.end() && obsIt->second != nullptr)
		{
			obsIt->second->PublishVariable(varIt->second);
		}
		return;
	}

	if (m_pParentVariableService != nullptr)
	{
		m_pParentVariableService->PublishVariable(rVariableURL);
	}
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

void SBuildingBlocks_IndexVariableService::ResizeIndexedItemMap(uint64 size)
{
	for (uint64 i = 0; i < size; ++i)
	{
		CryStackStringT<char, 64> itemName;
		itemName.Format("[%04llu]", static_cast<unsigned long long>(i));

		CryStackStringT<char, 128> indexPath;
		indexPath.Format("%s/%s", itemName.c_str(), "__listindex__");

		const CBindingsURL itemNamespace(m_namespace, itemName.c_str());
		const CBindingsURL listIndexURL(itemNamespace, "__listindex__");
		SBindingsVariantVariable& rVar = m_indexVariables[listIndexURL];
		rVar.SetURL(listIndexURL);
		rVar.SetValue(static_cast<int64>(i));
		PublishVariable(listIndexURL);
	}
}

void SBuildingBlocks_IndexVariableService::SetNamespace(const CBindingsURL& rNamespace)
{
	m_namespace = rNamespace;
}

SBuildingBlocksIndexEnvironment::SBuildingBlocksIndexEnvironment(
	IBuildingBlocksCanvasEnvironment& rParentEnv,
	const CBindingsURL& rNamespace)
	: SBuildingBlocks_BaseEnvironment(rParentEnv)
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
	m_pElementsEnvironment = std::make_unique<SBuildingBlocksIndexEnvironment>(GetEffectiveEnvironment(), rNamespaceURL);

	if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
		? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
		: nullptr)
	{
		pActionMapMgr->AddExtraActionListener(this, "PrimaryTab");
		pActionMapMgr->AddExtraActionListener(this, "SecondaryTab");
	}
}

CBuildingBlocks_ListSceneNode::~CBuildingBlocks_ListSceneNode()
{
	if (m_populateJobId != 0)
	{
		GetEffectiveEnvironment().GetJobManager().CancelJob(*this, m_populateJobId);
		m_populateJobId = 0;
	}

	if (IActionMapManager* const pActionMapMgr = (gEnv && gEnv->pGame && gEnv->pGame->GetIGameFramework())
		? gEnv->pGame->GetIGameFramework()->GetIActionMapManager()
		: nullptr)
	{
		pActionMapMgr->RemoveExtraActionListener(this, "PrimaryTab");
		pActionMapMgr->RemoveExtraActionListener(this, "SecondaryTab");
	}

	ClearElementNodes();
}

void CBuildingBlocks_ListSceneNode::OnPrepareUpdatePreStyle()
{
	CBuildingBlocks_SceneNode::OnPrepareUpdatePreStyle();

	if (HasProcessPreparePhase(512u))
	{
		UpdateArrayVariable();
	}
	if (HasProcessPreparePhase(1024u))
	{
		UpdateSelectedVariable();
	}
	if (HasProcessPreparePhase(2048u))
	{
		UpdateHoverVariable();
	}
	if (HasProcessPreparePhase(4096u))
	{
		UpdateGamepadNavVariable();
	}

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
}

void CBuildingBlocks_ListSceneNode::OnPreUpdate()
{
	CBuildingBlocks_SceneNode::OnPreUpdate();

	if (IsDirty(0x2000uLL) && m_hoverIndexURL.IsValid())
	{
		uint16 nextHoverIndex = static_cast<uint16>(-1);
		for (CBuildingBlocks_SceneNode* const pNode : m_elementNodes)
		{
			if (pNode != nullptr && pNode->HasBoolFlag(1u))
			{
				nextHoverIndex = GetInitialElementIndex() + pNode->GetElementIndex();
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
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnPostUpdate()
{
	CBuildingBlocks_SceneNode::OnPostUpdate();

	if (IsDirty(0x200uLL) && m_rListDef->m_useVirtualization)
	{
		Populate();
	}
}

void CBuildingBlocks_ListSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	CBuildingBlocks_SceneNode::OnVariableUpdatedImpl(rVariable, rStaticURL);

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
			if (m_gamepadNavIndex >= 0)
			{
				if (CBuildingBlocks_SceneNode* const pPrevElem = FindElement(static_cast<uint16>(m_gamepadNavIndex)))
				{
					pPrevElem->RemoveTag(hoverTag);
				}
			}
			m_gamepadNavIndex = navIdx;
			if (m_gamepadNavIndex >= 0)
			{
				if (CBuildingBlocks_SceneNode* const pNextElem = FindElement(static_cast<uint16>(m_gamepadNavIndex)))
				{
					pNextElem->AddTag(hoverTag);
				}
			}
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

uint16 CBuildingBlocks_ListSceneNode::GetInitialElementIndex() const
{
	return static_cast<uint16>(m_virtualIndex);
}

void CBuildingBlocks_ListSceneNode::StartPopulate()
{
	m_isPopulating = true;
	if (m_selectedNode != nullptr)
	{
		const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
		m_selectedNode->UpdateBooleanField(
			static_cast<EBuildingBlocksBooleanField::Enum>(0),
			false);
		m_selectedNode->DebugGUI_ApplyFieldModificationReason(0x43u, 1);
		m_selectedNode->RemoveTag(selectedTag);
		m_selectedNode->OnSetSelected(false);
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
	SetDirty(0x40uLL);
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
		cigHandleDataAssertDynamicMessageImpl(
			Development_GetAssetName(),
			static_cast<EDevTeam>(34),
			"variable.GetMemberIndexMethod() == IBindingsVariable::EMemberIndexMethod::Linear;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:823;[BuildingBlocks] %s attempting virtualization with Non-linear container %s",
			Development_GetAssetName(),
			m_arrayURL.GetDebugName());
		return;
	}

	const uint64 totalCount = variable.GetArraySize();
	m_realChildCount = totalCount;

	IBuildingBlocksLayoutPolicy* const pLayout = GetLayoutPolicy();
	if (pLayout == nullptr)
	{
		cigHandleDataAssertDynamicMessageImpl(
			Development_GetAssetName(),
			static_cast<EDevTeam>(34),
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:828;[BuildingBlocks] %s : %s has an invalid virtual container size",
			"CBuildingBlocks_ListSceneNode::PopulateWithVirtualizationImpl",
			m_arrayURL.GetDebugName());
		return;
	}

	const uint64 initialIndex = m_virtualIndex;
	const uint64 maxVisible = (m_rListDef->m_preCacheAmount > 0)
		? static_cast<uint64>(m_rListDef->m_preCacheAmount)
		: totalCount;
	const uint64 desiredCount = (totalCount > initialIndex)
		? std::min<uint64>(totalCount - initialIndex, maxVisible)
		: 0uLL;

	if (m_pElementsEnvironment != nullptr && m_pElementsEnvironment->GetIndexVariableService() != nullptr)
	{
		m_pElementsEnvironment->GetIndexVariableService()->ResizeIndexedItemMap(desiredCount);
	}

	while (m_elementNodes.size() > desiredCount)
	{
		CBuildingBlocks_SceneNode* pBack = m_elementNodes.back();
		m_elementNodes.pop_back();
		if (pBack != nullptr)
		{
			GetEffectiveEnvironment().DestroyNode(pBack);
		}
	}

	while (m_elementNodes.size() < desiredCount)
	{
		const uint16 elementIdx = static_cast<uint16>(initialIndex + m_elementNodes.size());
		CryStackStringT<char, 64> indexStr;
		indexStr.Format("[%04llu]", static_cast<unsigned long long>(elementIdx));
		const CBindingsURL itemURL(m_arrayURL, indexStr.c_str());

		CBuildingBlocks_SceneNode* const pSceneNode = GetEffectiveEnvironment().CreateNode(
			*pTargetDef,
			this,
			itemURL,
			IBuildingBlocksCanvasEnvironment::eDIF_None);
		if (pSceneNode == nullptr)
		{
			cigHandleDataAssertStaticMessage(
				"pSceneNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:935;");
			break;
		}

		RecursiveCreateBindingsOperations(*pSceneNode, m_selectedIndexURL, m_arrayURL, elementIdx);
		m_elementNodes.push_back(pSceneNode);
	}
}

void CBuildingBlocks_ListSceneNode::PopulateWithoutVirtualizationImpl(const IBindingsVariable& variable)
{
	const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rListDef->m_target.Get();
	if (pTargetDef == nullptr)
	{
		return;
	}

	std::vector<CBindingsURL> addresses;
	variable.VisitAddresses(
		[&addresses](const CBindingsURL& rAddr) -> void
		{
			addresses.push_back(rAddr);
		});

	const size_t newCount = addresses.size();
	m_realChildCount = newCount;

	if (m_pElementsEnvironment != nullptr && m_pElementsEnvironment->GetIndexVariableService() != nullptr)
	{
		m_pElementsEnvironment->GetIndexVariableService()->ResizeIndexedItemMap(newCount);
	}

	while (m_elementNodes.size() > newCount)
	{
		CBuildingBlocks_SceneNode* pBack = m_elementNodes.back();
		m_elementNodes.pop_back();
		if (pBack != nullptr)
		{
			GetEffectiveEnvironment().DestroyNode(pBack);
		}
	}

	size_t currentIndex = m_elementNodes.size();
	while (currentIndex < newCount)
	{
		CBuildingBlocks_SceneNode* const pSceneNode = GetEffectiveEnvironment().CreateNode(
			*pTargetDef,
			this,
			addresses[currentIndex],
			IBuildingBlocksCanvasEnvironment::eDIF_None);
		if (pSceneNode == nullptr)
		{
			cigHandleDataAssertStaticMessage(
				"pSceneNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:988;");
			break;
		}
		m_elementNodes.push_back(pSceneNode);
		++currentIndex;
	}

	if (currentIndex != newCount)
	{
		cigHandleDataAssertStaticMessage(
			"currentIndex == newCount;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:981;");
	}

	for (size_t index = 0; index < m_elementNodes.size(); ++index)
	{
		if (index >= newCount)
		{
			cigHandleDataAssertStaticMessage(
				"index < newCount;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:995;");
			break;
		}
		if (CBuildingBlocks_SceneNode* const pNode = m_elementNodes[index])
		{
			RecursiveCreateBindingsOperations(*pNode, m_selectedIndexURL, m_arrayURL, static_cast<uint16>(index));
		}
	}
}

void CBuildingBlocks_ListSceneNode::ClearElementNodes()
{
	IBuildingBlocksCanvasEnvironment& rEnv = GetEffectiveEnvironment();
	for (CBuildingBlocks_SceneNode*& rpNode : m_elementNodes)
	{
		if (rpNode != nullptr)
		{
			rEnv.DestroyNode(rpNode);
		}
	}
	m_elementNodes.clear();
	rEnv.FlushDestroyList();
	m_selectedNode = nullptr;
	m_realChildCount = 0;
}

void CBuildingBlocks_ListSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnPreCullChildrenNodes();
	ClearElementNodes();
}

void CBuildingBlocks_ListSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnUncullChildrenNodes();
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
	if (m_selectedIndex == index)
	{
		return;
	}

	const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
	if (m_selectedNode != nullptr)
	{
		m_selectedNode->RemoveTag(selectedTag);
		m_selectedNode->OnSetSelected(false);
		m_selectedNode = nullptr;
	}

	m_selectedIndex = index;
	if (m_selectedIndex != static_cast<uint16>(-1))
	{
		if (CBuildingBlocks_SceneNode* const pElem = FindElement(m_selectedIndex))
		{
			pElem->AddTag(selectedTag);
			pElem->OnSetSelected(true);
			m_selectedNode = pElem;
		}
	}

	if (m_selectedIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			pService->RequestModifyVariable(m_selectedIndexURL, userPtr, static_cast<int64>(m_selectedIndex), true);
		}
	}
}

void CBuildingBlocks_ListSceneNode::SetHoveredIndex(uint16 index, IEntityPtr userPtr)
{
	if (m_hoverIndex == index)
	{
		return;
	}

	const STag hoverTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
	if (m_hoverIndex != static_cast<uint16>(-1))
	{
		if (CBuildingBlocks_SceneNode* const pPrevElem = FindElement(m_hoverIndex))
		{
			pPrevElem->RemoveTag(hoverTag);
		}
	}

	m_hoverIndex = index;
	if (m_hoverIndex != static_cast<uint16>(-1))
	{
		if (CBuildingBlocks_SceneNode* const pNextElem = FindElement(m_hoverIndex))
		{
			pNextElem->AddTag(hoverTag);
		}
	}

	if (m_hoverIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			pService->RequestModifyVariable(m_hoverIndexURL, userPtr, static_cast<int64>(m_hoverIndex), true);
		}
	}

	if (m_rListDef != nullptr && m_rListDef->m_selectOnHighlight && m_hoverIndex != static_cast<uint16>(-1))
	{
		SetSelectedIndex(m_hoverIndex, userPtr);
	}
}

CBuildingBlocks_SceneNode* CBuildingBlocks_ListSceneNode::FindElement(uint16 index) const
{
	const uint16 initialIndex = GetInitialElementIndex();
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
	if (pSceneNode == nullptr)
	{
		cigHandleDataAssertStaticMessage(
			"pSceneNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:1183;");
	}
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
			if (HasVariableNotifier(m_arrayURL))
			{
				cigHandleDataAssertDynamicMessageImpl(
					Development_GetAssetName(),
					static_cast<EDevTeam>(34),
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:1208;[BuildingBlocks] URL '%s' already watched",
					m_arrayURL.GetDebugName());
			}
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
			if (HasVariableNotifier(m_selectedIndexURL))
			{
				cigHandleDataAssertDynamicMessageImpl(
					Development_GetAssetName(),
					static_cast<EDevTeam>(34),
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:1223;[BuildingBlocks] URL '%s' already watched",
					m_selectedIndexURL.GetDebugName());
			}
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
				if (HasVariableNotifier(m_hoverIndexURL))
				{
					cigHandleDataAssertDynamicMessageImpl(
						Development_GetAssetName(),
						static_cast<EDevTeam>(34),
						"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:1231;[BuildingBlocks] URL '%s' already watched",
						m_hoverIndexURL.GetDebugName());
				}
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
			if (HasVariableNotifier(m_gamepadNavURL))
			{
				cigHandleDataAssertDynamicMessageImpl(
					Development_GetAssetName(),
					static_cast<EDevTeam>(34),
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ListSceneNode.cpp:1239;[BuildingBlocks] URL '%s' already watched",
					m_gamepadNavURL.GetDebugName());
			}
			pService->AddVariableListener(dynamicURL, this);
		}
	}
}

CBindingsURL CBuildingBlocks_ListSceneNode::GetValidatedElementVariable(
	IBindingsVariableService& rVariableService,
	const CryStringT<char>& rUrlStr) const
{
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
	CBuildingBlocks_SceneNode::OnSetFocused(bFocused);
}

void CBuildingBlocks_ListSceneNode::OnAction(const ActionId& action, int activationMode, float value)
{
	if (!HasBoolFlag(0x200u) || m_elementNodes.empty() || activationMode != eAAM_OnPress)
	{
		return;
	}

	const char* const actionStr = action.c_str();
	if (actionStr == nullptr)
	{
		return;
	}

	if (std::strcmp(actionStr, "PrimaryTab") == 0 && m_realChildCount > 0)
	{
		const uint16 nextIdx = (m_selectedIndex == static_cast<uint16>(-1) || static_cast<uint64>(m_selectedIndex) + 1 >= m_realChildCount)
			? static_cast<uint16>(0)
			: static_cast<uint16>(m_selectedIndex + 1);
		SetSelectedIndex(nextIdx);
	}
	else if (std::strcmp(actionStr, "SecondaryTab") == 0 && m_realChildCount > 0)
	{
		const uint16 prevIdx = (m_selectedIndex == static_cast<uint16>(-1) || m_selectedIndex == 0)
			? static_cast<uint16>(m_realChildCount - 1)
			: static_cast<uint16>(m_selectedIndex - 1);
		SetSelectedIndex(prevIdx);
	}
}

void CBuildingBlocks_ListSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (m_elementNodes.empty())
	{
		CBuildingBlocks_SceneNode::OnUIAction(actionId, activationMode, value);
		return;
	}

	if ((actionId == EGameActions::ui_down || actionId == EGameActions::ui_right) && m_realChildCount > 0)
	{
		const uint16 nextIdx = (m_hoverIndex == static_cast<uint16>(-1) || static_cast<uint64>(m_hoverIndex) + 1 >= m_realChildCount)
			? static_cast<uint16>(0)
			: static_cast<uint16>(m_hoverIndex + 1);
		SetHoveredIndex(nextIdx);
		return;
	}

	if ((actionId == EGameActions::ui_up || actionId == EGameActions::ui_left) && m_realChildCount > 0)
	{
		const uint16 prevIdx = (m_hoverIndex == static_cast<uint16>(-1) || m_hoverIndex == 0)
			? static_cast<uint16>(m_realChildCount - 1)
			: static_cast<uint16>(m_hoverIndex - 1);
		SetHoveredIndex(prevIdx);
		return;
	}

	if (actionId == EGameActions::ui_select && m_hoverIndex != static_cast<uint16>(-1))
	{
		SetSelectedIndex(m_hoverIndex);
		if (CBuildingBlocks_SceneNode* const pNode = FindElement(m_hoverIndex))
		{
			pNode->FakeLeftClick(IEntityPtr(), false);
		}
		return;
	}

	CBuildingBlocks_SceneNode::OnUIAction(actionId, activationMode, value);
}

void CBuildingBlocks_ListSceneNode::OnAnalogChange(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
{
	CBuildingBlocks_SceneNode::OnAnalogChange(rKeyEvent, userPtr);
	if (rKeyEvent.keyId == eKI_XI_ThumbLX)
	{
		m_analogLeftXAxis = rKeyEvent.value;
	}
	else if (rKeyEvent.keyId == eKI_XI_ThumbLY)
	{
		m_analogLeftYAxis = rKeyEvent.value;
	}
}

void CBuildingBlocks_ListSceneNode::OnMouseWheel(float wheelDelta, IEntityPtr userPtr)
{
	CBuildingBlocks_SceneNode::OnMouseWheel(wheelDelta, userPtr);
}

void CBuildingBlocks_ListSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	CBuildingBlocks_SceneNode::OnSetNamespace(rNamespaceURL);
	if (m_pElementsEnvironment != nullptr && m_pElementsEnvironment->GetIndexVariableService() != nullptr)
	{
		m_pElementsEnvironment->GetIndexVariableService()->SetNamespace(rNamespaceURL);
	}
	for (CBuildingBlocks_SceneNode* const pNode : m_elementNodes)
	{
		if (pNode != nullptr)
		{
			pNode->ChangeNamespace(rNamespaceURL);
		}
	}
}

void CBuildingBlocks_ListSceneNode::OnClearNamespace()
{
	CBuildingBlocks_SceneNode::OnClearNamespace();
}

size_t CBuildingBlocks_ListSceneNode::GetVirtualChildCount() const
{
	return static_cast<size_t>(m_realChildCount);
}

void CBuildingBlocks_ListSceneNode::OnRevived()
{
	CBuildingBlocks_SceneNode::OnRevived();
	Populate();
}

void CBuildingBlocks_ListSceneNode::OnKilled()
{
	ClearElementNodes();
	CBuildingBlocks_SceneNode::OnKilled();
}
