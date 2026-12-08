#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TabListBaseSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <Bindings/IBindingsVariable.h>
#include <CryCore/CryString.h>
#include <CryTags/ITagDatabase.h>

CBuildingBlocks_TabListBaseSceneNode::CBuildingBlocks_TabListBaseSceneNode(
	const SBuildingBlocks_TabListBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	const char* const tagGUID = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
		? "29eae641-74bb-4648-a179-586ccc720211"
		: "9862b0b1-0bcf-4e2a-93a8-3d9dcb611102";
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID(tagGUID));
}

void CBuildingBlocks_TabListBaseSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.GetID() == m_arrayURL.GetID())
	{
		m_numElements = static_cast<float>(rVariable.GetNumberOfMembers());
		SetField(EBuildingBlocksNumberField::ParamInput1, m_numElements, static_cast<EFieldModifyReason::Enum>(1));
	}
	else if (rStaticURL.GetID() == m_selectedURL.GetID())
	{
		m_selectedIndex = static_cast<float>(rVariable.AsInteger());
		SetField(EBuildingBlocksNumberField::ParamInput0, m_selectedIndex, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_TabListBaseSceneNode::OnPostInitialize()
{
	AddAsListener(CryStringT<char>(m_rComponentDef->m_arrayVariable.c_str()), m_arrayURL);
	AddAsListener(CryStringT<char>(m_rComponentDef->m_selectedVariable.c_str()), m_selectedURL);
}

void CBuildingBlocks_TabListBaseSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_selectedIndex);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_numElements);
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput0, CryStringT<char>(m_rComponentDef->m_arrayVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput1, CryStringT<char>(m_rComponentDef->m_selectedVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput2, CryStringT<char>(m_rComponentDef->m_hoverVariable.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput3, CryStringT<char>(m_rComponentDef->m_gamepadNavVariable.c_str()));
}

void CBuildingBlocks_TabListBaseSceneNode::OnSetupVariableTokens()
{
	ReserveVariableTokenCount(2u);
	SetVariableToken("{{name}}", m_rComponentDef->m_nameVariable.c_str());
	SetVariableToken("{{disabled}}", m_rComponentDef->m_disabledVariable.c_str());
}

void CBuildingBlocks_TabListBaseSceneNode::OnRevived()
{
	const char* const tagGUID = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
		? "29eae641-74bb-4648-a179-586ccc720211"
		: "9862b0b1-0bcf-4e2a-93a8-3d9dcb611102";
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID(tagGUID));
}
