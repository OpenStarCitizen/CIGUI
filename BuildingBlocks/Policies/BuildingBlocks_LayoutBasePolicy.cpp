#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.h"

#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>
#include <CryCore/Assert/CigAssert.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksDropTargetPolicy.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <ICIGUI/IBuildingBlocksScrollPolicy.h>
#include <algorithm>
#include <cfloat>

CBuildingBlocks_LayoutBasePolicy::CBuildingBlocks_LayoutBasePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_LayoutPolicyBase& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_orderTimer(0LL)
	, m_layoutBounds(AABB::RESET)
	, m_stampIdx(static_cast<uint16>(-1))
	, m_pendingStampIdx(static_cast<uint16>(-1))
	, m_stampOrderIdx(static_cast<uint16>(-1))
	, m_requiresSort(false)
	, m_orderPending(false)
	, m_deleteStamp(false)
{
	CheckRequiresSort();
}

bool CBuildingBlocks_LayoutBasePolicy::PrepareUpdate()
{
	if (m_deleteStamp)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (pChild->m_rDef->m_index == m_stampIdx)
			{
				CBuildingBlocks_SceneNode::DeleteNode(pChild);
				if (IBuildingBlocksFlashService* pFlashService = m_pEnvironment->GetFlashService())
				{
					pFlashService->FlushDestroyList();
				}
				break;
			}
		}
		m_stampIdx = static_cast<uint16>(-1);
		m_deleteStamp = false;
	}

	if (m_orderPending)
	{
		const CTimeValue currTime(Bindings_GetServerTime());
		const float elapsed = static_cast<float>((currTime - m_orderTimer).GetSecondsAsDouble());
		if (elapsed >= 0.3f)
		{
			m_stampOrderIdx = m_pendingStampIdx;
			m_rSceneNode.SetDirty(0x400u, false);
			m_pendingStampIdx = static_cast<uint16>(-1);
			m_orderPending = false;
		}
	}

	return false;
}

void CBuildingBlocks_LayoutBasePolicy::SetRequiresSort(bool requiresSort)
{
	m_requiresSort = requiresSort;
	m_rSceneNode.SetDirty(0x400u, false);
}

AABB_tpl<float> CBuildingBlocks_LayoutBasePolicy::GetTotalBounds() const
{
	return m_layoutBounds;
}

uint16 CBuildingBlocks_LayoutBasePolicy::GetStampOrderIndex() const
{
	return m_stampOrderIdx;
}

void CBuildingBlocks_LayoutBasePolicy::CreateDragStamp(
	const SBuildingBlocks_WidgetBaseDef& rStampDef,
	const CBindingsURL& rNamespace)
{
	ProcessLayout(0);
	CaptureItemBounds();
	if (m_stampIdx == static_cast<uint16>(-1) && rStampDef.m_index != static_cast<uint16>(-1))
	{
		if (CBuildingBlocks_SceneNode* pStampNode = m_pEnvironment->CreateNode(
			&rStampDef,
			&m_rSceneNode,
			&rNamespace,
			static_cast<IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures>(1)))
		{
			pStampNode->PrepareUpdate(true);
			pStampNode->Update(true);
		}
		m_stampIdx = rStampDef.m_index;
	}
}

