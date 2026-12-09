#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentRadioListItemSceneNode.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>

CBuildingBlocks_TogglerBaseSceneNode* SBuildingBlocks_ComponentRadioListItemDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_RadioListItemComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentRadioListItemDef::DebugGUI_GetTypeName() const
{
	return "Component - Radio Button List Item";
}

const char* SBuildingBlocks_ComponentRadioListItemDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentRadioListItem";
}

const CStringHash SBuildingBlocks_ComponentRadioListItemDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

void CBuildingBlocks_RadioListItemComponentSceneNode::OnInitializeIntrinsicInputs()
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

class BuildingBlocks_RadioListItemComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_ComponentRadioListItemDef::Register("BuildingBlocks_ComponentRadioListItem", pDC, false);
	}
};

static BuildingBlocks_RadioListItemComponentSceneNode_AutoRegister s__BuildingBlocks_RadioListItemComponentSceneNode_AutoRegister;
