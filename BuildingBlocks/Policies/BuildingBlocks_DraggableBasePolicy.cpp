#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_DraggableBasePolicy.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksTrigger_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariableService.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IUIAudioComponent.h>

Vec3 CBuildingBlocks_DraggableBasePolicy::GetDragPosition() const
{
	return m_dragPosition;
}

bool CBuildingBlocks_DraggableBasePolicy::GetIsDragging() const
{
	return m_isDragging;
}

void CBuildingBlocks_DraggableBasePolicy::HandleButtonDown(const Vec3& cursorPos, IEntityPtr userPtr)
{
	m_originCursorPos = cursorPos;
	m_dragOffset = m_rSceneNode.GetTranslation(ESceneNodeCoordinateSpace::Canvas) - cursorPos;
	const Vec3 size = m_rSceneNode.GetSize();
	const Vec3 translation = m_rSceneNode.GetTranslation(ESceneNodeCoordinateSpace::Canvas);
	m_dragCenterOffset = translation + (size * 0.5f) - cursorPos;
}

void CBuildingBlocks_DraggableBasePolicy::HandleCursorMove(const Vec3& cursorPos, IEntityPtr userPtr)
{
	if (!m_isDragging && m_rSceneNode.GetIsLeftClicked())
	{
		if ((cursorPos - m_originCursorPos).GetLengthSquared() > 400.0f)
		{
			StartDrag(cursorPos, userPtr);
		}
	}
}

void CBuildingBlocks_DraggableBasePolicy::HandleButtonUp(const Vec3& cursorPos, IEntityPtr userPtr)
{
	if (m_isDragging)
	{
		OnPreStopDrag(cursorPos, userPtr);
		DragTerminatedImpl(userPtr);
		OnPostStopDrag(cursorPos, userPtr);
		m_isDragging = false;
	}
}

void CBuildingBlocks_DraggableBasePolicy::HandleClearCursor(IEntityPtr userPtr)
{
	if (m_isDragging)
	{
		DragTerminatedImpl(userPtr);
		OnCancelDrag();
	}
	m_isDragging = false;
}

void CBuildingBlocks_DraggableBasePolicy::StartDrag(const Vec3& cursorPos, IEntityPtr userPtr)
{
	m_isDragging = true;
	m_dragPosition = cursorPos + m_dragOffset;
	m_rSceneNode.AddTag(gEnv->pTagDatabase->GetTagFromGUID("5f18d5a9-042a-483b-93d1-072bfc5d0b50"));
	m_rSceneNode.UpdateStyles();
	OnPreStartDrag(cursorPos, userPtr);
	if (m_pDraggableBaseDef != nullptr)
	{
		if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
		{
			if (const SDCTag* pTag = m_pDraggableBaseDef->m_dragStartSoundTag.GetRootStruct())
			{
				pAudioService->TriggerEvent(pTag->tag);
			}
		}
		if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
		{
			for (const DataCoreOptional<SBuildingBlocks_TriggerBaseDef>& rTrigger : m_pDraggableBaseDef->m_onDragStart)
			{
				if (const SBuildingBlocks_TriggerBaseDef* pTrigger = rTrigger.get())
				{
					const CBindingsURL triggerURL = Bindings_CreateRelativePathURL(m_rSceneNode.GetNamespace(), pTrigger->GetTargetName());
					pVariableService->CallTrigger(triggerURL, userPtr, "", false);
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_Interactions)
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							"[BuildingBlocks] '%s' : Requested drag start trigger '%s'",
							m_rSceneNode.m_rDef->m_name.c_str(),
							triggerURL.GetDebugName().c_str());
					}
				}
			}
		}
	}
	OnPostStartDrag(cursorPos, userPtr);
}

void CBuildingBlocks_DraggableBasePolicy::DragTerminatedImpl(IEntityPtr userPtr)
{
	if (m_pDraggableBaseDef != nullptr)
	{
		if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
		{
			if (m_pDraggableBaseDef->m_cursorSpeedSoundTag.GetRootStruct() != nullptr)
			{
				m_rSceneNode.SetAudioParameter(m_pDraggableBaseDef->m_cursorSpeedSoundTag, 0.0f);
			}
			if (const SDCTag* pTag = m_pDraggableBaseDef->m_dragEndSoundTag.GetRootStruct())
			{
				pAudioService->TriggerEvent(pTag->tag);
			}
		}
		if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
		{
			for (const DataCoreOptional<SBuildingBlocks_TriggerBaseDef>& rTrigger : m_pDraggableBaseDef->m_onDragEnd)
			{
				if (const SBuildingBlocks_TriggerBaseDef* pTrigger = rTrigger.get())
				{
					const CBindingsURL triggerURL = Bindings_CreateRelativePathURL(m_rSceneNode.GetNamespace(), pTrigger->GetTargetName());
					pVariableService->CallTrigger(triggerURL, userPtr, "", false);
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_Interactions)
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							"[BuildingBlocks] '%s' : Requested drag end trigger '%s'",
							m_rSceneNode.m_rDef->m_name.c_str(),
							triggerURL.GetDebugName().c_str());
					}
				}
			}
		}
	}
	m_rSceneNode.RemoveTag(gEnv->pTagDatabase->GetTagFromGUID("5f18d5a9-042a-483b-93d1-072bfc5d0b50"));
}
