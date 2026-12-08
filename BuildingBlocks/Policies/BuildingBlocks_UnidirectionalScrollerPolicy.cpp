#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_UnidirectionalScrollerPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsHelpers.h>
#include <CryCore/Assert/CryAssert.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksLayoutPolicy.h>
#include <ICIGUI/IBuildingBlocksScrollBarComponent.h>
#include <ICIGUI/IUIAudioComponent.h>
#include <ICIGUI/UIAnimation.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

namespace
{
inline float& GetAxisFromDirection(Vec3_tpl<float>& vec, EBuildingBlocks_UnidirectionalScrollDirection::Enum direction)
{
	switch (static_cast<int>(direction))
	{
	case 2:
		return vec.y;
	case 3:
		return vec.z;
	case 1:
	default:
		return vec.x;
	}
}

inline float GetAxisFromDirection(const Vec3_tpl<float>& vec, EBuildingBlocks_UnidirectionalScrollDirection::Enum direction)
{
	switch (static_cast<int>(direction))
	{
	case 2:
		return vec.y;
	case 3:
		return vec.z;
	case 1:
	default:
		return vec.x;
	}
}
}

CBuildingBlocks_UnidirectionalScrollerPolicy::CBuildingBlocks_UnidirectionalScrollerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_pScrollBarNode(nullptr)
	, m_scrollStartTime(0)
	, m_virtualPosition{}
	, m_pWidgetDef(nullptr)
	, m_currentScrollOffset(0.0f)
	, m_targetScrollOffset(0.0f)
	, m_scrollOffsetDiff(0.0f)
	, m_negativeOffset(0.0f)
	, m_alphaOverride(1.0f)
	, m_audioId(0)
	, m_scrollThrottleTimestamp(0)
	, m_mouseWheelSelection(false)
	, m_scrollIndex(0xFFFF)
{
}

CBuildingBlocks_UnidirectionalScrollerPolicy::CBuildingBlocks_UnidirectionalScrollerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_UnidirectionalScroller& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_pScrollBarNode(nullptr)
	, m_scrollStartTime(0)
	, m_virtualPosition{}
	, m_pWidgetDef(&rWidgetDef)
	, m_currentScrollOffset(0.0f)
	, m_targetScrollOffset(0.0f)
	, m_scrollOffsetDiff(0.0f)
	, m_negativeOffset(0.0f)
	, m_alphaOverride(1.0f)
	, m_audioId(0)
	, m_scrollThrottleTimestamp(0)
	, m_mouseWheelSelection(rWidgetDef.m_mouseWheelSelection)
	, m_scrollIndex(0xFFFF)
{
}

