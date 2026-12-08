#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_RadialTransformPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_RadialTransformPolicy::CBuildingBlocks_RadialTransformPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_RadialTransform& rPolicyDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
{
}

float CBuildingBlocks_RadialTransformPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (field == EBuildingBlocksNumberField::ConicSlantFactor)
	{
		return m_rSceneNode.m_rDef->m_radialTransform.m_conicSlantFactor;
	}
	if (field == EBuildingBlocksNumberField::RadialTransformMultiplier)
	{
		return m_rSceneNode.m_rDef->m_radialTransform.m_transformMultiplier;
	}
	return 0.0f;
}

int64 CBuildingBlocks_RadialTransformPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	if (field == EBuildingBlocksIntegerField::CurvatureAxis)
	{
		return static_cast<int64>(m_rSceneNode.m_rDef->m_radialTransform.m_curvatureAxis);
	}
	if (field == EBuildingBlocksIntegerField::RadialPolyResolution)
	{
		return static_cast<int64>(m_rSceneNode.m_rDef->m_radialTransform.m_polyResolution);
	}
	return 0;
}

bool CBuildingBlocks_RadialTransformPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	return field == EBuildingBlocksBooleanField::MouseTestRadialShape
		&& m_rSceneNode.m_rDef->m_radialTransform.m_mouseTestShape;
}
