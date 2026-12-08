#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_DropTargetItemPolicy.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/IBindingsVariableService.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksDropTargetPolicy.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <ICIGUI/IUIAudioComponent.h>
#include <cmath>

CBuildingBlocks_DropTargetItemPolicy::CBuildingBlocks_DropTargetItemPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_DraggableBasePolicy(rSceneNode, rEnvironment)
	, m_pDropTargetItemDef(nullptr)
	, m_currentDropTargetTransform(IDENTITY)
	, m_pDragProxy(nullptr)
	, m_currentDropTargetId(0xFFFFu)
	, m_originalDropTargetId(0xFFFFu)
	, m_currentOrderIndex(0xFFFFu)
	, m_originalOrderIndex(0xFFFFu)
	, m_deleteProxy(false)
	, m_transformIsRelative(false)
{
}

CBuildingBlocks_DropTargetItemPolicy::CBuildingBlocks_DropTargetItemPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_DropTargetItem& rWidgetDef)
	: CBuildingBlocks_DraggableBasePolicy(rSceneNode, rEnvironment, rWidgetDef)
	, m_pDropTargetItemDef(&rWidgetDef)
	, m_currentDropTargetTransform(IDENTITY)
	, m_pDragProxy(nullptr)
	, m_currentDropTargetId(0xFFFFu)
	, m_originalDropTargetId(0xFFFFu)
	, m_currentOrderIndex(0xFFFFu)
	, m_originalOrderIndex(0xFFFFu)
	, m_deleteProxy(false)
	, m_transformIsRelative(false)
{
	if (!rWidgetDef.m_currentDropTargetIdVariable.m_bindingName.empty())
	{
		m_currentDropTargetIdURL = Bindings_CreateRelativePathURL(m_rSceneNode.GetNamespace(), rWidgetDef.m_currentDropTargetIdVariable.m_bindingName.c_str());
	}
	if (!rWidgetDef.m_orderIndexVariable.m_bindingName.empty())
	{
		m_currentOrderIndexURL = Bindings_CreateRelativePathURL(m_rSceneNode.GetNamespace(), rWidgetDef.m_orderIndexVariable.m_bindingName.c_str());
	}
	m_pDragProxyDef = rWidgetDef.m_dragProxy;
	m_transformIsRelative = rWidgetDef.m_transformIsRelative;
	if (!rWidgetDef.m_dragXPosURL.empty())
	{
		m_currentDragXPosURL = Bindings_CreateRelativePathURL(m_rSceneNode.GetNamespace(), rWidgetDef.m_dragXPosURL.c_str());
	}
	if (!rWidgetDef.m_dragYPosURL.empty())
	{
		m_currentDragYPosURL = Bindings_CreateRelativePathURL(m_rSceneNode.GetNamespace(), rWidgetDef.m_dragYPosURL.c_str());
	}
}

bool CBuildingBlocks_DropTargetItemPolicy::PrepareUpdate()
{
	if (m_isDragging)
	{
		const IEntityPtr userPtr = m_pEnvironment->GetHostPtr();
		const Vec2 cachedCursorPos = m_pEnvironment->GetCachedCursorPos();
		const Vec3 cursorPos(cachedCursorPos.x, cachedCursorPos.y, 0.0f);
		if (m_pDraggableBaseDef != nullptr && m_pDraggableBaseDef->m_cursorSpeedSoundTag.GetRootStruct() != nullptr)
		{
			float cursorSpeed = 0.0f;
			if (m_dragPosition.x != cursorPos.x || m_dragPosition.y != cursorPos.y)
			{
				const float dx = cursorPos.x - m_dragPosition.x;
				const float dy = cursorPos.y - m_dragPosition.y;
				cursorSpeed = std::sqrt(dx * dx + dy * dy);
			}
			m_rSceneNode.SetAudioParameter(m_pDraggableBaseDef->m_cursorSpeedSoundTag, cursorSpeed);
		}
		m_dragPosition = cursorPos + m_dragOffset;
		OnMoveDrag(cursorPos, userPtr);
	}
	if (m_deleteProxy)
	{
		CBuildingBlocks_SceneNode::DeleteNode(m_pDragProxy);
		if (IBuildingBlocksFlashService* pFlashService = m_pEnvironment->GetFlashService())
		{
			pFlashService->FlushDestroyList();
		}
		m_deleteProxy = false;
	}
	return true;
}

