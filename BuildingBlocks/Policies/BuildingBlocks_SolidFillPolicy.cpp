#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SolidFillPolicy.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>

CBuildingBlocks_SolidFillPolicy::CBuildingBlocks_SolidFillPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_topLeftColor(0xFFFFFFFFu)
	, m_topRightColor(0xFFFFFFFFu)
	, m_bottomLeftColor(0xFFFFFFFFu)
	, m_bottomRightColor(0xFFFFFFFFu)
	, m_color(0xFFFFFFFFu)
{
}

CBuildingBlocks_SolidFillPolicy::CBuildingBlocks_SolidFillPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_Background& rBackground)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_topLeftColor(BuildingBlocks_GetColorFromDef(rBackground.m_topLeftColor, rEnvironment))
	, m_topRightColor(BuildingBlocks_GetColorFromDef(rBackground.m_topRightColor, rEnvironment))
	, m_bottomLeftColor(BuildingBlocks_GetColorFromDef(rBackground.m_bottomLeftColor, rEnvironment))
	, m_bottomRightColor(BuildingBlocks_GetColorFromDef(rBackground.m_bottomRightCColor, rEnvironment))
	, m_color(BuildingBlocks_GetColorFromDef(rBackground.m_color, rEnvironment))
{
}

bool CBuildingBlocks_SolidFillPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	return field == EBuildingBlocksBooleanField::EnableBackground
		&& m_rSceneNode.m_rDef->m_background.m_enable;
}

const Color_tpl<uint8>& CBuildingBlocks_SolidFillPolicy::GetColorField(EBuildingBlocksColorField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksColorField::BackgroundColor:
		return m_color;
	case EBuildingBlocksColorField::BackgroundColorTopLeft:
		return m_topLeftColor;
	case EBuildingBlocksColorField::BackgroundColorBottomLeft:
		return m_bottomLeftColor;
	case EBuildingBlocksColorField::BackgroundColorTopRight:
		return m_topRightColor;
	case EBuildingBlocksColorField::BackgroundColorBottomRight:
		return m_bottomRightColor;
	default:
		return Bindings_GetInvalidColor();
	}
}
