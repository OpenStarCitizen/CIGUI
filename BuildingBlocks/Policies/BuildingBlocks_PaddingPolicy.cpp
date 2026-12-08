#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PaddingPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_PaddingPolicy::CBuildingBlocks_PaddingPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
{
}

float CBuildingBlocks_PaddingPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::PaddingTop:
		return m_rSceneNode.m_rDef->m_padding.m_top;
	case EBuildingBlocksNumberField::PaddingRight:
		return m_rSceneNode.m_rDef->m_padding.m_right;
	case EBuildingBlocksNumberField::PaddingBottom:
		return m_rSceneNode.m_rDef->m_padding.m_bottom;
	case EBuildingBlocksNumberField::PaddingLeft:
		return m_rSceneNode.m_rDef->m_padding.m_left;
	case EBuildingBlocksNumberField::PaddingFront:
		return m_rSceneNode.m_rDef->m_padding.m_front;
	case EBuildingBlocksNumberField::PaddingBack:
		return m_rSceneNode.m_rDef->m_padding.m_back;
	default:
		return 0.0f;
	}
}
