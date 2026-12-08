#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PrimitivePolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_PrimitivePolicy::CBuildingBlocks_PrimitivePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_PrimitiveSettingsDef& rPolicyDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
{
}

float CBuildingBlocks_PrimitivePolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::PrimitiveInterferenceEffect:
	{
		if (const SBuildingBlocks_PrimitiveVisualState* pVisualState = m_rSceneNode.m_rDef->m_primitiveSettings.m_visualState.GetPtr())
		{
			return pVisualState->m_nInterferenceAmount;
		}
		return 0.0f;
	}
	case EBuildingBlocksNumberField::UStart:
		return m_rSceneNode.m_rDef->m_primitiveSettings.m_vUVStart.x;
	case EBuildingBlocksNumberField::VStart:
		return m_rSceneNode.m_rDef->m_primitiveSettings.m_vUVStart.y;
	case EBuildingBlocksNumberField::USize:
		return m_rSceneNode.m_rDef->m_primitiveSettings.m_vUVSize.x;
	case EBuildingBlocksNumberField::VSize:
		return m_rSceneNode.m_rDef->m_primitiveSettings.m_vUVSize.y;
	default:
		return 0.0f;
	}
}
