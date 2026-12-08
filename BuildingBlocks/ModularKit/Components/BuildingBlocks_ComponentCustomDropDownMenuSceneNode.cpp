#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentCustomDropDownMenuSceneNode.h"

#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Memory/TempAllocator.h>
#include <CryDataCore/IDataCore.h>
#include <CryGame/IGameFramework.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>
#include <vector>

SStaticFieldUpdaterSettings CBuildingBlocks_CustomDropDownMenuComponentSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomDropDownMenuComponentSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomDropDownMenuComponentSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomDropDownMenuComponentSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomDropDownMenuComponentSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomDropDownMenuComponentSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_CustomDropDownMenuComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentCustomDropDownMenuDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DCString>("expandedVariable", offsetof(SBuildingBlocks_ComponentCustomDropDownMenuDef, m_expandedVariable)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("text", offsetof(SBuildingBlocks_ComponentCustomDropDownMenuDef, m_text)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("content", offsetof(SBuildingBlocks_ComponentCustomDropDownMenuDef, m_content)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_DropdownAlignment::Enum>("expand", offsetof(SBuildingBlocks_ComponentCustomDropDownMenuDef, m_expand)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentCustomDropDownMenu",
			&creator,
			defs,
			4u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_ComponentCustomDropDownMenuDef));
	}
};

static _CBuildingBlocks_CustomDropDownMenuComponentSceneNode_AutoRegister s___CBuildingBlocks_CustomDropDownMenuComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentCustomDropDownMenuDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CustomDropDownMenuComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CustomDropDownMenuComponentSceneNode::CBuildingBlocks_CustomDropDownMenuComponentSceneNode(
	const SBuildingBlocks_ComponentCustomDropDownMenuDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("a44ccb3e-12d9-4548-9968-978ad8039c15"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("7c5dd684-3a59-4bde-b57a-508d5b1f6ece"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_CustomDropDownMenuComponentSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	AddAsListener(CryStringT<char>(m_rComponentDef->m_expandedVariable.c_str()), m_expandedURL);

	if (m_rComponentDef->m_content.get() != nullptr)
	{
		std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> containerNodeStorage;
		const STag containerTag = gEnv->pTagDatabase->GetTagFromGUID("f25761ee-02e9-49ac-8f4c-480a03eacb67");
		m_pRootNode->GetTaggedNodes(containerTag, containerNodeStorage);
		if (!containerNodeStorage.empty())
		{
			CBuildingBlocks_SceneNode* const pContainerNode = containerNodeStorage.back();
			if (pContainerNode != nullptr)
			{
				m_pEnvironment->CreateNode(
					m_rComponentDef->m_content.get(),
					pContainerNode,
					GetNamespace(),
					static_cast<IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures>(1));
			}
		}
	}
}

void CBuildingBlocks_CustomDropDownMenuComponentSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.GetID() == m_expandedURL.GetID())
	{
		m_isExpanded = rVariable.AsBoolean();
		SetField(EBuildingBlocksBooleanField::ParamInput0, m_isExpanded, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_CustomDropDownMenuComponentSceneNode::OnButtonUp(
	int buttonId,
	const Vec3_tpl<float>& cursorPos,
	IEntityPtr userPtr)
{
	if (m_isExpanded)
	{
		IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService();
		if (pVariableService != nullptr)
		{
			pVariableService->RequestModifyVariable(m_expandedURL, userPtr, false);
		}
	}
}

void CBuildingBlocks_CustomDropDownMenuComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_isExpanded);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_expand);
	InitializeStringParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CryStringT<char>(m_rComponentDef->m_expandedVariable.c_str()));
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CLocString(m_rComponentDef->m_text));
}

void CBuildingBlocks_CustomDropDownMenuComponentSceneNode::OnSetFocused(bool focused)
{
	m_isExpanded = focused;
	IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(m_expandedURL, gEnv->pGame->GetClientActor(), false);
	}
}
