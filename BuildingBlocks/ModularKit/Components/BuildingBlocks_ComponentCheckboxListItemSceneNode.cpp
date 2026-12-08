#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentCheckboxListItemSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

class BuildingBlocks_CheckboxListItemComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_ComponentCheckboxListItemDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentCheckboxListItemDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentCheckboxListItemDef, m_captionProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentIconPropertiesDef>("iconProperties", offsetof(SBuildingBlocks_ComponentCheckboxListItemDef, m_iconProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("alignment", offsetof(SBuildingBlocks_ComponentCheckboxListItemDef, m_alignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentCheckboxListItem",
			&creator,
			defs,
			4u,
			"BuildingBlocks_TogglerBase",
			false,
			sizeof(SBuildingBlocks_ComponentCheckboxListItemDef));
	}
};

static BuildingBlocks_CheckboxListItemComponentSceneNode_AutoRegister s__BuildingBlocks_CheckboxListItemComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentCheckboxListItemDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CheckboxListItemComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CheckboxListItemComponentSceneNode::CBuildingBlocks_CheckboxListItemComponentSceneNode(
	const SBuildingBlocks_ComponentCheckboxListItemDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("e45a6f5d-e696-40ba-9982-4da81864ef90"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("02748184-17f8-4b70-bc39-90f0248f51e2"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_CheckboxListItemComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_iconProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_captionProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_iconProperties.m_iconPreset);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_alignment);
	InitializeStringParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CryStringT<char>(m_rComponentDef->m_iconProperties.m_customIcon.c_str()));
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeLocalizationParamField(
		EBuildingBlocksComponentParameter::ParamInput1,
		CLocString(m_rComponentDef->m_captionProperties.m_caption));
}
