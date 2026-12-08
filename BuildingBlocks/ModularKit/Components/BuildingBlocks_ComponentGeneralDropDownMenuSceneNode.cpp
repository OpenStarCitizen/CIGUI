#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentGeneralDropDownMenuSceneNode.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/IGame.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <cstddef>
#include <vector>

SStaticFieldUpdaterSettings CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_GeneralDropDownMenuComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (!pSystem || !pSystem->GetIDataCore())
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_ComponentGeneralDropDownMenuDef::Register("BuildingBlocks_ComponentGeneralDropDownMenu", pDC, false);
	}
};

static _CBuildingBlocks_GeneralDropDownMenuComponentSceneNode_AutoRegister s___CBuildingBlocks_GeneralDropDownMenuComponentSceneNode_AutoRegister;

void SBuildingBlocks_ComponentGeneralDropDownMenuDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_ComponentGeneralDropDownMenuDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<CLocIdentifier>("placeholderText", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_placeholderText)),
		SDataCoreFieldDesc::Create<DCString>("arrayVariable", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_arrayVariable)),
		SDataCoreFieldDesc::Create<DCString>("selectedVariable", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_selectedVariable)),
		SDataCoreFieldDesc::Create<DCString>("hoverVariable", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_hoverVariable)),
		SDataCoreFieldDesc::Create<DCString>("gamepadNavVariable", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_gamepadNavVariable)),
		SDataCoreFieldDesc::Create<DCString>("expandedVariable", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_expandedVariable)),
		SDataCoreFieldDesc::Create<DCString>("nameVariable", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_nameVariable)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("closeDDMSoundTag", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_closeDDMSoundTag)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("openDDMSoundTag", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_openDDMSoundTag)),
		SDataCoreFieldDesc::Create<float>("minListWidth", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_minListWidth)),
		SDataCoreFieldDesc::Create<float>("maxListHeight", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_maxListHeight)),
		SDataCoreFieldDesc::Create<bool>("collapseAlways", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_collapseAlways)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_DropdownAlignment::Enum>("expand", offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_expand)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(typeName, &creator, defs, 13u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentGeneralDropDownMenuDef));
}

CBuildingBlocks_CanvasSceneNode* SBuildingBlocks_ComponentGeneralDropDownMenuDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_GeneralDropDownMenuComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentGeneralDropDownMenuDef::DebugGUI_GetTypeName() const
{
	return "Component - General Dropdown Menu";
}

const char* SBuildingBlocks_ComponentGeneralDropDownMenuDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentGeneralDropDownMenu";
}

