#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentGeneralButtonSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>

class BuildingBlocks_GeneralButtonComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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

		RegisterDataCoreStructure<SBuildingBlocks_ComponentGeneralButtonDef>(false);
	}
};

static BuildingBlocks_GeneralButtonComponentSceneNode_AutoRegister s__BuildingBlocks_GeneralButtonComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentGeneralButtonDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_GeneralButtonComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_GeneralButtonComponentSceneNode::CBuildingBlocks_GeneralButtonComponentSceneNode(
	const SBuildingBlocks_ComponentGeneralButtonDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("1d21c62c-0169-47eb-b715-2e6a64ce2ed3"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("a865c057-5236-4958-a2d1-2c3b7bc6ee99"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_GeneralButtonComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_iconProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_iconProperties.m_iconPreset);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_fillStyle);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_iconPosition);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_layoutPolicy);
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeStringParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CryStringT<char>(m_rComponentDef->m_iconProperties.m_customIcon.c_str()));
	InitializeStringParamField(
		EBuildingBlocksComponentParameter::ParamInput1,
		CryStringT<char>(m_rComponentDef->m_imagePath.c_str()));
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_iconProperties.m_anchorToParentX);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_iconProperties.m_anchorToParentY);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_labelProperties.m_anchorToParentX);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_labelProperties.m_anchorToParentY);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_iconProperties.m_scale);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_labelProperties.m_scale);
}
