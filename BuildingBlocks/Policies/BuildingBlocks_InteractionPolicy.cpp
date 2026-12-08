#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_InteractionPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

CBuildingBlocks_InteractionPolicy::CBuildingBlocks_InteractionPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_Interactions& rPolicyDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
{
}

bool CBuildingBlocks_InteractionPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksBooleanField::Disabled:
		return m_rSceneNode.m_rDef->m_interactions.m_disabled;
	case EBuildingBlocksBooleanField::InheritDisabledState:
		return m_rSceneNode.m_rDef->m_interactions.m_inheritDisabledState;
	case EBuildingBlocksBooleanField::InheritDownState:
		return m_rSceneNode.m_rDef->m_interactions.m_inheritDownState;
	case EBuildingBlocksBooleanField::InheritHoverState:
		return m_rSceneNode.m_rDef->m_interactions.m_inheritHoverState;
	case EBuildingBlocksBooleanField::InheritSelectedState:
		return m_rSceneNode.m_rDef->m_interactions.m_inheritSelectedState;
	case static_cast<EBuildingBlocksBooleanField::Enum>(47):
	{
		const SBuildingBlocks_WidgetBaseDef* pDef = m_rSceneNode.m_rDef;
		return pDef->m_interactions.m_canInteract || pDef->m_contextMenuPolicy.get() != nullptr;
	}
	case EBuildingBlocksBooleanField::PropagateInteractionStates:
		return m_rSceneNode.m_rDef->m_interactions.m_propagateInteractionStates;
	case EBuildingBlocksBooleanField::Selected:
		return m_rSceneNode.m_rDef->m_interactions.m_selected;
	default:
		return false;
	}
}

float CBuildingBlocks_InteractionPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (field == EBuildingBlocksNumberField::HitDetectionOffset)
	{
		return m_rSceneNode.m_rDef->m_interactions.m_hitDetectionOffset;
	}
	return 0.0f;
}
