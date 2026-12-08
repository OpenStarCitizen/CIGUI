#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SegmentedFillPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>

CBuildingBlocks_SegmentedFillPolicy::CBuildingBlocks_SegmentedFillPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_segmentColor(0xFFFFFFu)
{
}

CBuildingBlocks_SegmentedFillPolicy::CBuildingBlocks_SegmentedFillPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_SegmentedFill& rDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_segmentColor(
		rDef.m_segmentColor.GetPtr() != nullptr
			? rDef.m_segmentColor.GetPtr()->AsSolidColor(rEnvironment)
			: Color_tpl<uint8>(0xFFFFFFu))
{
}

float CBuildingBlocks_SegmentedFillPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::SegmentAngle:
		return m_rSceneNode.m_rDef->m_segmentedFill.m_angle;
	case EBuildingBlocksNumberField::SegmentSize:
		return m_rSceneNode.m_rDef->m_segmentedFill.m_segmentSize.m_value;
	case EBuildingBlocksNumberField::SegmentSpacingSize:
		return m_rSceneNode.m_rDef->m_segmentedFill.m_spaceSize.m_value;
	case EBuildingBlocksNumberField::SegmentXOffset:
		return m_rSceneNode.m_rDef->m_segmentedFill.m_xOffset;
	default:
		return 0.0f;
	}
}

int64 CBuildingBlocks_SegmentedFillPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	if (field == EBuildingBlocksIntegerField::SegmentSizeBehavior)
	{
		return static_cast<int64>(m_rSceneNode.m_rDef->m_segmentedFill.m_segmentSize.m_behavior);
	}
	if (field == EBuildingBlocksIntegerField::SegmentSpacingSizeBehavior)
	{
		return static_cast<int64>(m_rSceneNode.m_rDef->m_segmentedFill.m_spaceSize.m_behavior);
	}
	return 0;
}

bool CBuildingBlocks_SegmentedFillPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	if (field == EBuildingBlocksBooleanField::EnableSegmentedBarFill)
	{
		return m_rSceneNode.m_rDef->m_segmentedFill.m_barFill;
	}
	if (field == EBuildingBlocksBooleanField::EnableSegmentedFill)
	{
		return m_rSceneNode.m_rDef->m_segmentedFill.m_enable;
	}
	return false;
}

const Color_tpl<uint8>& CBuildingBlocks_SegmentedFillPolicy::GetColorField(EBuildingBlocksColorField::Enum field) const
{
	if (field == EBuildingBlocksColorField::SegmentColor)
	{
		return m_segmentColor;
	}
	return Bindings_GetInvalidColor();
}
