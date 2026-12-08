#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetTextFieldSceneNode.h"

#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryTags/ITagDatabase.h>

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetTextFieldDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_TextFieldWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

class BuildingBlocks_TextFieldWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		RegisterDataCoreStructure<SBuildingBlocks_WidgetTextFieldDef>(false);
	}
};

static BuildingBlocks_TextFieldWidgetSceneNode_AutoRegister s__BuildingBlocks_TextFieldWidgetSceneNode_AutoRegister;

void CBuildingBlocks_TextFieldWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_fitToParent);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_textAlignment);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, static_cast<int64>(m_rComponentDef->m_verticalTextAlignment));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_labelProperties.m_label));

	if (m_rComponentDef->m_colorStyleOverride.HasValue())
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("3d322745-9a96-40ba-abb2-f1bdcc340b5a"));
		const Color_tpl<uint8> overrideColor = m_rComponentDef->m_colorStyleOverride.HasValue()
			? m_rComponentDef->m_colorStyleOverride.Get().AsSolidColor(GetEnvironment(), 0)
			: Color_tpl<uint8>(0xFFFFFFFFu);
		InitializeColorParamField(EBuildingBlocksComponentParameter::ParamInput0, overrideColor);
	}
	else
	{
		InitializeColorParamField(EBuildingBlocksComponentParameter::ParamInput0, CBuildingBlocks_SceneNode::s_kDefaultColor);
	}
}