void CBuildingBlocks_LayoutBasePolicy::MoveDragStamp(const Vec3_tpl<float>& cursorPos)
{
	if (m_stampIdx == static_cast<uint16>(-1))
	{
		return;
	}

	uint16 reorderIdx = m_itemBoundsCapture.empty() ? 0 : static_cast<uint16>(-1);

	Vec3_tpl<float> scrollOffset(ZERO);
	if (IBuildingBlocksScrollPolicy* pScrollPolicy = m_rSceneNode.GetScrollPolicy())
	{
		scrollOffset = pScrollPolicy->GetOffsets();
	}

	for (size_t idx = 0; idx < m_itemBoundsCapture.size(); ++idx)
	{
		const SItemBoundsCaptureItem& item = m_itemBoundsCapture[idx];
		const Vec4_tpl<float> newBounds(
			item.m_bounds.x - scrollOffset.x,
			item.m_bounds.y - scrollOffset.y,
			item.m_bounds.z,
			item.m_bounds.w);

		if (cursorPos.x >= newBounds.x
			&& newBounds.x + newBounds.z >= cursorPos.x
			&& cursorPos.y >= newBounds.y
			&& newBounds.y + newBounds.w >= cursorPos.y)
		{
			if (!item.m_isDropTarget)
			{
				UnsetPendingReorder();
				m_stampOrderIdx = GetReorderIndexFromBounds(newBounds, cursorPos, static_cast<uint16>(idx));
				m_rSceneNode.SetDirty(0x400u, false);
				return;
			}

			const float insetX = newBounds.z * 0.2f;
			const float insetY = newBounds.w * 0.2f;
			const float innerX = newBounds.x + insetX;
			const float innerY = newBounds.y + insetY;
			const float innerW = newBounds.z - 2.0f * insetX;
			const float innerH = newBounds.w - 2.0f * insetY;

			if (cursorPos.x >= innerX
				&& innerX + innerW >= cursorPos.x
				&& cursorPos.y >= innerY
				&& innerY + innerH >= cursorPos.y)
			{
				UnsetPendingReorder();
				return;
			}

			reorderIdx = GetReorderIndexFromBounds(newBounds, cursorPos, static_cast<uint16>(idx));
		}
	}

	if (reorderIdx == static_cast<uint16>(-1))
	{
		Vec3_tpl<float> fallbackScrollOffset(ZERO);
		if (IBuildingBlocksScrollPolicy* pScrollPolicy = m_rSceneNode.GetScrollPolicy())
		{
			fallbackScrollOffset = pScrollPolicy->GetOffsets();
		}

		float minDistSq = FLT_MAX;
		uint16 closestIdx = static_cast<uint16>(-1);
		for (size_t idx = 0; idx < m_itemBoundsCapture.size(); ++idx)
		{
			const SItemBoundsCaptureItem& item = m_itemBoundsCapture[idx];
			const float left = item.m_bounds.x - fallbackScrollOffset.x;
			const float right = left + item.m_bounds.z;
			const float top = item.m_bounds.y - fallbackScrollOffset.y;
			const float bottom = top + item.m_bounds.w;

			const float dx = std::max(0.0f, std::max(cursorPos.x - right, left - cursorPos.x));
			const float dy = std::max(0.0f, std::max(cursorPos.y - bottom, top - cursorPos.y));
			const float distSq = dy * dy + dx * dx;
			if (distSq <= minDistSq)
			{
				minDistSq = distSq;
				closestIdx = static_cast<uint16>(idx);
			}
		}

		if (closestIdx != static_cast<uint16>(-1))
		{
			const SItemBoundsCaptureItem& closestItem = m_itemBoundsCapture[closestIdx];
			const float x = closestItem.m_bounds.x - scrollOffset.x;
			const float y = closestItem.m_bounds.y - scrollOffset.y;
			const Vec4_tpl<float> expandedBounds(
				std::min(cursorPos.x, x),
				std::min(cursorPos.y, y),
				std::max(cursorPos.x - x, closestItem.m_bounds.z),
				std::max(cursorPos.y - y, closestItem.m_bounds.w));
			reorderIdx = GetReorderIndexFromBounds(expandedBounds, cursorPos, closestIdx);
		}
		else
		{
			reorderIdx = static_cast<uint16>(m_itemBoundsCapture.size());
		}
	}

	if (m_stampOrderIdx != reorderIdx && m_pendingStampIdx != reorderIdx)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (IBuildingBlocksDropTargetPolicy* pDropTarget = pChild->GetDropTargetPolicy())
			{
				pDropTarget->Suspend();
			}
		}
		m_orderTimer = CTimeValue(Bindings_GetServerTime());
		m_pendingStampIdx = reorderIdx;
		m_orderPending = true;
		m_rSceneNode.RequestProcessPreparePhase(0x20u);
	}
}

void CBuildingBlocks_LayoutBasePolicy::RemoveDragStamp()
{
	if (m_stampIdx != static_cast<uint16>(-1))
	{
		m_deleteStamp = true;
		m_orderPending = false;
		m_pendingStampIdx = static_cast<uint16>(-1);
		m_stampOrderIdx = static_cast<uint16>(-1);
		m_itemBoundsCapture.clear();
		for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (IBuildingBlocksDropTargetPolicy* pDropTarget = pChild->GetDropTargetPolicy())
			{
				pDropTarget->Unsuspend();
			}
		}
		m_rSceneNode.RequestProcessPreparePhase(0x20u);
	}
}