const CStringHash SBuildingBlocks_ComponentGeneralDropDownMenuDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_ComponentGeneralDropDownMenuDef::Development_GetURLDescriptor(uint64 index) const
{
	static const size_t k_urlMembersOffsets[6] =
	{
		offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_arrayVariable),
		offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_selectedVariable),
		offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_hoverVariable),
		offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_gamepadNavVariable),
		offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_expandedVariable),
		offsetof(SBuildingBlocks_ComponentGeneralDropDownMenuDef, m_nameVariable)
	};

	if (index >= 6)
	{
		return nullptr;
	}
	const DCString* const pURLMember = reinterpret_cast<const DCString*>(reinterpret_cast<const char*>(this) + k_urlMembersOffsets[index]);
	return pURLMember->c_str();
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	CanvasReferenceChanged();

	IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService();
	if (pVariableService != nullptr)
	{
		AddAsListener(CryStringT<char>(m_rComponentDef->m_expandedVariable.c_str()), m_expandedURL);
		const bool hasSelectedListener = AddAsListener(CryStringT<char>(m_rComponentDef->m_selectedVariable.c_str()), m_selectedURL);
		if (!hasSelectedListener)
		{
			m_selectedIndex = 0xFFFF;
			SelectionChanged();
		}
	}
	else
	{
		m_selectedIndex = 0xFFFF;
		SelectionChanged();
	}

	AddAsListener(CryStringT<char>(m_rComponentDef->m_arrayVariable.c_str()), m_arrayURL);
	if (m_arrayURL.GetID() != 0xFFFFFFFF)
	{
		m_currentArrayURL = m_arrayURL;
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 9)
	{
		EvaluatePerformCursorOver(false);
		const bool isHighlighted = GetField(static_cast<EBuildingBlocksBooleanField::Enum>(47));
		UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(77), isHighlighted);
	}
	else if (funcId == 10)
	{
		const bool isDisabled = GetField(EBuildingBlocksBooleanField::Disabled);
		SetDisabled(isDisabled);
		UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(78), GetField(EBuildingBlocksBooleanField::Disabled));
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	const uint32 variableId = rStaticURL.GetID();
	if (variableId == m_expandedURL.GetID())
	{
		const bool expanded = rVariable.AsBoolean();
		if (m_isExpanded == expanded)
		{
			return;
		}
		m_isExpanded = expanded;

		const STag listTag = gEnv->pTagDatabase->GetTagFromGUID("be49908b-001c-4212-913e-24b791195093");
		if (!m_isExpanded)
		{
			std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> listNodes;
			if (m_pRootNode != nullptr)
			{
				m_pRootNode->GetTaggedNodes(listTag, listNodes);
			}
			if (!listNodes.empty())
			{
				listNodes.back()->SetFocused(m_isExpanded);
			}
			if (GetFocusIndex() == 0xFFFF)
			{
				SetFocused(false);
			}
		}

		UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(75), m_isExpanded);

		if (m_isExpanded)
		{
			std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> listNodes;
			if (m_pRootNode != nullptr)
			{
				m_pRootNode->GetTaggedNodes(listTag, listNodes);
			}
			if (!listNodes.empty())
			{
				listNodes.back()->SetFocused(m_isExpanded);
			}
			if (GetFocusIndex() == 0xFFFF)
			{
				SetFocused(true);
			}
			else
			{
				m_pEnvironment->SetFocus(this);
			}
		}

		if (IUIAudioComponent* const pAudioService = GetEnvironment()->GetAudioService())
		{
			const DataCoreRecordRef<SDCTag>& rSoundTagRef = m_isExpanded ? m_rComponentDef->m_openDDMSoundTag : m_rComponentDef->m_closeDDMSoundTag;
			if (const SDCTag* const pSoundTag = rSoundTagRef.GetRootStruct())
			{
				if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_Interactions)
				{
					const char* const soundName = gEnv->pTagDatabase->GetTagFullName(pSoundTag->tag).c_str();
					const char* const nodeName = GetName();
					const IEntityPtr clientActor = gEnv->pGame->GetClientActor();
					const char* const userName = clientActor.Get()->GetName();
					const uint32 frameID = gEnv->pRenderer->GetFrameID();
					const char* const fmt = m_isExpanded
						? "[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - Open DDM Sound [%s]"
						: "[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - Close DDM Sound [%s]";
					CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, fmt, frameID, userName, nodeName, soundName);
				}
				pAudioService->TriggerEvent(pSoundTag->tag);
			}
		}
	}
	else if (variableId == m_selectedURL.GetID())
	{
		m_selectedIndex = static_cast<uint16>(rVariable.AsInteger());
		SelectionChanged();
	}
	else if (variableId == m_arrayURL.GetID())
	{
		m_currentArrayURL = rVariable.GetURL();
		SelectionChanged();
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnPreUpdate()
{
	if (HasProcessPreparePhase(0x100u))
	{
		CanvasReferenceChanged();
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_isExpanded && m_rComponentDef->m_collapseAlways)
	{
		SetExpandedState(false, userPtr);
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_isExpanded);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, true);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, GetField(static_cast<EBuildingBlocksBooleanField::Enum>(47)));
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput3, GetField(EBuildingBlocksBooleanField::Disabled));
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_expand);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_minListWidth);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_maxListHeight);
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput0, CryStringT<char>(m_rComponentDef->m_arrayVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput1, CryStringT<char>(m_rComponentDef->m_selectedVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput2, CryStringT<char>(m_rComponentDef->m_hoverVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput3, CryStringT<char>(m_rComponentDef->m_gamepadNavVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput4, CryStringT<char>(m_rComponentDef->m_expandedVariable.c_str()));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_placeholderText));
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnSetupVariableTokens()
{
	ReserveVariableTokenCount(1u);
	SetVariableToken("{{name}}", m_rComponentDef->m_nameVariable.c_str());
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::SetExpandedState(bool expanded, IEntityPtr userPtr)
{
	if (m_isExpanded != expanded)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_expandedURL, userPtr, expanded);
		}
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::CanvasReferenceChanged()
{
	m_pHeadingDef = nullptr;
	IBuildingBlocksCanvasEnvironment* const pClonerEnvironment = GetClonerEnvironment();
	if (pClonerEnvironment == nullptr)
	{
		return;
	}

	const SBuildingBlocks_CanvasDef* const pCanvasDef = pClonerEnvironment->GetCanvasDef();
	if (pCanvasDef == nullptr)
	{
		return;
	}

	const STag headingTag = gEnv->pTagDatabase->GetTagFromGUID("25bca696-3cf5-4676-87d0-50dc1a5018a3");
	for (const DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>& rChildPtr : pCanvasDef->m_children)
	{
		const SBuildingBlocks_WidgetBaseDef* const pChildDef = rChildPtr.get();
		if (pChildDef == nullptr)
		{
			continue;
		}

		for (const DataCoreRecordRef<SDCTag>& rTagRef : pChildDef->m_tags)
		{
			const SDCTag* const pTagStruct = rTagRef.GetRootStruct();
			if (pTagStruct != nullptr && pTagStruct->tag == headingTag)
			{
				m_pHeadingDef = pChildDef;
				return;
			}
		}
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::SelectionChanged()
{
	if (m_pRootNode == nullptr || m_pHeadingDef == nullptr)
	{
		return;
	}

	CBuildingBlocks_SceneNode* pListNode = nullptr;
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> headingDynamicNodes;
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> headingDynamicParentNodes;
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> listNodes;
	bool showPlaceholder = (m_selectedIndex == 0xFFFF);

	const STag headingParentTag = gEnv->pTagDatabase->GetTagFromGUID("28719c9e-928d-432c-b40e-a88f1a371505");
	m_pRootNode->GetTaggedNodes(headingParentTag, headingDynamicParentNodes);

	const STag headingTag = gEnv->pTagDatabase->GetTagFromGUID("25bca696-3cf5-4676-87d0-50dc1a5018a3");
	m_pRootNode->GetTaggedNodes(headingTag, headingDynamicNodes);

	const STag listTag = gEnv->pTagDatabase->GetTagFromGUID("be49908b-001c-4212-913e-24b791195093");
	m_pRootNode->GetTaggedNodes(listTag, listNodes);

	if (!headingDynamicNodes.empty())
	{
		CBuildingBlocks_SceneNode::DeleteNode(headingDynamicNodes.back());
		if (IBuildingBlocksFlashService* const pFlashService = GetEnvironment()->GetFlashService())
		{
			pFlashService->FlushDestroyList();
		}
	}

	if (!listNodes.empty())
	{
		pListNode = listNodes.back();
	}

	CBuildingBlocks_SceneNode* const pHeadingParentNode = headingDynamicParentNodes.empty() ? m_pRootNode : headingDynamicParentNodes.back();
	if (pHeadingParentNode != nullptr)
	{
		if (pListNode == nullptr || m_currentArrayURL.GetID() == 0xFFFFFFFF || m_selectedIndex == 0xFFFF)
		{
			showPlaceholder = true;
		}
		else if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			if (const IBindingsVariable* const pArrayVar = pVariableService->FindVariable(m_currentArrayURL))
			{
				if (const IBindingsVariable* const pMemberVar = pArrayVar->GetMember(m_selectedIndex))
				{
					const CBindingsURL& rMemberURL = pMemberVar->GetURL();
					if (m_pHeadingDef != nullptr)
					{
						if (IBuildingBlocksCanvasEnvironment* const pClonerEnvironment = GetClonerEnvironment())
						{
							if (CBuildingBlocks_SceneNode* const pHeadingNode = m_pHeadingDef->Instantiate(*pClonerEnvironment, pHeadingParentNode, rMemberURL))
							{
								pHeadingNode->SetProxyEnvironment(*pHeadingParentNode->GetEnvironment());
							}
						}
					}
				}
			}
		}
	}

	UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(76), showPlaceholder);
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnSetFocused(bool focused)
{
	if (!focused)
	{
		SetExpandedState(false, gEnv->pGame->GetClientActor());
	}
}

void CBuildingBlocks_GeneralDropDownMenuComponentSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (!HasBoolFlag(0x200u))
	{
		return;
	}

	if (actionId == EGameActions::ui_select)
	{
		if (m_isExpanded)
		{
			SetExpandedState(false, gEnv->pGame->GetClientActor());
			m_pEnvironment->IncrementFocus(false);
		}
		else
		{
			SetExpandedState(true, gEnv->pGame->GetClientActor());
		}
	}
	else if (actionId == EGameActions::ui_back && m_isExpanded)
	{
		SetExpandedState(false, gEnv->pGame->GetClientActor());
	}
}
