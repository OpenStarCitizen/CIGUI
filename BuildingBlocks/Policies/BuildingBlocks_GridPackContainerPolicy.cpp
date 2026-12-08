#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GridPackContainerPolicy.h"

#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

CBuildingBlocks_GridPackContainerPolicy::CBuildingBlocks_GridPackContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_LayoutPolicyBase& rDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rDef)
	, m_pWidgetDef(nullptr)
{
}

CBuildingBlocks_GridPackContainerPolicy::CBuildingBlocks_GridPackContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_GridPackContainer& rWidgetDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rWidgetDef)
	, m_pWidgetDef(&rWidgetDef)
{
}

void CBuildingBlocks_GridPackContainerPolicy::ProcessLayout(uint8 autoSizeComputePass)
{
	if (!m_rSceneNode.IsDirty(0x400u))
	{
		return;
	}

	const Vec3 contentSize = m_rSceneNode.GetContentSize();
	const EBuildingBlocks_GridPackDirection::Enum direction = GetGridPackDirectionAsEnum();
	const float gutter = m_rSceneNode.GetField(EBuildingBlocksNumberField::GridPackGutter);
	const float halfGutter = gutter * 0.5f;

	std::vector<CBuildingBlocks_LayoutBasePolicy::SNodeOrderPair, TempAllocator<CBuildingBlocks_LayoutBasePolicy::SNodeOrderPair>> nodeStorage;
	CBuildingBlocks_SceneNode* pNode = m_rSceneNode.m_childNode;
	const bool useCustomSort = UseCustomSort(nodeStorage);
	if (useCustomSort && !nodeStorage.empty())
	{
		pNode = nodeStorage[0].m_pNode;
	}

	std::vector<Vec4, TempAllocator<Vec4>> spaces;
	if (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
	{
		spaces.push_back(Vec4(0.0f, 0.0f, contentSize.x, FLT_MAX));
	}
	else
	{
		spaces.push_back(Vec4(0.0f, 0.0f, FLT_MAX, contentSize.y));
	}

	m_layoutBounds = AABB(AABB::RESET);

	size_t nodeStorageIdx = 0;
	while (pNode != nullptr)
	{
		if (useCustomSort || (pNode->GetLocalIsActive() && pNode->GetLocalAffectsLayout()))
		{
			pNode->SetDirty(0xCu, true);
			const Vec3 nodeSize = pNode->CalculateSizeDimensions();
			const Vec3 nodePivots = pNode->GetPivot();
			const SBuildingBlocks_BoxData nodeMargins = pNode->GetMarginValues();

			const Vec4 nodeRect(
				0.0f,
				0.0f,
				nodeMargins.m_right + nodeSize.x + nodeMargins.m_left + gutter,
				nodeMargins.m_top + nodeSize.y + nodeMargins.m_bottom + gutter);
			Vec4 repositioned = Pack(spaces, nodeRect);
			repositioned.x += nodePivots.x * nodeSize.x + nodeMargins.m_left + halfGutter;
			repositioned.y += nodePivots.y * nodeSize.y + nodeMargins.m_top + halfGutter;

			const Vec3 pos(repositioned.x, repositioned.y, 0.0f);
			if (CBuildingBlocks_LayoutItemCommonPolicy* pItemCommonPolicy = pNode->QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
			{
				pItemCommonPolicy->SetLayoutPosition(pos);
			}
			else
			{
				pNode->SetLayoutPosition(pos);
			}

			pNode->SetLayoutSize(nodeSize);
			m_layoutBounds.Add(pos);
			m_layoutBounds.Add(pos + nodeSize);
		}

		if (useCustomSort)
		{
			++nodeStorageIdx;
			if (nodeStorageIdx >= nodeStorage.size())
			{
				break;
			}
			pNode = nodeStorage[nodeStorageIdx].m_pNode;
		}
		else
		{
			pNode = pNode->m_siblingNode;
		}
	}

	const uint64 virtualChildCount = m_rSceneNode.GetVirtualChildCount();
	if (virtualChildCount != 0)
	{
		if (const CBuildingBlocks_SceneNode* pFirstChild = m_rSceneNode.m_childNode)
		{
			const SBuildingBlocks_BoxData firstMargins = pFirstChild->GetMarginValues();
			const Vec3 firstSize = pFirstChild->GetLayoutSize();
			const float elementWidth = firstMargins.m_right + firstSize.x + firstMargins.m_left + gutter;
			const float elementHeight = firstMargins.m_top + firstSize.y + firstMargins.m_bottom + gutter;

			if (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
			{
				const float cols = std::ceil(m_layoutBounds.max.x / elementWidth);
				const float rows = std::ceil(static_cast<float>(virtualChildCount) / cols);
				m_layoutBounds.max.y += rows * elementHeight;
			}
			else
			{
				const float rows = std::ceil(m_layoutBounds.max.y / elementHeight);
				const float cols = std::ceil(static_cast<float>(virtualChildCount) / rows);
				m_layoutBounds.max.x += cols * elementWidth;
			}
		}
	}

	m_rSceneNode.CleanDirty(0x400u);
}

SBuildingBlocks_VirtualScrollPosition CBuildingBlocks_GridPackContainerPolicy::CalculateVirtualScrollPosition(const Vec3& absoluteScrollPos) const
{
	SBuildingBlocks_VirtualScrollPosition result;
	result.m_index = 0;
	result.m_offset = 0.0f;

	const CBuildingBlocks_SceneNode* pFirstChild = m_rSceneNode.m_childNode;
	if (pFirstChild == nullptr)
	{
		return result;
	}

	const SBuildingBlocks_BoxData nodeMargins = pFirstChild->GetMarginValues();
	const Vec3 nodeContentSize = pFirstChild->GetContentSize();
	const EBuildingBlocks_GridPackDirection::Enum direction = GetGridPackDirectionAsEnum();
	const float gutter = m_rSceneNode.GetField(EBuildingBlocksNumberField::GridPackGutter);
	const Vec3 containerContentSize = m_rSceneNode.GetContentSize();

	const float elementWidth = nodeMargins.m_right + nodeContentSize.x + nodeMargins.m_left + gutter;
	const float elementHeight = nodeMargins.m_top + nodeContentSize.y + nodeMargins.m_bottom + gutter;

	const float scrollAxisPos = (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
		? absoluteScrollPos.y
		: absoluteScrollPos.x;
	const float scrollStep = (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
		? elementHeight
		: elementWidth;
	const float crossStep = (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
		? elementWidth
		: elementHeight;
	const float crossExtent = (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
		? containerContentSize.x
		: containerContentSize.y;

	const float elementsPerLine = std::floor(crossExtent / crossStep);
	const float lineIndex = std::floor(scrollAxisPos / scrollStep);

	result.m_index = static_cast<uint64>(lineIndex * elementsPerLine);
	result.m_offset = scrollAxisPos - (static_cast<float>(result.m_index) * scrollStep) / elementsPerLine;
	return result;
}

uint64 CBuildingBlocks_GridPackContainerPolicy::CalculateVisualElementCount() const
{
	const CBuildingBlocks_SceneNode* pFirstChild = m_rSceneNode.m_childNode;
	if (pFirstChild == nullptr)
	{
		return 0;
	}

	const SBuildingBlocks_BoxData nodeMargins = pFirstChild->GetMarginValues();
	const Vec3 nodeContentSize = pFirstChild->GetContentSize();
	const EBuildingBlocks_GridPackDirection::Enum direction = GetGridPackDirectionAsEnum();
	const float gutter = m_rSceneNode.GetField(EBuildingBlocksNumberField::GridPackGutter);

	const float elementWidth = nodeMargins.m_right + nodeContentSize.x + nodeMargins.m_left + gutter;
	const float elementHeight = nodeMargins.m_top + nodeContentSize.y + nodeMargins.m_bottom + gutter;
	if (elementWidth <= FLT_EPSILON || elementHeight <= FLT_EPSILON)
	{
		return 0;
	}

	const Vec3 containerContentSize = m_rSceneNode.GetContentSize();
	if (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
	{
		const float cols = std::max(1.0f, std::floor(containerContentSize.x / elementWidth));
		const uint64 rows = static_cast<uint64>(std::ceil(containerContentSize.y / elementHeight)) + 1;
		return static_cast<uint64>(cols) * rows;
	}

	const uint64 cols = static_cast<uint64>(std::ceil(containerContentSize.x / elementWidth)) + 1;
	const float rows = std::max(1.0f, std::floor(containerContentSize.y / elementHeight));
	return cols * static_cast<uint64>(rows);
}

EBuildingBlocks_UnidirectionalScrollDirection::Enum CBuildingBlocks_GridPackContainerPolicy::GetImpliedScrollDirection() const
{
	const EBuildingBlocks_GridPackDirection::Enum direction = GetGridPackDirectionAsEnum();
	return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(
		static_cast<int>(direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1)) + 1);
}

int64 CBuildingBlocks_GridPackContainerPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	if (field != EBuildingBlocksIntegerField::GridPackDirection)
	{
		return 0;
	}
	return m_pWidgetDef != nullptr ? static_cast<int64>(m_pWidgetDef->m_direction) : 1;
}

float CBuildingBlocks_GridPackContainerPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	if (field == EBuildingBlocksNumberField::GridPackGutter && m_pWidgetDef != nullptr)
	{
		return m_pWidgetDef->m_gutter;
	}
	return 0.0f;
}

EBuildingBlocks_GridPackDirection::Enum CBuildingBlocks_GridPackContainerPolicy::GetGridPackDirectionAsEnum() const
{
	if (m_rSceneNode.GetField(EBuildingBlocksIntegerField::GridPackDirection) < 0
		|| m_rSceneNode.GetField(EBuildingBlocksIntegerField::GridPackDirection) >= EBuildingBlocks_GridPackDirection::COUNT)
	{
		cigHandleCodeAssertStaticMessage(
			"m_rSceneNode.GetField(EBuildingBlocksIntegerField::GridPackDirection) >= 0 && m_rSceneNode.GetField(EBuildingBlocksIntegerField::GridPackDirection) < EBuildingBlocks_GridPackDirection::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_GridPackContainerPolicy.cpp:226;EBuildingBlocks_GridPackDirection : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_GridPackDirection::Enum>(m_rSceneNode.GetField(EBuildingBlocksIntegerField::GridPackDirection));
}

Vec4 CBuildingBlocks_GridPackContainerPolicy::Pack(std::vector<Vec4, TempAllocator<Vec4>>& spaces, const Vec4& nodeRect) const
{
	const EBuildingBlocks_GridPackDirection::Enum direction = GetGridPackDirectionAsEnum();
	Vec4 repositioned = nodeRect;
	Vec2 bestPos(FLT_MAX, FLT_MAX);
	bool foundSpace = false;

	for (const Vec4& space : spaces)
	{
		if (space.z >= repositioned.z && space.w >= repositioned.w)
		{
			const bool isBetter = (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
				? ((space.y < bestPos.y) || (space.y == bestPos.y && space.x < bestPos.x))
				: ((space.x < bestPos.x) || (space.x == bestPos.x && space.y < bestPos.y));
			if (isBetter)
			{
				bestPos.x = space.x;
				bestPos.y = space.y;
				foundSpace = true;
			}
		}
	}

	if (!foundSpace)
	{
		return repositioned;
	}

	repositioned.x = bestPos.x;
	repositioned.y = bestPos.y;

	std::vector<Vec4, TempAllocator<Vec4>> newSpaces;
	for (const Vec4& space : spaces)
	{
		std::vector<Vec4, TempAllocator<Vec4>> freeSpaces;

		const bool overlaps = (repositioned.x + repositioned.z > space.x)
			&& (space.x + space.z > repositioned.x)
			&& (repositioned.y + repositioned.w > space.y)
			&& (space.y + space.w > repositioned.y);

		if (overlaps)
		{
			if (repositioned.y > space.y)
			{
				freeSpaces.push_back(Vec4(space.x, space.y, space.z, repositioned.y - space.y));
			}
			if (space.x + space.z > repositioned.x + repositioned.z)
			{
				freeSpaces.push_back(Vec4(
					repositioned.x + repositioned.z,
					space.y,
					(space.x + space.z) - (repositioned.x + repositioned.z),
					space.w));
			}
			if (space.y + space.w > repositioned.y + repositioned.w)
			{
				freeSpaces.push_back(Vec4(
					space.x,
					repositioned.y + repositioned.w,
					space.z,
					(space.y + space.w) - (repositioned.y + repositioned.w)));
			}
			if (repositioned.x > space.x)
			{
				freeSpaces.push_back(Vec4(space.x, space.y, repositioned.x - space.x, space.w));
			}
		}

		if (!freeSpaces.empty())
		{
			newSpaces.insert(newSpaces.end(), freeSpaces.begin(), freeSpaces.end());
		}
		else if (space.x != repositioned.x || space.y != repositioned.y || space.z != repositioned.z || space.w != repositioned.w)
		{
			newSpaces.push_back(space);
		}
	}

	spaces = newSpaces;
	MergeRects(spaces);

	if (direction == static_cast<EBuildingBlocks_GridPackDirection::Enum>(1))
	{
		std::sort(
			spaces.begin(),
			spaces.end(),
			[](const Vec4& a, const Vec4& b)
			{
				return (a.y == b.y) ? (a.x < b.x) : (a.y < b.y);
			});
	}
	else
	{
		std::sort(
			spaces.begin(),
			spaces.end(),
			[](const Vec4& a, const Vec4& b)
			{
				return (a.x == b.x) ? (a.y < b.y) : (a.x < b.x);
			});
	}

	return repositioned;
}

void CBuildingBlocks_GridPackContainerPolicy::MergeRects(std::vector<Vec4, TempAllocator<Vec4>>& spaces)
{
	size_t i = 0;
	while (i < spaces.size())
	{
		bool erased = false;
		const Vec4& a = spaces[i];
		for (size_t j = i; j < spaces.size(); ++j)
		{
			const Vec4& b = spaces[j];
			if (b.x == a.x && b.y == a.y && b.z == a.z && b.w == a.w)
			{
				continue;
			}
			if (b.x <= a.x && b.y <= a.y && (b.x + b.z) >= (a.x + a.z) && (b.y + b.w) >= (a.y + a.w))
			{
				spaces.erase(spaces.begin() + static_cast<ptrdiff_t>(i));
				erased = true;
				break;
			}
		}
		if (!erased)
		{
			++i;
		}
	}
}