void CBuildingBlocks_DropTargetItemPolicy::OnPreStartDrag(const Vec3& cursorPos, IEntityPtr userPtr)
{
	if (const SBuildingBlocks_WidgetBaseDef* pDragProxyDef = m_pDragProxyDef.get())
	{
		CreateDragProxy(*pDragProxyDef);
		if (m_pDragProxy != nullptr)
		{
			m_pDragProxy->SetLocalPosition(GetTransformedDragPos());
		}
		std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> allTargets;
		if (CBuildingBlocks_SceneNode* pRootNode = m_pEnvironment->GetRootNode())
		{
			pRootNode->ForEachChild(
				[&allTargets](CBuildingBlocks_SceneNode* pNode) -> bool
				{
					allTargets.push_back(pNode);
					return true;
				},
				true);
		}
		EvaluateDropTargets(allTargets, cursorPos, userPtr);
		if (m_pDropTargetItemDef != nullptr && m_pDropTargetItemDef->m_reorderSoundTag.GetRootStruct() != nullptr)
		{
			m_originalDropTargetId = m_currentDropTargetId;
			if (const CBuildingBlocks_LayoutItemCommonPolicy* pLayoutItemCommon = m_rSceneNode.QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
			{
				m_originalOrderIndex = static_cast<uint16>(pLayoutItemCommon->GetSceneNode().GetField(EBuildingBlocksIntegerField::LayoutDisplayOrder));
			}
		}
	}
}

void CBuildingBlocks_DropTargetItemPolicy::OnMoveDrag(const Vec3& cursorPos, IEntityPtr userPtr)
{
	if (m_pDragProxy != nullptr)
	{
		m_pDragProxy->SetLocalPosition(GetTransformedDragPos());
	}
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> allTargets;
	if (CBuildingBlocks_SceneNode* pRootNode = m_pEnvironment->GetRootNode())
	{
		pRootNode->ForEachChild(
			[&allTargets](CBuildingBlocks_SceneNode* pNode) -> bool
			{
				allTargets.push_back(pNode);
				return true;
			},
			true);
	}
	EvaluateDropTargets(allTargets, cursorPos, userPtr);
	if (m_currentDragXPosURL.IsValid() || m_currentDragYPosURL.IsValid())
	{
		if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
		{
			const Vec3 localCursorPos = m_currentDropTargetTransform.GetInverted() * cursorPos;
			if (m_currentDragXPosURL.IsValid())
			{
				pVariableService->RequestModifyVariable(m_currentDragXPosURL, userPtr, localCursorPos.x);
			}
			if (m_currentDragYPosURL.IsValid())
			{
				pVariableService->RequestModifyVariable(m_currentDragYPosURL, userPtr, localCursorPos.y);
			}
		}
	}
}

void CBuildingBlocks_DropTargetItemPolicy::OnPreStopDrag(const Vec3& cursorPos, IEntityPtr userPtr)
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> allTargets;
	if (CBuildingBlocks_SceneNode* pRootNode = m_pEnvironment->GetRootNode())
	{
		pRootNode->ForEachChild(
			[&allTargets](CBuildingBlocks_SceneNode* pNode) -> bool
			{
				allTargets.push_back(pNode);
				return true;
			},
			true);
	}
	EvaluateDropTargets(allTargets, cursorPos, userPtr);
	for (CBuildingBlocks_SceneNode* pTargetNode : allTargets)
	{
		if (IBuildingBlocksDropTargetPolicy* pDropTargetPolicy = pTargetNode->GetDropTargetPolicy())
		{
			pDropTargetPolicy->Undrag();
		}
	}
	if (m_pDropTargetItemDef != nullptr
		&& m_pDropTargetItemDef->m_reorderSoundTag.GetRootStruct() != nullptr
		&& (m_currentDropTargetId != m_originalDropTargetId || m_currentOrderIndex != m_originalOrderIndex))
	{
		if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
		{
			pAudioService->TriggerEvent(m_pDropTargetItemDef->m_reorderSoundTag.GetRootStruct()->tag);
		}
	}
	m_deleteProxy = true;
}

void CBuildingBlocks_DropTargetItemPolicy::OnPostStopDrag(const Vec3& cursorPos, IEntityPtr userPtr)
{
	m_currentDropTargetId = 0xFFFFu;
	m_originalDropTargetId = 0xFFFFu;
	m_currentOrderIndex = 0xFFFFu;
	m_originalOrderIndex = 0xFFFFu;
}

