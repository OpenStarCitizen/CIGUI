#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentNotificationSceneNode.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include <Bindings/IBindingsVariable.h>
#include <CryCore/DataCore/DataCoreHelpers.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryCore/CryString.h>

CBuildingBlocks_TogglerBaseSceneNode* SBuildingBlocks_ComponentNotificationDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_NotificationComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentNotificationDef::DebugGUI_GetTypeName() const
{
	return "Component - Notification";
}

const char* SBuildingBlocks_ComponentNotificationDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentNotification";
}

const CStringHash SBuildingBlocks_ComponentNotificationDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

void CBuildingBlocks_NotificationComponentSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	UpdateBooleanField(EBuildingBlocksBooleanField::IsActive, rVariable.AsBoolean());
	SetField(EBuildingBlocksBooleanField::Selected, rVariable.AsBoolean(), static_cast<EFieldModifyReason::Enum>(1));
	const bool isSelected = GetField(EBuildingBlocksBooleanField::Selected);
	UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(79), isSelected);
}

void CBuildingBlocks_NotificationComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_iconProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_closeButton);
	const bool isSelected = GetField(EBuildingBlocksBooleanField::Selected);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput4, isSelected);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_captionProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_iconProperties.m_iconPreset);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_alignment);
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput0, CryStringT<char>(m_rComponentDef->m_iconProperties.m_customIcon.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput1, CryStringT<char>(m_rComponentDef->m_variableName.c_str()));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput1, CLocString(m_rComponentDef->m_captionProperties.m_caption));
}

class BuildingBlocks_NotificationComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		RegisterDataCoreStructure<SBuildingBlocks_ComponentNotificationDef>(false);
	}
};

static BuildingBlocks_NotificationComponentSceneNode_AutoRegister s__BuildingBlocks_NotificationComponentSceneNode_AutoRegister;
