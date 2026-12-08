#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"

#include "BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GridPackContainerPolicy.h"
#include "Defs/BuildingBlocksTimingFunctions_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>

CBuildingBlocks_LayoutItemCommonPolicy::CBuildingBlocks_LayoutItemCommonPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_targetPosition(ZERO)
	, m_originPosition(ZERO)
	, m_pWidgetDef(nullptr)
	, m_startTime(0LL)
	, m_isInitialized(false)
	, m_done(true)
{
}

CBuildingBlocks_LayoutItemCommonPolicy::CBuildingBlocks_LayoutItemCommonPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_LayoutItemCommon& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_targetPosition(ZERO)
	, m_originPosition(ZERO)
	, m_pWidgetDef(&rWidgetDef)
	, m_startTime(0LL)
	, m_isInitialized(false)
	, m_done(true)
{
	OrderChanged(rWidgetDef.m_order);
}

int64 CBuildingBlocks_LayoutItemCommonPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	if (field == EBuildingBlocksIntegerField::LayoutDisplayOrder && m_pWidgetDef != nullptr)
	{
		return m_pWidgetDef->m_order;
	}
	return 0;
}

float CBuildingBlocks_LayoutItemCommonPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (field == EBuildingBlocksNumberField::LayoutTransitionDelay)
	{
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_transitionDelay : 0.0f;
	}
	if (field == EBuildingBlocksNumberField::LayoutTransitionDuration)
	{
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_transitionDuration : 0.0f;
	}
	return 0.0f;
}

void CBuildingBlocks_LayoutItemCommonPolicy::SetLayoutPosition(const Vec3_tpl<float>& rTargetPosition)
{
	const float duration = m_rSceneNode.GetField(EBuildingBlocksNumberField::LayoutTransitionDuration);
	if (duration <= 0.0f)
	{
		m_rSceneNode.SetLayoutPosition(rTargetPosition);
	}
	else if (m_targetPosition != rTargetPosition)
	{
		m_originPosition = m_rSceneNode.GetLayoutPosition();
		m_targetPosition = rTargetPosition;
		if (m_originPosition != m_targetPosition && duration > 0.0f && m_isInitialized)
		{
			m_done = false;
			m_startTime = CTimeValue(Bindings_GetServerTime());
			m_rSceneNode.EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(2));
		}
		else
		{
			m_done = true;
			m_rSceneNode.SetLayoutPosition(m_targetPosition);
		}
	}
	m_isInitialized = true;
}

bool CBuildingBlocks_LayoutItemCommonPolicy::IncrementTransition()
{
	if (m_done)
	{
		return false;
	}

	const float duration = m_rSceneNode.GetField(EBuildingBlocksNumberField::LayoutTransitionDuration);
	const float delay = m_rSceneNode.GetField(EBuildingBlocksNumberField::LayoutTransitionDelay);
	const CTimeValue currTime(Bindings_GetServerTime());
	const float elapsedTime = static_cast<float>((currTime - m_startTime).GetSecondsAsDouble());

	if (duration <= 0.0f || elapsedTime >= delay + duration)
	{
		m_rSceneNode.SetLayoutPosition(m_targetPosition);
		m_done = true;
		return false;
	}

	if (elapsedTime < delay)
	{
		return true;
	}

	const float progress = (elapsedTime - delay) / duration;
	Vec3_tpl<float> newPosition;
	if (const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction = (m_pWidgetDef != nullptr) ? m_pWidgetDef->m_timingFunction.GetPtr() : nullptr)
	{
		newPosition.x = pTimingFunction->GetValue(m_originPosition.x, m_targetPosition.x, progress);
		newPosition.y = pTimingFunction->GetValue(m_originPosition.y, m_targetPosition.y, progress);
		newPosition.z = pTimingFunction->GetValue(m_originPosition.z, m_targetPosition.z, progress);
	}
	else
	{
		newPosition.x = m_originPosition.x + (m_targetPosition.x - m_originPosition.x) * progress;
		newPosition.y = m_originPosition.y + (m_targetPosition.y - m_originPosition.y) * progress;
		newPosition.z = m_originPosition.z + (m_targetPosition.z - m_originPosition.z) * progress;
	}

	m_rSceneNode.SetLayoutPosition(newPosition);
	return true;
}

void CBuildingBlocks_LayoutItemCommonPolicy::OrderChanged(int64 order)
{
	if (order != 0)
	{
		if (CBuildingBlocks_SceneNode* pParentNode = m_rSceneNode.m_parentNode)
		{
			if (CBuildingBlocks_FlexContainerPolicy* pFlexPolicy = pParentNode->QueryPolicy<CBuildingBlocks_FlexContainerPolicy>())
			{
				pFlexPolicy->SetRequiresSort(true);
			}
			if (CBuildingBlocks_GridPackContainerPolicy* pGridPackPolicy = pParentNode->QueryPolicy<CBuildingBlocks_GridPackContainerPolicy>())
			{
				pGridPackPolicy->SetRequiresSort(true);
			}
		}
	}
}
