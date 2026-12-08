#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_FlexItemPolicy.h"

#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_FlexItemPolicy::CBuildingBlocks_FlexItemPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_pWidgetDef(nullptr)
{
}

CBuildingBlocks_FlexItemPolicy::CBuildingBlocks_FlexItemPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_FlexItem& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_pWidgetDef(&rWidgetDef)
{
}

float CBuildingBlocks_FlexItemPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (field == EBuildingBlocksNumberField::FlexGrowProportion)
	{
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_growProportion : 0.0f;
	}
	if (field == EBuildingBlocksNumberField::FlexShrinkProportion)
	{
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_shrinkProportion : 1.0f;
	}
	return 0.0f;
}
