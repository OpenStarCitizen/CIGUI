#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_BorderPolicy.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <algorithm>

CBuildingBlocks_BorderPolicy::CBuildingBlocks_BorderPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_Border& rDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_data{}
	, m_topColor(0xFFFF42FFu)
	, m_rightColor(0xFFFF42FFu)
	, m_bottomColor(0xFFFF42FFu)
	, m_leftColor(0xFFFF42FFu)
{
	m_topColor = BuildingBlocks_GetColorFromDef(m_rSceneNode.m_rDef->m_border.m_top.m_color, m_rSceneNode.GetEnvironment());
	m_rightColor = BuildingBlocks_GetColorFromDef(m_rSceneNode.m_rDef->m_border.m_right.m_color, m_rSceneNode.GetEnvironment());
	m_bottomColor = BuildingBlocks_GetColorFromDef(m_rSceneNode.m_rDef->m_border.m_bottom.m_color, m_rSceneNode.GetEnvironment());
	m_leftColor = BuildingBlocks_GetColorFromDef(m_rSceneNode.m_rDef->m_border.m_left.m_color, m_rSceneNode.GetEnvironment());
}

void CBuildingBlocks_BorderPolicy::ValidateBorders()
{
	m_data.m_TW = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopWidth);
	m_data.m_RW = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderRightWidth);
	m_data.m_BW = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomWidth);
	m_data.m_LW = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderLeftWidth);
	const Vec3 calculatedSize = m_rSceneNode.GetSize();

	if (m_data.m_TW > 0.0f || m_data.m_BW > 0.0f)
	{
		OverflowToProportions(m_data.m_TW, m_data.m_BW, calculatedSize.y);
	}
	if (m_data.m_LW > 0.0f || m_data.m_RW > 0.0f)
	{
		OverflowToProportions(m_data.m_LW, m_data.m_RW, calculatedSize.x);
	}

	if (m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopLeftRadius) <= 0.0f
		&& m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopRightRadius) <= 0.0f
		&& m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomRightRadius) <= 0.0f
		&& m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius) <= 0.0f)
	{
		m_data.m_TlOuterRadiusX = 0.0f;
		m_data.m_TlOuterRadiusY = 0.0f;
		m_data.m_TrOuterRadiusX = 0.0f;
		m_data.m_TrOuterRadiusY = 0.0f;
		m_data.m_BrOuterRadiusX = 0.0f;
		m_data.m_BrOuterRadiusY = 0.0f;
		m_data.m_BlOuterRadiusX = 0.0f;
		m_data.m_BlOuterRadiusY = 0.0f;
		return;
	}

	const EBuildingBlocks_SizeBehavior::Enum tlRadiusBehavior = m_rSceneNode.GetBorderTopLeftRadiusBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum trRadiusBehavior = m_rSceneNode.GetBorderTopRightRadiusBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum brRadiusBehavior = m_rSceneNode.GetBorderBottomRightRadiusBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum blRadiusBehavior = m_rSceneNode.GetBorderBottomLeftRadiusBehaviorAsEnum();

	if (tlRadiusBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		m_data.m_TlOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopLeftRadius) * calculatedSize.x;
		m_data.m_TlOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopLeftRadius) * calculatedSize.y;
	}
	else
	{
		m_data.m_TlOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopLeftRadius);
		m_data.m_TlOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopLeftRadius);
	}

	if (trRadiusBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		m_data.m_TrOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopRightRadius) * calculatedSize.x;
		m_data.m_TrOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopRightRadius) * calculatedSize.y;
	}
	else
	{
		m_data.m_TrOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopRightRadius);
		m_data.m_TrOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopRightRadius);
	}

	if (brRadiusBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		m_data.m_BrOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomRightRadius) * calculatedSize.x;
		m_data.m_BrOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomRightRadius) * calculatedSize.y;
	}
	else
	{
		m_data.m_BrOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomRightRadius);
		m_data.m_BrOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomRightRadius);
	}

	if (blRadiusBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		m_data.m_BlOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius) * calculatedSize.x;
		m_data.m_BlOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius) * calculatedSize.y;
	}
	else
	{
		m_data.m_BlOuterRadiusX = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius);
		m_data.m_BlOuterRadiusY = m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius);
	}

	OverflowToProportions(m_data.m_TlOuterRadiusX, m_data.m_TrOuterRadiusX, calculatedSize.x);
	OverflowToProportions(m_data.m_TrOuterRadiusY, m_data.m_BrOuterRadiusY, calculatedSize.y);
	OverflowToProportions(m_data.m_BrOuterRadiusX, m_data.m_BlOuterRadiusX, calculatedSize.x);
	OverflowToProportions(m_data.m_BlOuterRadiusY, m_data.m_TlOuterRadiusY, calculatedSize.y);

	m_data.m_TlOuterRadiusX = std::min(calculatedSize.x - m_data.m_RW, m_data.m_TlOuterRadiusX);
	m_data.m_TlOuterRadiusY = std::min(calculatedSize.y - m_data.m_BW, m_data.m_TlOuterRadiusY);
	m_data.m_TrOuterRadiusX = std::min(calculatedSize.x - m_data.m_LW, m_data.m_TrOuterRadiusX);
	m_data.m_TrOuterRadiusY = std::min(calculatedSize.y - m_data.m_BW, m_data.m_TrOuterRadiusY);
	m_data.m_BrOuterRadiusX = std::min(calculatedSize.x - m_data.m_LW, m_data.m_BrOuterRadiusX);
	m_data.m_BrOuterRadiusY = std::min(calculatedSize.y - m_data.m_TW, m_data.m_BrOuterRadiusY);
	m_data.m_BlOuterRadiusX = std::min(calculatedSize.x - m_data.m_RW, m_data.m_BlOuterRadiusX);
	m_data.m_BlOuterRadiusY = std::min(calculatedSize.y - m_data.m_TW, m_data.m_BlOuterRadiusY);

	if (tlRadiusBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		Clamp1To1(m_data.m_TlOuterRadiusX, m_data.m_TlOuterRadiusY);
	}
	if (trRadiusBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		Clamp1To1(m_data.m_TrOuterRadiusX, m_data.m_TrOuterRadiusY);
	}
	if (brRadiusBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		Clamp1To1(m_data.m_BrOuterRadiusX, m_data.m_BrOuterRadiusY);
	}
	if (blRadiusBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
	{
		Clamp1To1(m_data.m_BlOuterRadiusX, m_data.m_BlOuterRadiusY);
	}
}

