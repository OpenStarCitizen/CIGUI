#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_MarginPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_MarginPolicy::CBuildingBlocks_MarginPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
{
}

float CBuildingBlocks_MarginPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::MarginTop:
		return m_rSceneNode.m_rDef->m_margin.m_top;
	case EBuildingBlocksNumberField::MarginRight:
		return m_rSceneNode.m_rDef->m_margin.m_right;
	case EBuildingBlocksNumberField::MarginBottom:
		return m_rSceneNode.m_rDef->m_margin.m_bottom;
	case EBuildingBlocksNumberField::MarginLeft:
		return m_rSceneNode.m_rDef->m_margin.m_left;
	case EBuildingBlocksNumberField::MarginFront:
		return m_rSceneNode.m_rDef->m_margin.m_front;
	case EBuildingBlocksNumberField::MarginBack:
		return m_rSceneNode.m_rDef->m_margin.m_back;
	default:
		return 0.0f;
	}
}
