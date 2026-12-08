#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentGeneralButtonLargeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

class BuildingBlocks_GeneralButtonLargeComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_ComponentGeneralButtonLargeDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentGeneralButtonLargeDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentIconPropertiesDef>("iconProperties", offsetof(SBuildingBlocks_ComponentGeneralButtonLargeDef, m_iconProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_LayoutPolicyType::Enum>("rootLayoutPolicy", offsetof(SBuildingBlocks_ComponentGeneralButtonLargeDef, m_layoutPolicy)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentGeneralButtonLarge",
			&creator,
			defs,
			3u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_ComponentGeneralButtonLargeDef));
	}
};

static BuildingBlocks_GeneralButtonLargeComponentSceneNode_AutoRegister s__BuildingBlocks_GeneralButtonLargeComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentGeneralButtonLargeDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_GeneralButtonLargeComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_GeneralButtonLargeComponentSceneNode::CBuildingBlocks_GeneralButtonLargeComponentSceneNode(
	const SBuildingBlocks_ComponentGeneralButtonLargeDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("9e6a22c1-d3f4-48d5-971f-15311704d546"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("a9eb462b-96b0-4c71-9927-e53224c87a2d"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_GeneralButtonLargeComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_iconProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_iconProperties.m_iconPreset);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_layoutPolicy);
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeStringParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CryStringT<char>(m_rComponentDef->m_iconProperties.m_customIcon.c_str()));
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_iconProperties.m_anchorToParentX);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_iconProperties.m_anchorToParentY);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_labelProperties.m_anchorToParentX);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_labelProperties.m_anchorToParentY);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_iconProperties.m_scale);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_labelProperties.m_scale);
}
