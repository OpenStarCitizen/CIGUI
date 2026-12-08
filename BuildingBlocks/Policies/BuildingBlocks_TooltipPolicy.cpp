#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_TooltipPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksTooltipEnvironment.h>
#include <ICIGUI/ICIGUI.h>
#include <algorithm>

CBuildingBlocks_TooltipPolicy::CBuildingBlocks_TooltipPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_TooltipPolicyDef& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_hoverStartTime(0)
	, m_tooltipPos(ZERO)
	, m_cachedTooltipPos(ZERO)
	, m_active(false)
	, m_defaultLocalizedString(rWidgetDef.m_text)
	, m_rWidgetDef(rWidgetDef)
	, m_isCursorOver(false)
{
}

bool CBuildingBlocks_TooltipPolicy::PrepareUpdate()
{
	IBuildingBlocksTooltipEnvironment* pTooltipEnv = m_pEnvironment->GetTooltipEnvironment();
	if (pTooltipEnv == nullptr)
	{
		return true;
	}

	if (m_isCursorOver)
	{
		const CLocString& tooltipText = m_rSceneNode->GetField(EBuildingBlocksLocalizationField::TooltipText);
		const CTimeValue deltaTime = CTimeValue(Bindings_GetServerTime()) - m_hoverStartTime;

		if (pTooltipEnv->GetTooltipCount() < 1 && !m_active && static_cast<float>(deltaTime.GetSecondsAsDouble()) > m_rWidgetDef.m_startDelay)
		{
			if (m_rWidgetDef.m_isLocal)
			{
				pTooltipEnv->InstantiateTooltip(
					m_canvas,
					tooltipText,
					m_rWidgetDef.m_shouldUseParentOffsets,
					m_rSceneNode->GetNamespace());
				m_active = true;
			}
			else
			{
				SQueuedExternalTooltip* pQueuedTooltip = new SQueuedExternalTooltip();
				if (pQueuedTooltip != nullptr)
				{
					pQueuedTooltip->m_canvas = m_rWidgetDef.m_canvas.GetRootStruct() != nullptr ? m_rWidgetDef.m_canvas : m_canvas;
					pQueuedTooltip->m_text = tooltipText;
					pQueuedTooltip->m_shouldUseParentOffsets = m_rWidgetDef.m_shouldUseParentOffsets;
					pQueuedTooltip->m_offset = Vec2_tpl<float>(m_rWidgetDef.m_positionOffset.x, m_rWidgetDef.m_positionOffset.y);
				}
				g_pCIGUI->RequestOpenExternalTooltip(pQueuedTooltip);
				m_active = true;
			}
		}
		else if (m_active)
		{
			const float maxDelay = std::max(0.0f, m_rWidgetDef.m_startDelay);
			if (m_rWidgetDef.m_duration > 0.0f && static_cast<float>(deltaTime.GetSecondsAsDouble()) > (maxDelay + m_rWidgetDef.m_duration))
			{
				if (m_rWidgetDef.m_isLocal)
				{
					pTooltipEnv->TerminateTooltip();
				}
				else
				{
					g_pCIGUI->RequestCloseExternalTooltip();
				}
				m_isCursorOver = false;
				m_active = false;
			}
		}
	}
	else if (m_active)
	{
		if (m_rWidgetDef.m_isLocal)
		{
			pTooltipEnv->TerminateTooltip();
		}
		else
		{
			g_pCIGUI->RequestCloseExternalTooltip();
		}
		m_active = false;
	}

	if (m_active)
	{
		pTooltipEnv->UpdateTooltipPos(m_tooltipPos);
	}

	return true;
}

void CBuildingBlocks_TooltipPolicy::TerminateActiveTooltip()
{
	if (m_active)
	{
		if (m_rWidgetDef.m_isLocal)
		{
			if (IBuildingBlocksTooltipEnvironment* pTooltipEnv = m_pEnvironment->GetTooltipEnvironment())
			{
				pTooltipEnv->TerminateTooltip();
				m_active = false;
				return;
			}
		}
		else
		{
			g_pCIGUI->RequestCloseExternalTooltip();
		}
		m_active = false;
	}
}

void CBuildingBlocks_TooltipPolicy::UpdateCursorPos(const Vec2_tpl<float>& cursorPos)
{
	m_tooltipPos = cursorPos;
	m_tooltipPos.x += m_rWidgetDef.m_positionOffset.x;
	m_tooltipPos.y += m_rWidgetDef.m_positionOffset.y;
}

void CBuildingBlocks_TooltipPolicy::UpdateTooltipLabel()
{
	if (m_isCursorOver && m_active)
	{
		if (IBuildingBlocksTooltipEnvironment* pTooltipEnv = m_pEnvironment->GetTooltipEnvironment())
		{
			pTooltipEnv->UpdateTooltipLabel(m_rSceneNode->GetField(EBuildingBlocksLocalizationField::TooltipText));
		}
	}
}

void CBuildingBlocks_TooltipPolicy::SetCursorOver(bool bCursorOver)
{
	if (m_canvas.GetRootStruct() == nullptr)
	{
		if (m_rWidgetDef.m_canvas.GetRootStruct() != nullptr)
		{
			m_canvas = m_rWidgetDef.m_canvas;
		}
		else
		{
			IBuildingBlocksTooltipEnvironment* pTooltipEnv = m_pEnvironment->GetTooltipEnvironment();
			if (pTooltipEnv == nullptr)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] : Requested Tooltip ('%s'), but canvas could not be instantiated due to no TooltipEnvironment!",
					m_rWidgetDef.m_text.c_str());
				return;
			}

			const DataCoreRecordRef<SBuildingBlocks_CanvasDef> pCanvas = pTooltipEnv->GetTooltipDefaultCanvas();
			if (pCanvas.GetRootStruct() == nullptr)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] : Requested Tooltip ('%s'), but canvas could not be instantiated due to TooltipEnvironment having no default Canvas set!",
					m_rWidgetDef.m_text.c_str());
				return;
			}

			m_canvas = pCanvas;
		}
	}

	if (bCursorOver)
	{
		m_isCursorOver = true;
		m_hoverStartTime = CTimeValue(Bindings_GetServerTime());
	}
	else
	{
		m_isCursorOver = false;
		m_hoverStartTime = CTimeValue(int64(-1));
	}
}

const CLocString& CBuildingBlocks_TooltipPolicy::GetLocalizationField(EBuildingBlocksLocalizationField::Enum field) const
{
	if (field == EBuildingBlocksLocalizationField::TooltipText)
	{
		return m_defaultLocalizedString;
	}
	return Bindings_GetInvalidLocalization();
}
