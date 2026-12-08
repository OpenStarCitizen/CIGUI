#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SVGFillPolicy.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_CustomShapeSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>

CBuildingBlocks_SvgFillPolicy::CBuildingBlocks_SvgFillPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_svgPath(rSceneNode.m_rDef->m_svgFill.m_svgPath.c_str())
	, m_color(BuildingBlocks_GetColorFromDef(m_rSceneNode->m_rDef->m_svgFill.m_color, rEnvironment))
	, m_pCustomShapeNode(nullptr)
{
}

void CBuildingBlocks_SvgFillPolicy::SetCustomShapeNode(const CBuildingBlocks_CustomShapeSceneNode* pCustomShapeNode)
{
	m_pCustomShapeNode = pCustomShapeNode;
}

bool CBuildingBlocks_SvgFillPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	if (m_pCustomShapeNode != nullptr)
	{
		return m_pCustomShapeNode->GetBooleanField_deprecated(field);
	}

	switch (field)
	{
	case EBuildingBlocksBooleanField::EnableColorOverlay:
		return m_rSceneNode->m_rDef->m_svgFill.m_enableColorOverlay;
	case EBuildingBlocksBooleanField::EnableNineSliceRect:
		return m_rSceneNode->m_rDef->m_svgFill.m_enableNineSliceRect;
	case EBuildingBlocksBooleanField::RenderShape:
		return m_rSceneNode->m_rDef->m_svgFill.m_renderShape;
	case EBuildingBlocksBooleanField::SvgFlipHorizontal:
		return m_rSceneNode->m_rDef->m_svgFill.m_flipHorizontal;
	case EBuildingBlocksBooleanField::SvgFlipVertical:
		return m_rSceneNode->m_rDef->m_svgFill.m_flipVertical;
	default:
		return false;
	}
}

int64 CBuildingBlocks_SvgFillPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	if (m_pCustomShapeNode != nullptr)
	{
		return m_pCustomShapeNode->GetIntegerField_deprecated(field);
	}

	if (field == EBuildingBlocksIntegerField::SvgScalingBehavior)
	{
		return m_rSceneNode->m_rDef->m_svgFill.m_scalingBehavior;
	}

	return 0;
}

float CBuildingBlocks_SvgFillPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (m_pCustomShapeNode != nullptr)
	{
		return m_pCustomShapeNode->GetNumberField_deprecated(field);
	}

	switch (field)
	{
	case EBuildingBlocksNumberField::NineSliceTop:
		return m_rSceneNode->m_rDef->m_svgFill.m_nineSliceRect.m_top;
	case EBuildingBlocksNumberField::NineSliceRight:
		return m_rSceneNode->m_rDef->m_svgFill.m_nineSliceRect.m_right;
	case EBuildingBlocksNumberField::NineSliceBottom:
		return m_rSceneNode->m_rDef->m_svgFill.m_nineSliceRect.m_bottom;
	case EBuildingBlocksNumberField::NineSliceLeft:
		return m_rSceneNode->m_rDef->m_svgFill.m_nineSliceRect.m_left;
	case EBuildingBlocksNumberField::NineSliceScale:
		return m_rSceneNode->m_rDef->m_svgFill.m_nineSliceScale;
	case EBuildingBlocksNumberField::StrokeExtent:
		return m_rSceneNode->m_rDef->m_svgFill.m_strokeExtent;
	case EBuildingBlocksNumberField::SvgContainPositionX:
		return m_rSceneNode->m_rDef->m_svgFill.m_containPositionX;
	case EBuildingBlocksNumberField::SvgContainPositionY:
		return m_rSceneNode->m_rDef->m_svgFill.m_containPositionY;
	case EBuildingBlocksNumberField::SvgPlayhead:
		return m_rSceneNode->m_rDef->m_svgFill.m_playhead;
	default:
		return 0.0f;
	}
}

const CryStringT<char>& CBuildingBlocks_SvgFillPolicy::GetStringField(EBuildingBlocksStringField::Enum field) const
{
	if (m_pCustomShapeNode != nullptr)
	{
		return m_pCustomShapeNode->GetStringField_deprecated(field);
	}

	if (field == EBuildingBlocksStringField::SvgPath)
	{
		return m_svgPath;
	}

	return Bindings_GetInvalidString();
}

const Color_tpl<uint8>& CBuildingBlocks_SvgFillPolicy::GetColorField(EBuildingBlocksColorField::Enum field) const
{
	if (m_pCustomShapeNode != nullptr)
	{
		return m_pCustomShapeNode->GetColorField_deprecated(field);
	}

	if (field == EBuildingBlocksColorField::FillColor || field == EBuildingBlocksColorField::StrokeColor)
	{
		return m_color;
	}

	return Bindings_GetInvalidColor();
}
