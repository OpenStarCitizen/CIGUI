#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentBadgeListItemSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>

class BuildingBlocks_BadgeListItemComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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

		RegisterDataCoreStructure<SBuildingBlocks_ComponentBadgeListItemDef>(false);
	}
};

static BuildingBlocks_BadgeListItemComponentSceneNode_AutoRegister s__BuildingBlocks_BadgeListItemComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentBadgeListItemDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_BadgeListItemComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_BadgeListItemComponentSceneNode::CBuildingBlocks_BadgeListItemComponentSceneNode(
	const SBuildingBlocks_ComponentBadgeListItemDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("40f6fd9c-1b31-4264-9b07-a98b1afc28a5"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("4ed3ffb4-003a-4ff8-b6fc-ec3d30874812"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_BadgeListItemComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_iconProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_badgeProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_captionProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_badgeProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput6, m_rComponentDef->m_badgeProperties.m_fillStyle);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput7, m_rComponentDef->m_iconProperties.m_iconPreset);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput8, m_rComponentDef->m_alignment);
	InitializeStringParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CryStringT<char>(m_rComponentDef->m_iconProperties.m_customIcon.c_str()));
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput1,
		CLocString(m_rComponentDef->m_captionProperties.m_caption));
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput2,
		CLocString(m_rComponentDef->m_badgeProperties.m_badgeLabel));
}