SBuildingBlocks_VirtualScrollPosition CBuildingBlocks_LayoutBasePolicy::CalculateVirtualScrollPosition(
	const Vec3_tpl<float>& absoluteScrollPos) const
{
	const char* pName = m_rSceneNode.GetName();
	const char* pAssetName = m_rSceneNode.Development_GetAssetName();
	cigHandleDataAssertDynamicMessageImpl(
		pAssetName,
		EDevTeam::UITech,
		"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.cpp:215;[BuildingBlocks] '%s' requesting virtualization on layout model which isn't supported",
		pName);
	return SBuildingBlocks_VirtualScrollPosition();
}

uint64 CBuildingBlocks_LayoutBasePolicy::CalculateVisualElementCount() const
{
	const char* pName = m_rSceneNode.GetName();
	const char* pAssetName = m_rSceneNode.Development_GetAssetName();
	cigHandleDataAssertDynamicMessageImpl(
		pAssetName,
		EDevTeam::UITech,
		"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.cpp:223;[BuildingBlocks] '%s' requesting virtualization on layout model which isn't supported",
		pName);
	return 0;
}

uint16 CBuildingBlocks_LayoutBasePolicy::GetReorderIndexFromBounds(
	const Vec4_tpl<float>& bounds,
	const Vec3_tpl<float>& cursorPos,
	uint16 boundsIdx) const
{
	return boundsIdx;
}

void CBuildingBlocks_LayoutBasePolicy::CheckRequiresSort()
{
	for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (const CBuildingBlocks_LayoutItemCommonPolicy* pItemPolicy = pChild->QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
		{
			if (pItemPolicy->GetSceneNode().GetField(EBuildingBlocksIntegerField::LayoutDisplayOrder) != 0)
			{
				m_requiresSort = true;
				return;
			}
		}
	}
}

void CBuildingBlocks_LayoutBasePolicy::CaptureItemBounds()
{
	std::vector<SBoundsOrderPair, TempAllocator<SBoundsOrderPair>> boundsStorage;
	int64 prevOrder = 0;
	bool requiresSort = false;
	bool isFirst = true;

	Vec3_tpl<float> scrollOffset(ZERO);
	if (IBuildingBlocksScrollPolicy* pScrollPolicy = m_rSceneNode.GetScrollPolicy())
	{
		scrollOffset = pScrollPolicy->GetOffsets();
	}

	if (m_rSceneNode.m_childNode != nullptr)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (pChild->GetLocalIsActive() && pChild->GetLocalAffectsLayout() && pChild->HasBoolFlag(0x200000u))
			{
				const Vec3_tpl<float> translation = pChild->GetTranslation(ESceneNodeCoordinateSpace::Canvas);
				float posX = scrollOffset.x + translation.x;
				float posY = scrollOffset.y + translation.y;
				const Vec3_tpl<float> nodeSize = pChild->GetLayoutSize();

				int64 order = 0;
				if (m_requiresSort)
				{
					if (const CBuildingBlocks_LayoutItemCommonPolicy* pItemCommon = pChild->QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
					{
						if (pItemCommon->GetSceneNode().GetField(EBuildingBlocksNumberField::LayoutTransitionDuration) > 0.0f)
						{
							const Vec3_tpl<float> targetPos = pItemCommon->GetTargetPosition();
							const Vec3_tpl<float> currentPos = pChild->GetLayoutPosition();
							posX -= (currentPos.x - targetPos.x);
							posY -= (currentPos.y - targetPos.y);
						}

						order = pItemCommon->GetSceneNode().GetField(EBuildingBlocksIntegerField::LayoutDisplayOrder);
						if (!isFirst && order != prevOrder)
						{
							requiresSort = true;
						}
					}
					prevOrder = order;
				}

				boundsStorage.push_back(SBoundsOrderPair{
					order,
					Vec4_tpl<float>(posX, posY, nodeSize.x, nodeSize.y),
					pChild->GetDropTargetPolicyAsEnum() != 0 });
				isFirst = false;
			}
		}

		if (requiresSort)
		{
			std::sort(
				boundsStorage.begin(),
				boundsStorage.end(),
				[](const SBoundsOrderPair& lhs, const SBoundsOrderPair& rhs)
				{
					return lhs.m_order < rhs.m_order;
				});
		}
	}

	m_itemBoundsCapture.clear();
	m_itemBoundsCapture.reserve(boundsStorage.size());
	for (const SBoundsOrderPair& item : boundsStorage)
	{
		m_itemBoundsCapture.emplace_back(SItemBoundsCaptureItem{ item.m_bounds, item.m_isDropTarget });
	}
}

