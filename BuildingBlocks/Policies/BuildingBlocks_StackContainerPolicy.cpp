#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_StackContainerPolicy.h"

#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CryAssert.h>
#include <cfloat>
#include <cmath>
#include <vector>

namespace
{
inline float& GetAxisValue(Vec3_tpl<float>& vec, EBuildingBlocks_StackDirection::Enum direction)
{
	switch (static_cast<int>(direction))
	{
	case 1:
		return vec.y;
	case 2:
		return vec.z;
	case 0:
	default:
		return vec.x;
	}
}

inline float GetAxisValue(const Vec3_tpl<float>& vec, EBuildingBlocks_StackDirection::Enum direction)
{
	switch (static_cast<int>(direction))
	{
	case 1:
		return vec.y;
	case 2:
		return vec.z;
	case 0:
	default:
		return vec.x;
	}
}

inline float GetAxisMarginSum(const SBuildingBlocks_BoxData& margins, EBuildingBlocks_StackDirection::Enum direction)
{
	switch (static_cast<int>(direction))
	{
	case 1:
		return margins.m_top + margins.m_bottom;
	case 2:
		return margins.m_front + margins.m_back;
	case 0:
	default:
		return margins.m_left + margins.m_right;
	}
}
}

CBuildingBlocks_StackContainerPolicy::CBuildingBlocks_StackContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_LayoutPolicyBase& rBaseDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rBaseDef)
	, m_pWidgetDef(nullptr)
{
}

CBuildingBlocks_StackContainerPolicy::CBuildingBlocks_StackContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_StackContainer& rWidgetDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rWidgetDef)
	, m_pWidgetDef(&rWidgetDef)
{
}