void CBuildingBlocks_DropTargetItemPolicy::OnCancelDrag()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> allTargets;
	if (CBuildingBlocks_SceneNode* pRootNode = m_pEnvironment->GetRootNode())
	{
		pRootNode->ForEachChild(
			[&allTargets](CBuildingBlocks_SceneNode* pNode) -> bool
			{
				allTargets.push_back(pNode);
				return true;
			},
			true);
	}
	for (CBuildingBlocks_SceneNode* pTargetNode : allTargets)
	{
		if (IBuildingBlocksDropTargetPolicy* pDropTargetPolicy = pTargetNode->GetDropTargetPolicy())
		{
			pDropTargetPolicy->Undrag();
		}
	}
	m_deleteProxy = true;
	m_currentDropTargetId = 0xFFFFu;
	m_originalDropTargetId = 0xFFFFu;
	m_currentOrderIndex = 0xFFFFu;
	m_originalOrderIndex = 0xFFFFu;
}

bool CBuildingBlocks_DropTargetItemPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	if (field != EBuildingBlocksBooleanField::CenterDragProxyOnCursor)
	{
		return false;
	}
	return m_pDropTargetItemDef == nullptr || m_pDropTargetItemDef->m_centerOnCursor;
}

Vec3 CBuildingBlocks_DropTargetItemPolicy::GetTransformedDragPos() const
{
	const Vec3 dragPos = m_rSceneNode.GetField(EBuildingBlocksBooleanField::CenterDragProxyOnCursor)
		? (m_dragPosition - m_dragCenterOffset)
		: m_dragPosition;
	if (CBuildingBlocks_SceneNode* pOverlayNode = m_pEnvironment->GetOverlayNode())
	{
		Vec3 localPos(NAN, NAN, NAN);
		if (pOverlayNode->GetCanvasToLocalCoordinates(dragPos, localPos))
		{
			return localPos;
		}
	}
	return dragPos;
}

void CBuildingBlocks_DropTargetItemPolicy::CreateDragProxy(const SBuildingBlocks_WidgetBaseDef& rDragProxyDef)
{
	if (m_pDragProxy == nullptr)
	{
		m_pDragProxy = m_pEnvironment->CreateNode(
			rDragProxyDef,
			m_pEnvironment->GetOverlayNode(),
			m_rSceneNode.GetNamespace(),
			static_cast<IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures>(1));
		if (m_pDragProxy != nullptr)
		{
			m_pDragProxy->SetField(EBuildingBlocksBooleanField::AffectsLayout, false, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksBooleanField::AffectsAutosize, false, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksNumberField::PivotX, 0.0f, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksNumberField::PivotY, 0.0f, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksNumberField::PivotZ, 0.0f, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksNumberField::AnchorX, 0.0f, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksNumberField::AnchorY, 0.0f, EFieldModifyReason::Styles);
			m_pDragProxy->SetField(EBuildingBlocksNumberField::AnchorZ, 0.0f, EFieldModifyReason::Styles);
			m_pDragProxy->SetLocalPosition(GetTransformedDragPos());
			m_pDragProxy->PrepareUpdate(true);
			m_pDragProxy->Update(true);
			const Vec3 size = m_pDragProxy->GetSize();
			const Vec3 scale = m_pDragProxy->GetScale(ESceneNodeCoordinateSpace::Canvas);
			m_dragCenterOffset.x = scale.x * size.x * 0.5f + m_dragOffset.x;
			m_dragCenterOffset.y = scale.y * size.y * 0.5f + m_dragOffset.y;
			m_dragCenterOffset.z = scale.z * size.z * 0.5f + m_dragOffset.z;
		}
	}
}

