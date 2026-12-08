#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_OverflowPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_OverflowPolicy::CBuildingBlocks_OverflowPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
{
}

EBuildingBlocks_OverflowBehavior::Enum CBuildingBlocks_OverflowPolicy::GetOverflowBehavior() const
{
	return m_rSceneNode.m_rDef->m_overflow.m_overflow;
}

bool CBuildingBlocks_OverflowPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksBooleanField::FadeXAxis:
		return m_rSceneNode.m_rDef->m_overflow.m_fadeXAxis;
	case EBuildingBlocksBooleanField::FadeYAxis:
		return m_rSceneNode.m_rDef->m_overflow.m_fadeYAxis;
	case EBuildingBlocksBooleanField::FadeZAxis:
		return m_rSceneNode.m_rDef->m_overflow.m_fadeZAxis;
	default:
		return false;
	}
}

float CBuildingBlocks_OverflowPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::OverflowWidthFadeThreshold:
		return m_rSceneNode.m_rDef->m_overflow.m_widthFadeThreshold;
	case EBuildingBlocksNumberField::OverflowHeightFadeThreshold:
		return m_rSceneNode.m_rDef->m_overflow.m_heightFadeThreshold;
	case EBuildingBlocksNumberField::OverflowDepthFadeThreshold:
		return m_rSceneNode.m_rDef->m_overflow.m_depthFadeThreshold;
	default:
		return 0.0f;
	}
}