Vec4 CBuildingBlocks_BorderPolicy::GetBorderWidths() const
{
	return Vec4(m_data.m_TW, m_data.m_RW, m_data.m_BW, m_data.m_LW);
}

Vec4 CBuildingBlocks_BorderPolicy::GetLocalBorderWidths() const
{
	return Vec4(
		m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderTopWidth),
		m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderRightWidth),
		m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderBottomWidth),
		m_rSceneNode.GetField(EBuildingBlocksNumberField::BorderLeftWidth));
}

const SBuildingBlocks_CalculatedBorderData& CBuildingBlocks_BorderPolicy::GetCalculatedBorderData() const
{
	return m_data;
}

float CBuildingBlocks_BorderPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::BorderTopWidth:
		return m_rSceneNode.m_rDef->m_border.m_top.m_width;
	case EBuildingBlocksNumberField::BorderRightWidth:
		return m_rSceneNode.m_rDef->m_border.m_right.m_width;
	case EBuildingBlocksNumberField::BorderBottomWidth:
		return m_rSceneNode.m_rDef->m_border.m_bottom.m_width;
	case EBuildingBlocksNumberField::BorderLeftWidth:
		return m_rSceneNode.m_rDef->m_border.m_left.m_width;
	case EBuildingBlocksNumberField::BorderTopLeftRadius:
		return m_rSceneNode.m_rDef->m_border.m_topLeftRadius.m_radius.m_value;
	case EBuildingBlocksNumberField::BorderTopRightRadius:
		return m_rSceneNode.m_rDef->m_border.m_topRightRadius.m_radius.m_value;
	case EBuildingBlocksNumberField::BorderBottomRightRadius:
		return m_rSceneNode.m_rDef->m_border.m_bottomRightRadius.m_radius.m_value;
	case EBuildingBlocksNumberField::BorderBottomLeftRadius:
		return m_rSceneNode.m_rDef->m_border.m_bottomLeftRadius.m_radius.m_value;
	default:
		return 0.0f;
	}
}

int64 CBuildingBlocks_BorderPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksIntegerField::BorderBottomLeftRadiusBehavior:
		return m_rSceneNode.m_rDef->m_border.m_bottomLeftRadius.m_radius.m_behavior;
	case EBuildingBlocksIntegerField::BorderBottomRightRadiusBehavior:
		return m_rSceneNode.m_rDef->m_border.m_bottomRightRadius.m_radius.m_behavior;
	case EBuildingBlocksIntegerField::BorderTopLeftRadiusBehavior:
		return m_rSceneNode.m_rDef->m_border.m_topLeftRadius.m_radius.m_behavior;
	case EBuildingBlocksIntegerField::BorderTopRightRadiusBehavior:
		return m_rSceneNode.m_rDef->m_border.m_topRightRadius.m_radius.m_behavior;
	default:
		return 0;
	}
}

bool CBuildingBlocks_BorderPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer:
		return m_rSceneNode.m_rDef->m_border.m_bottomRightRadius.m_chamfer;
	case EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer:
		return m_rSceneNode.m_rDef->m_border.m_bottomLeftRadius.m_chamfer;
	case EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer:
		return m_rSceneNode.m_rDef->m_border.m_topLeftRadius.m_chamfer;
	case EBuildingBlocksBooleanField::EnableTopRightBorderChamfer:
		return m_rSceneNode.m_rDef->m_border.m_topRightRadius.m_chamfer;
	default:
		return false;
	}
}

const ColorB& CBuildingBlocks_BorderPolicy::GetColorField(EBuildingBlocksColorField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksColorField::BorderColorLeft:
		return m_leftColor;
	case EBuildingBlocksColorField::BorderColorRight:
		return m_rightColor;
	case EBuildingBlocksColorField::BorderColorTop:
		return m_topColor;
	case EBuildingBlocksColorField::BorderColorBottom:
		return m_bottomColor;
	default:
		return Bindings_GetInvalidColor();
	}
}