void CBuildingBlocks_LayoutBasePolicy::UnsetPendingReorder()
{
	const bool hadStampOrder = m_stampOrderIdx != static_cast<uint16>(-1);
	if (hadStampOrder)
	{
		m_rSceneNode.SetDirty(0x400u, false);
	}

	if (hadStampOrder || m_pendingStampIdx != static_cast<uint16>(-1))
	{
		for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (IBuildingBlocksDropTargetPolicy* pDropTarget = pChild->GetDropTargetPolicy())
			{
				pDropTarget->Unsuspend();
			}
		}
	}

	m_stampOrderIdx = static_cast<uint16>(-1);
	m_orderPending = false;
	m_pendingStampIdx = static_cast<uint16>(-1);
}

bool CBuildingBlocks_LayoutBasePolicy::UseCustomSort(
	std::vector<SNodeOrderPair, TempAllocator<SNodeOrderPair>>& nodeStorage)
{
	CBuildingBlocks_SceneNode* pStampNode = nullptr;
	bool useCustomSort = false;

	if (m_requiresSort || m_stampIdx != static_cast<uint16>(-1))
	{
		int64 prevOrder = 0;
		bool isFirst = true;
		for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (m_stampIdx != static_cast<uint16>(-1) && pChild->m_rDef->m_index == m_stampIdx)
			{
				pStampNode = pChild;
			}
			else if (pChild->GetLocalIsActive() && pChild->GetLocalAffectsLayout())
			{
				int64 order = 0;
				if (const CBuildingBlocks_LayoutItemCommonPolicy* pItemCommon = pChild->QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
				{
					order = pItemCommon->GetSceneNode().GetField(EBuildingBlocksIntegerField::LayoutDisplayOrder);
					if (!isFirst && order != prevOrder)
					{
						useCustomSort = true;
					}
				}
				nodeStorage.push_back(SNodeOrderPair{ order, pChild });
				prevOrder = order;
				isFirst = false;
			}
		}

		if (useCustomSort)
		{
			std::sort(
				nodeStorage.begin(),
				nodeStorage.end(),
				[](const SNodeOrderPair& lhs, const SNodeOrderPair& rhs)
				{
					return lhs.m_order < rhs.m_order;
				});
		}
	}

	if (m_stampIdx != static_cast<uint16>(-1) && !nodeStorage.empty())
	{
		useCustomSort = true;
		if (pStampNode != nullptr)
		{
			if (m_stampOrderIdx == static_cast<uint16>(-1))
			{
				if (pStampNode->GetLocalIsActive())
				{
					pStampNode->SetField(EBuildingBlocksBooleanField::IsActive, false, static_cast<EFieldModifyReason::Enum>(1));
				}
			}
			else
			{
				if (!pStampNode->GetLocalIsActive())
				{
					pStampNode->SetField(EBuildingBlocksBooleanField::IsActive, true, static_cast<EFieldModifyReason::Enum>(1));
				}

				const size_t stampOrder = static_cast<size_t>(m_stampOrderIdx);
				if (stampOrder < nodeStorage.size())
				{
					nodeStorage.insert(nodeStorage.begin() + stampOrder, SNodeOrderPair{ static_cast<int64>(stampOrder), pStampNode });
				}
				else
				{
					nodeStorage.push_back(SNodeOrderPair{ static_cast<int64>(stampOrder), pStampNode });
				}
			}
		}
		return useCustomSort;
	}

	if (!useCustomSort)
	{
		if (m_rSceneNode.m_childNode != nullptr && nodeStorage.empty())
		{
			for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
			{
				const uint16 elementIdx = pChild->GetElementIndex();
				if (elementIdx != static_cast<uint16>(-1) && pChild->GetLocalIsActive())
				{
					nodeStorage.push_back(SNodeOrderPair{ static_cast<int64>(elementIdx), pChild });
				}
			}

			if (!std::is_sorted(
				nodeStorage.begin(),
				nodeStorage.end(),
				[](const SNodeOrderPair& lhs, const SNodeOrderPair& rhs)
				{
					return lhs.m_order < rhs.m_order;
				}))
			{
				std::sort(
					nodeStorage.begin(),
					nodeStorage.end(),
					[](const SNodeOrderPair& lhs, const SNodeOrderPair& rhs)
					{
						return lhs.m_order < rhs.m_order;
					});
				return true;
			}
			return false;
		}
	}

	return useCustomSort;
}