void CBuildingBlocks_StackContainerPolicy::ProcessLayout(uint8 autoSizeComputePass)
{
	(void)autoSizeComputePass;
	if (!m_rSceneNode->IsDirty(0x400u))
	{
		return;
	}

	const EBuildingBlocks_StackDirection::Enum direction = GetStackDirection();
	const float stackSpacing = m_rSceneNode->GetField(EBuildingBlocksNumberField::StackSpacing);

	std::vector<CBuildingBlocks_LayoutBasePolicy::SNodeOrderPair, TempAllocator<CBuildingBlocks_LayoutBasePolicy::SNodeOrderPair>> nodeStorage;
	CBuildingBlocks_SceneNode* pNode = m_rSceneNode->m_childNode;
	const bool useCustomSort = UseCustomSort(nodeStorage);
	if (useCustomSort && !nodeStorage.empty())
	{
		pNode = nodeStorage[0].m_pNode;
	}

	m_layoutBounds.Reset();
	float currentOffset = 0.0f;
	size_t childIndex = 0;

	while (pNode != nullptr)
	{
		if (useCustomSort || (pNode->GetLocalIsActive() && pNode->GetLocalAffectsLayout()))
		{
			pNode->SetDirty(0xCu, true);
			const Vec3_tpl<float> nodeSize = pNode->CalculateSizeDimensions();
			const Vec3_tpl<float> nodePivots = pNode->GetPivot();
			const SBuildingBlocks_BoxData nodeMargins = pNode->GetMarginValues();

			Vec3_tpl<float> nodePos(
				(nodeSize.x * nodePivots.x) + nodeMargins.m_left,
				(nodeSize.y * nodePivots.y) + nodeMargins.m_top,
				(nodeSize.z * nodePivots.z) + nodeMargins.m_front);

			GetAxisValue(nodePos, direction) += currentOffset;

			if (CBuildingBlocks_LayoutItemCommonPolicy* pItemPolicy = pNode->QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
			{
				pItemPolicy->SetLayoutPosition(nodePos);
			}
			else
			{
				pNode->SetLayoutPosition(nodePos);
			}

			pNode->SetLayoutSize(nodeSize);

			m_layoutBounds.Add(nodePos);
			m_layoutBounds.Add(nodePos + nodeSize);

			currentOffset += GetAxisValue(nodeSize, direction) + GetAxisMarginSum(nodeMargins, direction) + stackSpacing;
		}

		if (useCustomSort)
		{
			++childIndex;
			if (childIndex >= nodeStorage.size())
			{
				break;
			}
			pNode = nodeStorage[childIndex].m_pNode;
		}
		else
		{
			pNode = pNode->m_siblingNode;
		}
	}

	const uint64 virtualChildCount = m_rSceneNode->GetVirtualChildCount();
	if (virtualChildCount != 0)
	{
		if (const CBuildingBlocks_SceneNode* pFirstChild = m_rSceneNode->m_childNode)
		{
			const SBuildingBlocks_BoxData firstMargins = pFirstChild->GetMarginValues();
			const Vec3_tpl<float> firstSize = pFirstChild->GetLayoutSize();
			const float stride = GetAxisValue(firstSize, direction) + GetAxisMarginSum(firstMargins, direction) + stackSpacing;
			GetAxisValue(m_layoutBounds.max, direction) += stride * static_cast<float>(virtualChildCount);
		}
	}

	m_rSceneNode->CleanDirty(0x400u);
}

EBuildingBlocks_UnidirectionalScrollDirection::Enum CBuildingBlocks_StackContainerPolicy::GetImpliedScrollDirection() const
{
	switch (static_cast<int>(GetStackDirection()))
	{
	case 1:
		return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(2);
	case 2:
		return EBuildingBlocks_UnidirectionalScrollDirection::Depth;
	case 0:
	default:
		return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(1);
	}
}

SBuildingBlocks_VirtualScrollPosition CBuildingBlocks_StackContainerPolicy::CalculateVirtualScrollPosition(const Vec3_tpl<float>& absoluteScrollPos) const
{
	SBuildingBlocks_VirtualScrollPosition result;
	result.m_index = 0;
	result.m_offset = 0.0f;

	const CBuildingBlocks_SceneNode* pFirstChild = m_rSceneNode->m_childNode;
	if (pFirstChild == nullptr)
	{
		return result;
	}

	const SBuildingBlocks_BoxData nodeMargins = pFirstChild->GetMarginValues();
	const Vec3_tpl<float> nodeSize = pFirstChild->GetContentSize();
	const EBuildingBlocks_StackDirection::Enum direction = GetStackDirection();

	const float scrollAxisPos = GetAxisValue(absoluteScrollPos, direction);
	const float childExtent = GetAxisValue(nodeSize, direction);
	const float marginExtent = GetAxisMarginSum(nodeMargins, direction);
	const float stackSpacing = m_rSceneNode->GetField(EBuildingBlocksNumberField::StackSpacing);
	const float elementSize = childExtent + marginExtent + stackSpacing;

	result.m_index = static_cast<uint64>(std::floor(scrollAxisPos / elementSize));
	result.m_offset = scrollAxisPos - (static_cast<float>(result.m_index) * elementSize);
	return result;
}

uint64 CBuildingBlocks_StackContainerPolicy::CalculateVisualElementCount() const
{
	const CBuildingBlocks_SceneNode* pFirstChild = m_rSceneNode->m_childNode;
	if (pFirstChild == nullptr)
	{
		return 0;
	}

	const SBuildingBlocks_BoxData nodeMargins = pFirstChild->GetMarginValues();
	const Vec3_tpl<float> nodeSize = pFirstChild->GetContentSize();
	const EBuildingBlocks_StackDirection::Enum direction = GetStackDirection();
	const Vec3_tpl<float> containerSize = m_rSceneNode->GetContentSize();

	const float containerExtent = GetAxisValue(containerSize, direction);
	const float childExtent = GetAxisValue(nodeSize, direction);
	const float marginExtent = GetAxisMarginSum(nodeMargins, direction);
	const float stackSpacing = m_rSceneNode->GetField(EBuildingBlocksNumberField::StackSpacing);
	const float elementSize = childExtent + marginExtent + stackSpacing;

	if (elementSize <= FLT_EPSILON)
	{
		return 0;
	}

	return static_cast<uint64>(std::ceil(containerExtent / elementSize) + 1.0f);
}

int64 CBuildingBlocks_StackContainerPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	if (field == EBuildingBlocksIntegerField::StackDirection)
	{
		return m_pWidgetDef != nullptr ? static_cast<int64>(m_pWidgetDef->m_direction) : 1;
	}
	return 0;
}

float CBuildingBlocks_StackContainerPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (field == EBuildingBlocksNumberField::StackSpacing && m_pWidgetDef != nullptr)
	{
		return m_pWidgetDef->m_spacing;
	}
	return 0.0f;
}

inline EBuildingBlocks_StackDirection::Enum CBuildingBlocks_StackContainerPolicy::GetStackDirection() const
{
	CRY_ASSERT_MESSAGE(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::StackDirection) >= 0 && m_rSceneNode->GetField(EBuildingBlocksIntegerField::StackDirection) < EBuildingBlocks_StackDirection::COUNT,
		"EBuildingBlocks_StackDirection : Type out of bounds");
	return static_cast<EBuildingBlocks_StackDirection::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::StackDirection));
}