bool CBuildingBlocks_UnidirectionalScrollerPolicy::PrepareUpdate()
{
	const bool autoScroll = m_rSceneNode->GetField(EBuildingBlocksBooleanField::AutoScroll);
	if (!m_rSceneNode->HasBoolFlag(0x200000u) || (!m_rSceneNode->HasBoolFlag(0x20u) && !autoScroll))
	{
		return true;
	}

	SBuildingBlocks_VirtualScrollPosition newVirtualPos{};
	if (m_rSceneNode->GetVirtualChildCount() != 0)
	{
		if (const IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode->GetLayoutPolicy())
		{
			Vec3_tpl<float> absPos(0.0f, 0.0f, 0.0f);
			GetAxisFromDirection(absPos, GetScrollDirection()) = m_currentScrollOffset - m_negativeOffset;
			newVirtualPos = pLayoutPolicy->CalculateVirtualScrollPosition(absPos);
		}
	}

	if (m_virtualPosition.m_index != newVirtualPos.m_index || m_virtualPosition.m_offset != newVirtualPos.m_offset)
	{
		m_rSceneNode->SetDirty(0x10000u, false);
	}

	if (autoScroll)
	{
		UpdateAutoScroll();
	}

	const CTimeValue elapsedTime = CTimeValue(Bindings_GetServerTime()) - m_scrollStartTime;
	const float elapsedSeconds = std::max(0.0f, static_cast<float>(elapsedTime.GetSecondsAsDouble()));
	const float easingTime = m_rSceneNode->GetField(EBuildingBlocksNumberField::ScrollEasingTime);

	if (easingTime <= FLT_EPSILON)
	{
		m_currentScrollOffset = m_targetScrollOffset;
	}
	else
	{
		const float t = std::min(1.0f, elapsedSeconds / easingTime);
		const UIAnimation::EEaseType easeType = static_cast<UIAnimation::EEaseType>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollEasingType));
		const float easedFactor = UIAnimation::DoEaseFunction<float>(easeType, 0.0f, 1.0f, t);
		const float startOffset = m_targetScrollOffset - m_scrollOffsetDiff;
		m_currentScrollOffset = startOffset + (easedFactor * m_scrollOffsetDiff);
	}

	m_rSceneNode->SetChildrenDirty(4u, true);

	if (m_currentScrollOffset == m_targetScrollOffset)
	{
		m_scrollOffsetDiff = 0.0f;
		if (m_rSceneNode->HasBoolFlag(0x20u))
		{
			if (const SDCTag* pStopTag = m_pWidgetDef->m_stopMoveSoundTag.GetRootStruct())
			{
				if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
				{
					pAudioService->TriggerEvent(pStopTag->m_tag);
					m_audioId = 0;
				}
			}
			else if (m_audioId != 0)
			{
				if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
				{
					pAudioService->StopEvent(m_audioId);
					m_audioId = 0;
				}
			}
		}
		m_rSceneNode->SetBoolFlag(0x20u, false);
	}

	if (m_pScrollBarNode != nullptr)
	{
		m_pScrollBarNode->UpdateWindowPosition(GetRatioFromPos(m_currentScrollOffset));
	}

	return true;
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::OnLayoutUpdated()
{
	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);

	const float newNegativeOffset = (boundsMin < 0.0f) ? std::fabs(boundsMin) : 0.0f;
	const float negativeOffsetDelta = newNegativeOffset - m_negativeOffset;
	m_targetScrollOffset += negativeOffsetDelta;
	m_currentScrollOffset += negativeOffsetDelta;
	m_negativeOffset = newNegativeOffset;

	if (!m_rSceneNode->GetField(EBuildingBlocksBooleanField::AutoScroll))
	{
		if (totalSize > containerExtent && m_targetScrollOffset < 0.0f)
		{
		}
	}

	if (m_pScrollBarNode != nullptr)
	{
		const float windowSize = (totalSize > FLT_EPSILON) ? (containerExtent / totalSize) : 1.0f;
		m_pScrollBarNode->UpdateWindowSize(windowSize);
		m_pScrollBarNode->UpdateWindowPosition(GetRatioFromPos(m_currentScrollOffset));
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::ScrollToElementIndex(uint16 index)
{
	if (index != 0xFFFF && index != m_scrollIndex)
	{
		m_scrollIndex = index;
		m_rSceneNode->SetDirty(0x800u, false);
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::ScrollByIncrement(Vec3_tpl<int> increments, bool anim)
{
	const EBuildingBlocks_ScrollBehavior::Enum behavior = GetScrollBehavior();
	const Vec3_tpl<float> incrementsFloat(
		static_cast<float>(increments.x),
		static_cast<float>(increments.y),
		static_cast<float>(increments.z));
	const int increment = static_cast<int>(GetAxisFromDirection(incrementsFloat, GetScrollDirection()));

	if (static_cast<int>(behavior) == 1)
	{
		ScrollByItemIncrement(increment, anim);
	}
	else if (static_cast<int>(behavior) == 0)
	{
		const float pixelDelta = m_rSceneNode->GetField(EBuildingBlocksNumberField::ScrollPixelIncrement) * static_cast<float>(increment);
		if (pixelDelta != 0.0f)
		{
			ScrollToPixelPosition(m_targetScrollOffset + pixelDelta, anim);
		}
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::UpdateScrollIndex()
{
	if (m_mouseWheelSelection || IsThrottled())
	{
		return;
	}

	SetThrottleTime();

	if (!m_rSceneNode->IsDirty(0x800u))
	{
		return;
	}

	CBuildingBlocks_SceneNode* pChild = m_rSceneNode->GetChildByElementIndex(m_scrollIndex);
	if (pChild == nullptr || !pChild->GetLocalIsActive())
	{
		m_scrollIndex = 0xFFFF;
		return;
	}

	const EBuildingBlocks_LayoutPolicyType::Enum layoutPolicyType = m_rSceneNode->GetLayoutPolicyAsEnum();
	Vec3_tpl<float> nodePos;
	Vec3_tpl<float> nodeSize;
	if (static_cast<int>(layoutPolicyType) != 0)
	{
		if (!pChild->GetLocalAffectsLayout())
		{
			return;
		}
		nodePos = pChild->GetLayoutPosition();
		nodeSize = pChild->GetLayoutSize();
	}
	else
	{
		nodePos = GetOffsets() + pChild->GetCalculatedPosition();
		nodeSize = pChild->GetSize();
	}

	const Vec3_tpl<float> nodePivot = pChild->GetPivot();
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerAxis = GetAxisFromDirection(containerDimensions, direction);
	const float nodeSizeAxis = GetAxisFromDirection(nodeSize, direction);
	const float pivotOffset = (static_cast<int>(layoutPolicyType) != 0) ? (GetAxisFromDirection(nodePivot, direction) * nodeSizeAxis) : 0.0f;
	const float negOffset = (static_cast<int>(layoutPolicyType) != 0) ? m_negativeOffset : 0.0f;
	const float nodePosAxis = GetAxisFromDirection(nodePos, direction);
	const float elemStart = (negOffset + nodePosAxis) - pivotOffset;
	const float relativePos = elemStart - m_targetScrollOffset;

	if (relativePos < 0.0f)
	{
		ScrollToPixelPosition(relativePos + m_targetScrollOffset, true);
	}
	else if ((nodeSizeAxis + relativePos) > containerAxis)
	{
		const float delta = (nodeSizeAxis + relativePos) - containerAxis;
		if (delta != 0.0f)
		{
			ScrollToPixelPosition(delta + m_targetScrollOffset, true);
		}
	}

	m_scrollIndex = 0xFFFF;
}

bool CBuildingBlocks_UnidirectionalScrollerPolicy::IsThrottled() const
{
	return Bindings_GetServerTime() < m_scrollThrottleTimestamp.GetValue();
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::SetThrottleTime()
{
	const float interval = std::max(0.0f, m_pWidgetDef->m_scrollThrottleInterval);
	const int64 deltaTicks = static_cast<int64>(static_cast<double>(interval) * 10000000.0);
	m_scrollThrottleTimestamp = CTimeValue(Bindings_GetServerTime() + deltaTicks);
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::HandleMouseWheel(float scrollVal, IEntityPtr userPtr)
{
	if (!m_mouseWheelSelection && !IsThrottled())
	{
		SetThrottleTime();

		const int incr = (scrollVal > 0.0f) ? -1 : 1;
		ScrollByIncrement(Vec3_tpl<int>(incr, incr, incr), true);

		if (m_pScrollBarNode != nullptr)
		{
			m_pScrollBarNode->NotifyScrollChange(userPtr, GetRatioFromPos(m_targetScrollOffset));
		}

		if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == EBuildingBlocksLog::eBBL_Interactions)
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_LOG,
				"[BuildingBlocks] '%s' : mouse wheel scroll %5.2f",
				m_rSceneNode->m_rDef->m_name.c_str(),
				static_cast<double>(scrollVal));
		}
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::RegisterScrollBar(IBuildingBlocksScrollBarComponent& rScrollBarComponent)
{
	m_pScrollBarNode = &rScrollBarComponent;
	m_pScrollBarNode->RegisterScrollBarListener(this);

	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);
	const float windowSize = (totalSize > FLT_EPSILON) ? (containerExtent / totalSize) : 1.0f;

	m_pScrollBarNode->UpdateWindowSize(windowSize);
	m_pScrollBarNode->UpdateWindowPosition(GetRatioFromPos(m_currentScrollOffset));
}

Vec3_tpl<float> CBuildingBlocks_UnidirectionalScrollerPolicy::GetAbsoluteOffsets() const
{
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();
	const float offset = m_currentScrollOffset - m_negativeOffset;
	Vec3_tpl<float> result(0.0f, 0.0f, 0.0f);
	GetAxisFromDirection(result, direction) = offset;
	return result;
}

Vec3_tpl<float> CBuildingBlocks_UnidirectionalScrollerPolicy::GetOffsets() const
{
	if (m_rSceneNode->GetVirtualChildCount() != 0)
	{
		const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();
		Vec3_tpl<float> ret(0.0f, 0.0f, 0.0f);
		GetAxisFromDirection(ret, direction) = m_virtualPosition.m_offset;
		return ret;
	}

	return GetAbsoluteOffsets();
}

float CBuildingBlocks_UnidirectionalScrollerPolicy::GetAlphaOverride() const
{
	return m_alphaOverride;
}

bool CBuildingBlocks_UnidirectionalScrollerPolicy::GetMouseWheelSelection() const
{
	return m_mouseWheelSelection;
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::UnregisterScrollBar(IBuildingBlocksScrollBarComponent& rScrollBarComponent)
{
	if (m_pScrollBarNode == &rScrollBarComponent)
	{
		m_pScrollBarNode = nullptr;
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::SetScrollPosition(float ratio)
{
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);
	const float maxScrollOffset = totalSize - containerExtent;
	const float scaledPos = maxScrollOffset * ratio;
	const float clampedPos = (scaledPos > 0.0f) ? std::min(scaledPos, maxScrollOffset) : 0.0f;

	ScrollToPixelPosition(clampedPos, false);
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::IncrementScrollPosition(int incr)
{
	ScrollByIncrement(Vec3_tpl<int>(incr, incr, incr), true);
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::UpdateSize()
{
	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);
	const float windowSize = (totalSize > FLT_EPSILON) ? (containerExtent / totalSize) : 1.0f;

	m_pScrollBarNode->UpdateWindowSize(windowSize);
	m_pScrollBarNode->UpdateWindowPosition(GetRatioFromPos(m_currentScrollOffset));
}

bool CBuildingBlocks_UnidirectionalScrollerPolicy::GetBooleanField(EBuildingBlocksBooleanField::Enum field) const
{
	if (field == EBuildingBlocksBooleanField::AutoScroll && m_pWidgetDef != nullptr)
	{
		return m_pWidgetDef->m_autoScroll;
	}
	return false;
}

int64 CBuildingBlocks_UnidirectionalScrollerPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksIntegerField::AutoScrollBehavior:
		return m_pWidgetDef != nullptr ? static_cast<int64>(m_pWidgetDef->m_autoScrollBehavior) : 4;
	case EBuildingBlocksIntegerField::ScrollBehavior:
		return m_pWidgetDef != nullptr ? static_cast<int64>(m_pWidgetDef->m_scrollBehavior) : 0;
	case EBuildingBlocksIntegerField::ScrollDirection:
		return m_pWidgetDef != nullptr ? static_cast<int64>(m_pWidgetDef->m_scrollDirection) : 0;
	case EBuildingBlocksIntegerField::ScrollEasingType:
		return m_pWidgetDef != nullptr ? static_cast<int64>(m_pWidgetDef->m_scrollEasingType) : 4;
	default:
		return 0;
	}
}

float CBuildingBlocks_UnidirectionalScrollerPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::AutoScrollSpeed:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_autoScrollSpeed : 1.0f;
	case EBuildingBlocksNumberField::AutoScrollStartPause:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_autoScrollStartPause : 0.0f;
	case EBuildingBlocksNumberField::AutoScrollEndPause:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_autoScrollEndPause : 0.0f;
	case EBuildingBlocksNumberField::AutoScrollFadeSpeed:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_autoScrollFadeSpeed : 0.0f;
	case EBuildingBlocksNumberField::ScrollEasingTime:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_scrollEasingTime : 0.2f;
	case EBuildingBlocksNumberField::ScrollPixelIncrement:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_scrollPixelIncrement : 100.0f;
	default:
		return 0.0f;
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::ScrollToPixelPosition(float pos, bool anim)
{
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);

	m_scrollStartTime = CTimeValue(Bindings_GetServerTime());
	m_scrollOffsetDiff = 0.0f;

	float clampedPos = 0.0f;
	if (totalSize > containerExtent)
	{
		clampedPos = std::max(0.0f, std::min(pos, totalSize - containerExtent));
	}

	m_targetScrollOffset = clampedPos;
	if (anim)
	{
		m_scrollOffsetDiff = m_targetScrollOffset - m_currentScrollOffset;
	}
	else
	{
		m_currentScrollOffset = m_targetScrollOffset;
	}

	if (!m_rSceneNode->HasBoolFlag(0x20u))
	{
		if (const SDCTag* pStartTag = m_pWidgetDef->m_startMoveSoundTag.GetRootStruct())
		{
			if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
			{
				m_audioId = pAudioService->TriggerEvent(pStartTag->m_tag);
			}
		}
	}

	m_rSceneNode->SetBoolFlag(0x20u, true);
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::ScrollByItemIncrement(int incr, bool anim)
{
	if (incr == 0)
	{
		return;
	}

	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	(void)containerDimensions;
	const EBuildingBlocks_LayoutPolicyType::Enum layoutPolicyType = m_rSceneNode->GetLayoutPolicyAsEnum();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const bool scrollBackward = (incr < 0);
	float bestDelta = scrollBackward ? -FLT_MAX : FLT_MAX;
	CBuildingBlocks_SceneNode* pNode = scrollBackward ? m_rSceneNode->m_lastChildNode : m_rSceneNode->m_childNode;

	while (pNode != nullptr)
	{
		if (pNode->GetLocalIsActive())
		{
			Vec3_tpl<float> nodePos;
			Vec3_tpl<float> nodeSize;
			bool shouldProcess = true;

			if (static_cast<int>(layoutPolicyType) != 0)
			{
				if (!pNode->GetLocalAffectsLayout())
				{
					shouldProcess = false;
				}
				else
				{
					nodePos = pNode->GetLayoutPosition();
					nodeSize = pNode->GetLayoutSize();
				}
			}
			else
			{
				nodePos = GetOffsets() + pNode->GetCalculatedPosition();
				nodeSize = pNode->GetSize();
			}

			if (shouldProcess)
			{
				const Vec3_tpl<float> nodePivot = pNode->GetPivot();
				const float nodeSizeAxis = GetAxisFromDirection(nodeSize, direction);
				const float pivotOffset = (static_cast<int>(layoutPolicyType) != 0) ? (GetAxisFromDirection(nodePivot, direction) * nodeSizeAxis) : 0.0f;
				const float negOffset = (static_cast<int>(layoutPolicyType) != 0) ? m_negativeOffset : 0.0f;
				const float nodePosAxis = GetAxisFromDirection(nodePos, direction);
				const float elemStart = (negOffset + nodePosAxis) - pivotOffset;
				const float delta = elemStart - m_targetScrollOffset;

				if (!scrollBackward)
				{
					if (delta > 0.0f)
					{
						bestDelta = std::min(bestDelta, delta);
					}
				}
				else
				{
					if (delta < 0.0f)
					{
						bestDelta = std::max(bestDelta, delta);
					}
				}
			}
		}

		pNode = scrollBackward ? pNode->m_prevSiblingNode : pNode->m_siblingNode;
	}

	if (bestDelta != -FLT_MAX && bestDelta != FLT_MAX && bestDelta != 0.0f)
	{
		ScrollToPixelPosition(bestDelta + m_targetScrollOffset, anim);
	}
	else if (bestDelta == -FLT_MAX)
	{
		m_scrollThrottleTimestamp = CTimeValue(0);
	}
}

void CBuildingBlocks_UnidirectionalScrollerPolicy::UpdateAutoScroll()
{
	const float scrollPixelIncrement = m_rSceneNode->GetField(EBuildingBlocksNumberField::ScrollPixelIncrement);
	const float autoScrollSpeed = m_rSceneNode->GetField(EBuildingBlocksNumberField::AutoScrollSpeed);
	const float autoScrollStartPause = m_rSceneNode->GetField(EBuildingBlocksNumberField::AutoScrollStartPause);
	const float autoScrollEndPause = m_rSceneNode->GetField(EBuildingBlocksNumberField::AutoScrollEndPause);
	const float autoScrollFadeSpeed = m_rSceneNode->GetField(EBuildingBlocksNumberField::AutoScrollFadeSpeed);

	if (autoScrollSpeed <= FLT_EPSILON || scrollPixelIncrement <= FLT_EPSILON)
	{
		return;
	}

	const float prevAlphaOverride = m_alphaOverride;
	const float localTime = Bindings_GetLocalTime();
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);
	const bool isOverflowing = totalSize > containerExtent;

	if (totalSize <= 0.0f)
	{
		return;
	}

	bool alwaysScroll = true;
	bool reverseDirection = true;
	bool bounce = true;

	switch (GetAutoScrollBehavior())
	{
	case EBuildingBlocks_UnidirectionalAutoScrollBehavior::LeftToRight_Always:
		reverseDirection = false;
		bounce = false;
		break;
	case EBuildingBlocks_UnidirectionalAutoScrollBehavior::LeftToRight_IfLong:
		alwaysScroll = false;
		reverseDirection = false;
		bounce = false;
		break;
	case EBuildingBlocks_UnidirectionalAutoScrollBehavior::RightToLeft_Always:
		bounce = false;
		break;
	case EBuildingBlocks_UnidirectionalAutoScrollBehavior::RightToLeft_IfLong:
		alwaysScroll = false;
		bounce = false;
		break;
	default:
		alwaysScroll = false;
		reverseDirection = false;
		break;
	}

	if (!isOverflowing && !alwaysScroll)
	{
		return;
	}

	const float scrollSpeed = autoScrollSpeed * scrollPixelIncrement;
	const float endPauseDistance = scrollSpeed * autoScrollEndPause;
	const float fadeDistance = scrollSpeed * autoScrollFadeSpeed;
	const float startPauseDistance = scrollSpeed * autoScrollStartPause;

	const float wrapDistance = totalSize + containerExtent + startPauseDistance + endPauseDistance + (2.0f * fadeDistance);
	float cycleTime = (wrapDistance / scrollSpeed) + autoScrollEndPause + autoScrollStartPause + (2.0f * autoScrollFadeSpeed);

	if (cycleTime <= 0.0f)
	{
		return;
	}

	if (!bounce)
	{
		const float modTime = std::fmod(localTime, cycleTime);
		const float pos = modTime * (wrapDistance / cycleTime);

		if (reverseDirection)
		{
			m_targetScrollOffset = pos - containerExtent;
		}
		else
		{
			m_targetScrollOffset = totalSize - pos;
		}

		if (fadeDistance > 0.0f)
		{
			if (m_targetScrollOffset >= (wrapDistance - fadeDistance))
			{
				m_alphaOverride = (wrapDistance - m_targetScrollOffset) / fadeDistance;
			}
			else
			{
				m_alphaOverride = m_targetScrollOffset / fadeDistance;
			}
		}

		m_alphaOverride = std::max(0.0f, std::min(m_alphaOverride, 1.0f));
		if (m_alphaOverride != prevAlphaOverride)
		{
			m_rSceneNode->SetDirty(1u, true);
		}
	}
	else
	{
		if (scrollSpeed > FLT_EPSILON)
		{
			cycleTime = (totalSize - containerExtent) / scrollSpeed;
		}

		const float modTime = std::fmod(localTime, cycleTime + autoScrollStartPause + autoScrollEndPause);
		const float halfwayTime = (cycleTime * 0.5f) + autoScrollStartPause;
		const float maxScroll = totalSize - containerExtent;
		const float doubleMaxScroll = maxScroll * 2.0f;

		const bool inStartPause = autoScrollStartPause > modTime;
		const bool inEndPause = (modTime > halfwayTime) && ((halfwayTime + autoScrollEndPause) > modTime);

		if (!inStartPause && !inEndPause && isOverflowing && cycleTime > FLT_EPSILON)
		{
			if (halfwayTime > modTime)
			{
				m_targetScrollOffset = ((modTime - autoScrollStartPause) / cycleTime) * doubleMaxScroll;
			}
			else
			{
				m_targetScrollOffset = doubleMaxScroll - (((modTime - autoScrollStartPause - autoScrollEndPause) / cycleTime) * doubleMaxScroll);
			}
		}
	}
}

float CBuildingBlocks_UnidirectionalScrollerPolicy::GetRatioFromPos(float pos) const
{
	const Vec3_tpl<float> containerDimensions = m_rSceneNode->GetContentSize();
	const AABB_tpl<float> totalBounds = GetTotalBounds();
	const EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = GetScrollDirection();

	const float containerExtent = GetAxisFromDirection(containerDimensions, direction);
	const float boundsMin = GetAxisFromDirection(totalBounds.min, direction);
	const float boundsMax = GetAxisFromDirection(totalBounds.max, direction);
	const float totalSize = std::max(0.0f, boundsMax - boundsMin);

	if (totalSize <= containerExtent)
	{
		return 0.0f;
	}

	const float ratio = pos / (totalSize - containerExtent);
	return std::max(0.0f, std::min(ratio, 1.0f));
}

inline EBuildingBlocks_ScrollBehavior::Enum CBuildingBlocks_UnidirectionalScrollerPolicy::GetScrollBehavior() const
{
	CRY_ASSERT_MESSAGE(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollBehavior) >= 0 && m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollBehavior) < EBuildingBlocks_ScrollBehavior::COUNT,
		"EBuildingBlocks_ScrollBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_ScrollBehavior::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollBehavior));
}

inline EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum CBuildingBlocks_UnidirectionalScrollerPolicy::GetAutoScrollBehavior() const
{
	CRY_ASSERT_MESSAGE(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::AutoScrollBehavior) >= 0 && m_rSceneNode->GetField(EBuildingBlocksIntegerField::AutoScrollBehavior) < EBuildingBlocks_UnidirectionalAutoScrollBehavior::COUNT,
		"EBuildingBlocks_UnidirectionalAutoScrollBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::AutoScrollBehavior));
}

EBuildingBlocks_UnidirectionalScrollDirection::Enum CBuildingBlocks_UnidirectionalScrollerPolicy::GetScrollDirection() const
{
	CRY_ASSERT_MESSAGE(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollDirection) >= 0 && m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollDirection) < EBuildingBlocks_UnidirectionalScrollDirection::COUNT,
		"EBuildingBlocks_UnidirectionalScrollDirection : Type out of bounds");

	EBuildingBlocks_UnidirectionalScrollDirection::Enum direction = static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::ScrollDirection));
	if (direction == EBuildingBlocks_UnidirectionalScrollDirection::DeriveFromLayout)
	{
		if (const IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode->GetLayoutPolicy())
		{
			direction = pLayoutPolicy->GetImpliedScrollDirection();
			if (direction != EBuildingBlocks_UnidirectionalScrollDirection::DeriveFromLayout)
			{
				return direction;
			}
		}
		return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(2);
	}

	return direction;
}

AABB_tpl<float> CBuildingBlocks_UnidirectionalScrollerPolicy::GetTotalBounds() const
{
	if (const IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode->GetLayoutPolicy())
	{
		return pLayoutPolicy->GetTotalBounds();
	}

	const Vec3_tpl<float> offset = GetOffsets();
	AABB_tpl<float> ret;
	ret.Reset();

	if (m_rSceneNode->HasBoolFlag(0x200000u))
	{
		for (const CBuildingBlocks_SceneNode* pChild = m_rSceneNode->m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (pChild->HasBoolFlag(0x200000u))
			{
				const Vec3_tpl<float> childPos = offset + pChild->GetCalculatedPosition();
				const Vec3_tpl<float> childSize = pChild->GetSize();
				ret.Add(childPos);
				ret.Add(childPos + childSize);
			}
		}
	}

	return ret;
}