void CBuildingBlocks_DropTargetItemPolicy::SetCurrentDropTargetId(uint16 dropTargetId, IEntityPtr userPtr)
{
	if (m_pDragProxy != nullptr)
	{
		if (m_currentDropTargetId == 0xFFFFu)
		{
			if (dropTargetId != 0xFFFFu)
			{
				m_pDragProxy->AddTag(gEnv->pTagDatabase->GetTagFromGUID("d0d50165-8f93-42fd-b3ca-da52f9209993"));
			}
		}
		else if (dropTargetId == 0xFFFFu)
		{
			m_pDragProxy->RemoveTag(gEnv->pTagDatabase->GetTagFromGUID("d0d50165-8f93-42fd-b3ca-da52f9209993"));
		}
	}
	m_currentDropTargetId = dropTargetId;
	if (m_currentDropTargetIdURL.IsValid())
	{
		if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_currentDropTargetIdURL, userPtr, static_cast<int64>(m_currentDropTargetId), true);
		}
	}
}

void CBuildingBlocks_DropTargetItemPolicy::SetCurrentOrderIndex(uint16 orderIndex, IEntityPtr userPtr)
{
	m_currentOrderIndex = orderIndex;
	if (m_pDropTargetItemDef != nullptr
		&& m_pDropTargetItemDef->m_reorderSoundTag.GetRootStruct() != nullptr
		&& m_currentOrderIndex != 0xFFFFu)
	{
		if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
		{
			pAudioService->TriggerEvent(m_pDropTargetItemDef->m_reorderSoundTag.GetRootStruct()->tag);
		}
	}
	if (m_currentOrderIndexURL.IsValid())
	{
		if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_currentOrderIndexURL, userPtr, static_cast<int64>(m_currentOrderIndex), true);
		}
	}
}

void CBuildingBlocks_DropTargetItemPolicy::EvaluateDropTargets(
	const std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& allTargets,
	const Vec3& cursorPos,
	IEntityPtr userPtr)
{
	std::vector<const CBuildingBlocks_SceneNode*, TempAllocator<const CBuildingBlocks_SceneNode*>> activeTargets;
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> sortedTargets;
	for (CBuildingBlocks_SceneNode* pTarget : allTargets)
	{
		sortedTargets.push_back(pTarget);
	}
	CBuildingBlocks_SceneNode::SortSceneNodesByLayers(sortedTargets);

	bool doesBlockCursorOver = false;
	for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = sortedTargets.rbegin();
		it != sortedTargets.rend();
		++it)
	{
		CBuildingBlocks_SceneNode* pTargetNode = *it;
		if (IBuildingBlocksDropTargetPolicy* pDropTargetPolicy = pTargetNode->GetDropTargetPolicy())
		{
			if (!doesBlockCursorOver && pTargetNode->HasAllBoolFlags(0x200006u) && pTargetNode->HasBoolFlag(1u))
			{
				pDropTargetPolicy->Drag(cursorPos, m_rSceneNode.GetNamespace());
				activeTargets.push_back(pTargetNode);
				doesBlockCursorOver = pTargetNode->DoesBlockCursorOver();
			}
			else
			{
				pDropTargetPolicy->Undrag();
			}
		}
	}

	const CBuildingBlocks_SceneNode* pSelectedTarget = nullptr;
	IBuildingBlocksDropTargetPolicy* pSelectedPolicy = nullptr;
	for (const CBuildingBlocks_SceneNode* pActiveTarget : activeTargets)
	{
		IBuildingBlocksDropTargetPolicy* pPolicy = const_cast<CBuildingBlocks_SceneNode*>(pActiveTarget)->GetDropTargetPolicy();
		if (pPolicy != nullptr && !pPolicy->GetIsSuspended())
		{
			pSelectedTarget = pActiveTarget;
			pSelectedPolicy = pPolicy;
			break;
		}
	}

	if (pSelectedPolicy != nullptr)
	{
		const uint16 dropTargetId = pSelectedPolicy->GetDropTargetId();
		const uint16 orderIndex = pSelectedPolicy->GetOrderIndex();
		if (m_currentOrderIndex != orderIndex)
		{
			SetCurrentOrderIndex(orderIndex, userPtr);
		}
		if (m_currentDropTargetId != dropTargetId)
		{
			SetCurrentDropTargetId(dropTargetId, userPtr);
			if (m_transformIsRelative)
			{
				m_currentDropTargetTransform = pSelectedTarget->CreateTransform();
			}
		}
	}
	else
	{
		if (m_currentOrderIndex != 0xFFFFu)
		{
			SetCurrentOrderIndex(0xFFFFu, userPtr);
		}
		if (m_currentDropTargetId != 0xFFFFu)
		{
			SetCurrentDropTargetId(0xFFFFu, userPtr);
		}
	}
}
