#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.h"

#include "BuildingBlocks/Policies/BuildingBlocks_FlexItemPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <algorithm>
#include <cfloat>

namespace
{
float Sign2D(const Vec2& p1, const Vec2& p2, const Vec2& p3)
{
	return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}

bool WithinTri(const Vec2& p, const Vec2& a, const Vec2& b, const Vec2& c)
{
	const float d1 = Sign2D(p, a, b);
	const float d2 = Sign2D(p, b, c);
	const float d3 = Sign2D(p, c, a);

	const bool hasNeg = (d1 < 0.0f) || (d2 < 0.0f) || (d3 < 0.0f);
	const bool hasPos = (d1 > 0.0f) || (d2 > 0.0f) || (d3 > 0.0f);
	return !(hasNeg && hasPos);
}
}

CBuildingBlocks_FlexContainerPolicy::CBuildingBlocks_FlexContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_LayoutPolicyBase& rDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rDef)
	, m_pWidgetDef(nullptr)
	, m_flexAxisTotalSize(0.0f)
	, m_flexCrossAxisTotalSize(0.0f)
{
}

CBuildingBlocks_FlexContainerPolicy::CBuildingBlocks_FlexContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_FlexContainer& rWidgetDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rWidgetDef)
	, m_pWidgetDef(&rWidgetDef)
	, m_flexAxisTotalSize(0.0f)
	, m_flexCrossAxisTotalSize(0.0f)
{
}

void CBuildingBlocks_FlexContainerPolicy::ProcessLayout(uint8 autoSizeComputePass)
{
	if (!m_rSceneNode.IsDirty(0x400u))
	{
		return;
	}

	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = m_rSceneNode.GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = m_rSceneNode.GetHeightBehaviorAsEnum();
	const EBuildingBlocks_FlexWrap::Enum flexWrap = GetFlexWrapAsEnum();
	const EBuildingBlocks_FlexDirection::Enum flexDirection = GetFlexDirectionAsEnum();
	const SBuildingBlocks_BoxData padding = m_rSceneNode.GetPaddingValues();
	const Vec4 localBorders = m_rSceneNode.GetLocalBorderWidths();
	const Vec4 borders = m_rSceneNode.GetBorderWidths();
	const Vec3 localSize = m_rSceneNode.GetLocalSize();
	const Vec3 contentSize = m_rSceneNode.GetContentSize();

	const bool canWrap = flexWrap <= EBuildingBlocks_FlexWrap::WrapReverse;
	const bool isRow = flexDirection <= EBuildingBlocks_FlexDirection::RowReverse;
	const bool isReverse = flexDirection == EBuildingBlocks_FlexDirection::RowReverse
		|| flexDirection == EBuildingBlocks_FlexDirection::ColumnReverse;
	const bool noWrap = flexWrap == EBuildingBlocks_FlexWrap::NoWrap;
	const bool isAxisAuto = (widthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(5) && isRow)
		|| (heightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(5) && !isRow);
	const bool isCrossAxisAuto = (widthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(5) && !isRow)
		|| (heightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(5) && isRow);

	const float axisSpacing = m_rSceneNode.GetField(isRow ? EBuildingBlocksNumberField::FlexColumnSpacing : EBuildingBlocksNumberField::FlexRowSpacing);
	const float crossAxisSpacing = m_rSceneNode.GetField(isRow ? EBuildingBlocksNumberField::FlexRowSpacing : EBuildingBlocksNumberField::FlexColumnSpacing);

	const float borderRight = autoSizeComputePass > 0 ? localBorders.y : borders.y;
	const float borderLeft = autoSizeComputePass > 0 ? localBorders.w : borders.w;
	const float borderBottom = autoSizeComputePass > 0 ? localBorders.z : borders.z;
	const float borderTop = autoSizeComputePass > 0 ? localBorders.x : borders.x;

	const float xOverhead = borderLeft + borderRight + padding.m_right + padding.m_left + m_rSceneNode.GetPostTransformOffset().x;
	const float yOverhead = borderTop + borderBottom + padding.m_bottom + padding.m_top + m_rSceneNode.GetPostTransformOffset().y;

	float containerAxisSize = isRow ? contentSize.x : contentSize.y;
	float containerCrossAxisSize = isRow ? contentSize.y : contentSize.x;

	float totalCrossAxisUsed = 0.0f;
	float maxCrossAxisSize = -FLT_MAX;
	float totalAxisGrowProportion = 0.0f;
	float totalAxisShrinkProportion = 0.0f;

	std::vector<CBuildingBlocks_LayoutBasePolicy::SNodeOrderPair, TempAllocator<CBuildingBlocks_LayoutBasePolicy::SNodeOrderPair>> nodeStorage;
	CBuildingBlocks_SceneNode* pNode = m_rSceneNode.m_childNode;
	Vec4 containerSizeConstraints = m_rSceneNode.GetSizeConstraints();
	size_t currIdx = 0;
	size_t nodeStorageIdx = 0;
	uint16 elementsInRow = 0;

	const bool useCustomSort = UseCustomSort(nodeStorage);
	if (useCustomSort && !nodeStorage.empty())
	{
		pNode = nodeStorage[0].m_pNode;
	}

	std::vector<float, TempAllocator<float>> vCrossAxisMaxSizes;
	std::vector<float, TempAllocator<float>> vAxisRemainingSpace;
	std::vector<float, TempAllocator<float>> vTotalGrowProportions;
	std::vector<float, TempAllocator<float>> vTotalShrinkProportions;
	std::vector<float, TempAllocator<float>> vAxisNodeAdjustedGrowProportions;
	std::vector<float, TempAllocator<float>> vAxisNodeAdjustedShrinkProportions;
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> vAxisNodes;
	std::vector<Vec3, TempAllocator<Vec3>> vAxisNodeSizes;
	std::vector<size_t, TempAllocator<size_t>> vBreakIndices;
	std::vector<Vec3, TempAllocator<Vec3>> vGrowConstraintData;
	std::vector<Vec3, TempAllocator<Vec3>> vShrinkConstraintData;
	std::vector<size_t, TempAllocator<size_t>> vGrowConstraintDataIndices;
	std::vector<size_t, TempAllocator<size_t>> vShrinkConstraintDataIndices;

	float axisAvailableSize = containerAxisSize;
	if (autoSizeComputePass == 1)
	{
		if (m_rSceneNode.m_parentNode != nullptr)
		{
			const Vec3 parentContentSize = m_rSceneNode.m_parentNode->GetContentSize();
			if (m_rSceneNode.GetMaxWidthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && parentContentSize.x == 0.0f)
			{
				containerSizeConstraints.z = FLT_MAX;
			}
			if (m_rSceneNode.GetMaxHeightBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && parentContentSize.y == 0.0f)
			{
				containerSizeConstraints.w = FLT_MAX;
			}
		}

		if (widthBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(5))
		{
			float resolvedWidth = localSize.x;
			bool hasValidWidth = widthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(0);
			if (widthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
			{
				if (m_rSceneNode.m_parentNode != nullptr)
				{
					resolvedWidth *= m_rSceneNode.m_parentNode->GetContentSize().x;
					hasValidWidth = true;
				}
				else
				{
					hasValidWidth = false;
				}
			}
			float clampedWidth = containerSizeConstraints.x;
			if (hasValidWidth && resolvedWidth >= containerSizeConstraints.x)
			{
				clampedWidth = std::min(resolvedWidth, containerSizeConstraints.z);
			}
			const float computedWidth = std::max(0.0f, clampedWidth - xOverhead);
			if (isRow)
			{
				axisAvailableSize = computedWidth;
			}
			else
			{
				containerCrossAxisSize = computedWidth;
			}
		}

		if (heightBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(5))
		{
			float resolvedHeight = localSize.y;
			bool hasValidHeight = heightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(0);
			if (heightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
			{
				if (m_rSceneNode.m_parentNode != nullptr)
				{
					resolvedHeight *= m_rSceneNode.m_parentNode->GetContentSize().y;
					hasValidHeight = true;
				}
				else
				{
					hasValidHeight = false;
				}
			}
			float clampedHeight = containerSizeConstraints.y;
			if (hasValidHeight && resolvedHeight >= containerSizeConstraints.y)
			{
				clampedHeight = std::min(resolvedHeight, containerSizeConstraints.w);
			}
			const float computedHeight = std::max(0.0f, clampedHeight - yOverhead);
			if (!isRow)
			{
				axisAvailableSize = computedHeight;
			}
			else
			{
				containerCrossAxisSize = computedHeight;
			}
		}
	}

	if (isAxisAuto)
	{
		const float maxAxisConstraint = isRow ? containerSizeConstraints.z : containerSizeConstraints.w;
		if (maxAxisConstraint < FLT_MAX)
		{
			axisAvailableSize = maxAxisConstraint - (isRow ? xOverhead : yOverhead);
		}
	}

	if (isCrossAxisAuto)
	{
		const float maxCrossConstraint = isRow ? containerSizeConstraints.w : containerSizeConstraints.z;
		if (maxCrossConstraint < FLT_MAX)
		{
			containerCrossAxisSize = maxCrossConstraint - (isRow ? yOverhead : xOverhead);
		}
	}

	m_flexAxisTotalSize = 0.0f;
	m_flexCrossAxisTotalSize = 0.0f;
	m_layoutBounds = AABB(AABB::RESET);

	float currAxisSize = 0.0f;
	while (pNode != nullptr)
	{
		if (useCustomSort || (pNode->GetLocalIsActive() && pNode->GetLocalAffectsLayout()))
		{
			pNode->SetDirty(0xCu, true);
			const Vec3 nodeSize = pNode->CalculateSizeDimensions();

			bool isLastElement = true;
			if (useCustomSort)
			{
				for (size_t nextIdx = nodeStorageIdx + 1; nextIdx < nodeStorage.size(); ++nextIdx)
				{
					if (CBuildingBlocks_SceneNode* pNextNode = nodeStorage[nextIdx].m_pNode)
					{
						if (pNextNode->GetLocalIsActive() && pNextNode->GetLocalAffectsLayout())
						{
							isLastElement = false;
							break;
						}
					}
				}
			}
			else
			{
				CBuildingBlocks_SceneNode* pNextSibling = pNode->m_siblingNode;
				while (pNextSibling != nullptr)
				{
					if (pNextSibling->GetLocalIsActive() && pNextSibling->GetLocalAffectsLayout())
					{
						isLastElement = false;
						break;
					}
					pNextSibling = pNextSibling->m_siblingNode;
				}
			}

			const Vec4 nodeConstraints = pNode->GetSizeConstraints();
			const SBuildingBlocks_BoxData nodeMargins = pNode->GetMarginValues();
			const float nodeMarginX = nodeMargins.m_right + nodeMargins.m_left;
			const float nodeMarginY = nodeMargins.m_bottom + nodeMargins.m_top;
			const float totalNodeWidth = nodeMarginX + nodeSize.x;
			const float totalNodeHeight = nodeMarginY + nodeSize.y;
			const float nodeAxisSize = isRow ? totalNodeWidth : totalNodeHeight;
			const float nodeCrossAxisSize = isRow ? totalNodeHeight : totalNodeWidth;

			float constrainedNodeAxisMaxSize = isRow ? nodeConstraints.z : nodeConstraints.w;
			float constrainedNodeAxisMinSize = isRow ? nodeConstraints.x : nodeConstraints.y;

			float growProportion = 0.0f;
			float shrinkProportion = 1.0f;
			if (const CBuildingBlocks_FlexItemPolicy* pFlexItem = pNode->QueryPolicy<CBuildingBlocks_FlexItemPolicy>())
			{
				growProportion = pFlexItem->GetSceneNode().GetField(EBuildingBlocksNumberField::FlexGrowProportion);
				shrinkProportion = std::min(1.0f, pFlexItem->GetSceneNode().GetField(EBuildingBlocksNumberField::FlexShrinkProportion));
			}

			if (constrainedNodeAxisMaxSize < FLT_MAX)
			{
				constrainedNodeAxisMaxSize += isRow ? nodeMarginX : nodeMarginY;
			}
			if (constrainedNodeAxisMinSize > -FLT_MAX)
			{
				constrainedNodeAxisMinSize += isRow ? nodeMarginX : nodeMarginY;
			}

			if (GetFlexAxisJustificationAsEnum() == EBuildingBlocks_FlexAxisJustification::Stretch)
			{
				if (growProportion < 0.0f)
				{
					growProportion = 1.0f;
				}
			}

			const float adjustedShrink = (flexWrap == EBuildingBlocks_FlexWrap::NoWrap) ? shrinkProportion : 0.0f;

			vAxisNodes.push_back(pNode);
			vAxisNodeSizes.emplace_back(totalNodeWidth, totalNodeHeight, nodeSize.z);
			vAxisNodeAdjustedGrowProportions.push_back(growProportion);
			vAxisNodeAdjustedShrinkProportions.push_back(adjustedShrink);

			pNode->SetLayoutSize(nodeSize);

			totalAxisShrinkProportion += adjustedShrink;
			const float newTotalAxisSize = currAxisSize + nodeAxisSize;
			totalAxisGrowProportion += growProportion;

			if (axisAvailableSize < newTotalAxisSize && canWrap)
			{
				float remainingSpace = (elementsInRow != 0)
					? (axisAvailableSize - (newTotalAxisSize - nodeAxisSize - axisSpacing))
					: (axisAvailableSize - newTotalAxisSize);
				if (isAxisAuto && axisAvailableSize >= FLT_MAX)
				{
					remainingSpace = 0.0f;
				}

				if (elementsInRow != 0)
				{
					totalAxisGrowProportion -= growProportion;
				}

				if (!vGrowConstraintData.empty() && remainingSpace > 0.0f && totalAxisGrowProportion > 0.0f)
				{
					for (size_t i = 0; i < vGrowConstraintData.size(); ++i)
					{
						const Vec3& rData = vGrowConstraintData[i];
						const float projectedSize = (rData.z / totalAxisGrowProportion) * remainingSpace + rData.x;
						if (projectedSize > rData.y && (projectedSize - rData.x) > 0.0f)
						{
							const float clampRatio = (rData.y - rData.x) / (projectedSize - rData.x);
							const size_t nodeIdx = vGrowConstraintDataIndices[i];
							totalAxisGrowProportion -= (1.0f - clampRatio) * vAxisNodeAdjustedGrowProportions[nodeIdx];
							vAxisNodeAdjustedGrowProportions[nodeIdx] *= clampRatio;
						}
					}
				}

				float rowCrossAxisSize = 0.0f;
				if (elementsInRow != 0)
				{
					rowCrossAxisSize = maxCrossAxisSize;
					totalCrossAxisUsed += maxCrossAxisSize;
				}
				else
				{
					rowCrossAxisSize = crossAxisSpacing + nodeCrossAxisSize;
					totalCrossAxisUsed += rowCrossAxisSize;
				}
				vCrossAxisMaxSizes.push_back(rowCrossAxisSize);
				vAxisRemainingSpace.push_back(remainingSpace);
				vTotalGrowProportions.push_back(totalAxisGrowProportion);
				vTotalShrinkProportions.push_back(totalAxisShrinkProportion);

				vGrowConstraintData.clear();
				vGrowConstraintDataIndices.clear();

				maxCrossAxisSize = crossAxisSpacing + nodeCrossAxisSize;
				totalAxisGrowProportion = 0.0f;

				if (elementsInRow == 0)
				{
					elementsInRow = 0;
					m_flexAxisTotalSize = std::max(newTotalAxisSize, m_flexAxisTotalSize);
					currAxisSize = 0.0f;
					vBreakIndices.push_back(currIdx + 1);
				}
				else
				{
					m_flexAxisTotalSize = std::max(nodeAxisSize, m_flexAxisTotalSize);
					totalAxisGrowProportion = growProportion;
					currAxisSize = axisSpacing + nodeAxisSize;
					elementsInRow = 1;
					vBreakIndices.push_back(currIdx);

					if (constrainedNodeAxisMaxSize < FLT_MAX && growProportion > 0.0f)
					{
						vGrowConstraintData.emplace_back(nodeAxisSize, constrainedNodeAxisMaxSize, growProportion);
						vGrowConstraintDataIndices.push_back(currIdx);
					}

					if (isLastElement)
					{
						float wrappedRemainingSpace = axisAvailableSize - (currAxisSize - axisSpacing);
						if (isAxisAuto && axisAvailableSize >= FLT_MAX)
						{
							wrappedRemainingSpace = 0.0f;
						}

						if (isAxisAuto && wrappedRemainingSpace > 0.0f && totalAxisGrowProportion > 0.0f && constrainedNodeAxisMaxSize < FLT_MAX)
						{
							const float projectedSize = wrappedRemainingSpace * totalAxisGrowProportion + nodeAxisSize;
							if (projectedSize > constrainedNodeAxisMaxSize && (projectedSize - nodeAxisSize) > 0.0f)
							{
								const float clampRatio = (constrainedNodeAxisMaxSize - nodeAxisSize) / (projectedSize - nodeAxisSize);
								totalAxisGrowProportion -= (1.0f - clampRatio) * vAxisNodeAdjustedGrowProportions[currIdx];
								vAxisNodeAdjustedGrowProportions[currIdx] *= clampRatio;
							}
						}

						vAxisRemainingSpace.push_back(wrappedRemainingSpace);
						vCrossAxisMaxSizes.push_back(maxCrossAxisSize);
						vTotalGrowProportions.push_back(totalAxisGrowProportion);
						vTotalShrinkProportions.push_back(totalAxisShrinkProportion);
						vBreakIndices.push_back(currIdx + 1);
					}
				}
			}
			else
			{
				maxCrossAxisSize = std::max(crossAxisSpacing + nodeCrossAxisSize, maxCrossAxisSize);
				if (constrainedNodeAxisMaxSize < FLT_MAX && growProportion > 0.0f)
				{
					vGrowConstraintData.emplace_back(nodeAxisSize, constrainedNodeAxisMaxSize, growProportion);
					vGrowConstraintDataIndices.push_back(currIdx);
				}
				if (flexWrap == EBuildingBlocks_FlexWrap::NoWrap && adjustedShrink > 0.0f && constrainedNodeAxisMinSize > -FLT_MAX)
				{
					vShrinkConstraintData.emplace_back(nodeAxisSize, constrainedNodeAxisMinSize, adjustedShrink);
					vShrinkConstraintDataIndices.push_back(currIdx);
				}

				if (isLastElement)
				{
					float lineRemainingSpace = axisAvailableSize - newTotalAxisSize;
					if (isAxisAuto)
					{
						const float minAxisConstraint = isRow ? containerSizeConstraints.x : containerSizeConstraints.y;
						const float minContentAxisSize = (minAxisConstraint > -FLT_MAX)
							? (minAxisConstraint - (isRow ? xOverhead : yOverhead))
							: 0.0f;
						if (axisAvailableSize >= FLT_MAX)
						{
							lineRemainingSpace = std::max(0.0f, minContentAxisSize - newTotalAxisSize);
						}
						else if (minAxisConstraint > -FLT_MAX && m_flexAxisTotalSize <= 0.0f && newTotalAxisSize < minContentAxisSize)
						{
							lineRemainingSpace = std::max(0.0f, minContentAxisSize - newTotalAxisSize);
						}
					}

					if (!vGrowConstraintData.empty() && lineRemainingSpace > 0.0f && totalAxisGrowProportion > 0.0f)
					{
						for (size_t i = 0; i < vGrowConstraintData.size(); ++i)
						{
							const Vec3& rData = vGrowConstraintData[i];
							const float projectedSize = (rData.z / totalAxisGrowProportion) * lineRemainingSpace + rData.x;
							if (projectedSize > rData.y && (projectedSize - rData.x) > 0.0f)
							{
								const float clampRatio = (rData.y - rData.x) / (projectedSize - rData.x);
								const size_t nodeIdx = vGrowConstraintDataIndices[i];
								totalAxisGrowProportion -= (1.0f - clampRatio) * vAxisNodeAdjustedGrowProportions[nodeIdx];
								vAxisNodeAdjustedGrowProportions[nodeIdx] *= clampRatio;
							}
						}
					}

					if (!vShrinkConstraintData.empty() && lineRemainingSpace < 0.0f && totalAxisShrinkProportion > 0.0f)
					{
						for (size_t i = 0; i < vShrinkConstraintData.size(); ++i)
						{
							const Vec3& rData = vShrinkConstraintData[i];
							const float projectedSize = (rData.z / totalAxisShrinkProportion) * lineRemainingSpace + rData.x;
							if (projectedSize < rData.y && (rData.x - projectedSize) > 0.0f)
							{
								const float clampRatio = (rData.x - rData.y) / (rData.x - projectedSize);
								const size_t nodeIdx = vShrinkConstraintDataIndices[i];
								totalAxisShrinkProportion -= (1.0f - clampRatio) * vAxisNodeAdjustedShrinkProportions[nodeIdx];
								vAxisNodeAdjustedShrinkProportions[nodeIdx] *= clampRatio;
							}
						}
					}

					vAxisRemainingSpace.push_back(lineRemainingSpace);
					vCrossAxisMaxSizes.push_back(maxCrossAxisSize);
					vTotalGrowProportions.push_back(totalAxisGrowProportion);
					vTotalShrinkProportions.push_back(totalAxisShrinkProportion);
					vBreakIndices.push_back(currIdx + 1);

					vGrowConstraintData.clear();
					vShrinkConstraintData.clear();
					vGrowConstraintDataIndices.clear();
					vShrinkConstraintDataIndices.clear();
				}

				currAxisSize = newTotalAxisSize + axisSpacing;
				++elementsInRow;
				m_flexAxisTotalSize = std::max(newTotalAxisSize, m_flexAxisTotalSize);
			}

			++currIdx;
		}

		if (useCustomSort)
		{
			++nodeStorageIdx;
			pNode = (nodeStorageIdx < nodeStorage.size()) ? nodeStorage[nodeStorageIdx].m_pNode : nullptr;
		}
		else
		{
			pNode = pNode->m_siblingNode;
		}
	}

	m_flexCrossAxisTotalSize = totalCrossAxisUsed + maxCrossAxisSize - crossAxisSpacing;

	float crossAxisRemainingSpace = 0.0f;
	if (!isCrossAxisAuto)
	{
		crossAxisRemainingSpace = std::max(0.0f, containerCrossAxisSize - m_flexCrossAxisTotalSize);
	}
	else
	{
		const float minCrossConstraint = isRow ? containerSizeConstraints.y : containerSizeConstraints.x;
		if (minCrossConstraint > -FLT_MAX)
		{
			const float minContentCrossSize = minCrossConstraint - (isRow ? yOverhead : xOverhead);
			if (minContentCrossSize > m_flexCrossAxisTotalSize)
			{
				crossAxisRemainingSpace = minContentCrossSize - m_flexCrossAxisTotalSize;
			}
		}
		if (containerCrossAxisSize < FLT_MAX && m_flexCrossAxisTotalSize > containerCrossAxisSize)
		{
			crossAxisRemainingSpace = std::max(0.0f, containerCrossAxisSize - m_flexCrossAxisTotalSize);
		}
	}

	float crossAxisGap = 0.0f;
	float crossAxisStartOffset = 0.0f;
	float crossAxisRowStretch = 0.0f;

	if (!vBreakIndices.empty())
	{
		const int numRows = static_cast<int>(vBreakIndices.size());
		switch (GetFlexCrossAxisJustificationAsEnum())
		{
		case EBuildingBlocks_FlexAxisJustification::End:
			crossAxisStartOffset = crossAxisRemainingSpace;
			break;
		case EBuildingBlocks_FlexAxisJustification::Center:
			crossAxisStartOffset = crossAxisRemainingSpace * 0.5f;
			break;
		case EBuildingBlocks_FlexAxisJustification::SpaceBetween:
			crossAxisGap = crossAxisRemainingSpace / static_cast<float>(std::max(1, numRows - 1));
			break;
		case EBuildingBlocks_FlexAxisJustification::SpaceAround:
			crossAxisGap = crossAxisRemainingSpace / static_cast<float>(std::max(1, numRows));
			crossAxisStartOffset = crossAxisGap * 0.5f;
			break;
		case EBuildingBlocks_FlexAxisJustification::SpaceEvenly:
			crossAxisGap = crossAxisRemainingSpace / static_cast<float>(std::max(1, numRows + 1));
			crossAxisStartOffset = crossAxisGap;
			break;
		case EBuildingBlocks_FlexAxisJustification::Stretch:
			crossAxisRowStretch = crossAxisRemainingSpace / static_cast<float>(std::max(1, numRows));
			break;
		default:
			break;
		}

		float crossAxisPos = crossAxisStartOffset;
		int rowIdx = (flexWrap == EBuildingBlocks_FlexWrap::WrapReverse) ? (numRows - 1) : 0;
		size_t startIdx = (flexWrap == EBuildingBlocks_FlexWrap::WrapReverse && numRows >= 2)
			? vBreakIndices[static_cast<size_t>(numRows - 2)]
			: 0;
		const int rowStep = (flexWrap == EBuildingBlocks_FlexWrap::WrapReverse) ? -1 : 1;

		while (rowIdx >= 0 && rowIdx < numRows)
		{
			float crossAxisSpacingBefore = crossAxisSpacing * 0.5f;
			float crossAxisSpacingAfter = crossAxisSpacing * 0.5f;

			if (GetFlexCrossAxisJustificationAsEnum() == EBuildingBlocks_FlexAxisJustification::Stretch)
			{
				vCrossAxisMaxSizes[static_cast<size_t>(rowIdx)] += crossAxisRowStretch;
			}

			const bool isFirstVisualRow = (flexWrap == EBuildingBlocks_FlexWrap::WrapReverse)
				? (rowIdx == numRows - 1)
				: (rowIdx == 0);
			const bool isLastVisualRow = (flexWrap == EBuildingBlocks_FlexWrap::WrapReverse)
				? (rowIdx == 0)
				: (rowIdx == numRows - 1);

			if (isFirstVisualRow)
			{
				crossAxisSpacingBefore = isRow ? (borderTop + padding.m_top) : (borderLeft + padding.m_left);
			}
			if (isLastVisualRow)
			{
				crossAxisSpacingAfter = isRow ? (borderBottom + padding.m_bottom) : (borderRight + padding.m_right);
			}

			JustifyElements(
				vAxisNodes,
				vAxisNodeSizes,
				vAxisNodeAdjustedGrowProportions,
				vAxisNodeAdjustedShrinkProportions,
				startIdx,
				vBreakIndices[static_cast<size_t>(rowIdx)],
				vCrossAxisMaxSizes[static_cast<size_t>(rowIdx)] - crossAxisSpacing,
				vAxisRemainingSpace[static_cast<size_t>(rowIdx)],
				vTotalGrowProportions[static_cast<size_t>(rowIdx)],
				vTotalShrinkProportions[static_cast<size_t>(rowIdx)],
				crossAxisPos,
				isReverse,
				isRow,
				noWrap,
				crossAxisSpacingBefore,
				crossAxisSpacingAfter,
				autoSizeComputePass);

			if (flexWrap == EBuildingBlocks_FlexWrap::WrapReverse)
			{
				startIdx = (rowIdx < 2) ? 0 : vBreakIndices[static_cast<size_t>(rowIdx - 2)];
			}
			else
			{
				startIdx = vBreakIndices[static_cast<size_t>(rowIdx)];
			}

			crossAxisPos += crossAxisGap + vCrossAxisMaxSizes[static_cast<size_t>(rowIdx)];
			rowIdx += rowStep;
		}
	}

	m_rSceneNode.CleanDirty(0x400u);
}

EBuildingBlocks_UnidirectionalScrollDirection::Enum CBuildingBlocks_FlexContainerPolicy::GetImpliedScrollDirection() const
{
	const EBuildingBlocks_FlexDirection::Enum flexDirection = GetFlexDirectionAsEnum();
	const EBuildingBlocks_FlexWrap::Enum flexWrap = GetFlexWrapAsEnum();
	if (flexDirection > EBuildingBlocks_FlexDirection::RowReverse)
	{
		if (flexWrap != EBuildingBlocks_FlexWrap::NoWrapInfinite)
		{
			return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(1);
		}
		return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(2);
	}
	if (flexWrap == EBuildingBlocks_FlexWrap::NoWrapInfinite)
	{
		return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(1);
	}
	return static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(2);
}

EBuildingBlocks_FlexDirection::Enum CBuildingBlocks_FlexContainerPolicy::GetFlexDirectionAsEnum() const
{
	if (m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexDirection) < 0
		|| m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexDirection) >= 4)
	{
		cigHandleCodeAssertStaticMessage(
			"m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexDirection) >= 0 && m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexDirection) < EBuildingBlocks_FlexDirection::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.cpp:557;EBuildingBlocks_FlexDirection : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_FlexDirection::Enum>(m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexDirection));
}

EBuildingBlocks_FlexWrap::Enum CBuildingBlocks_FlexContainerPolicy::GetFlexWrapAsEnum() const
{
	if (m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexWrap) < 0
		|| m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexWrap) >= 4)
	{
		cigHandleCodeAssertStaticMessage(
			"m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexWrap) >= 0 && m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexWrap) < EBuildingBlocks_FlexWrap::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.cpp:564;EBuildingBlocks_FlexWrap : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_FlexWrap::Enum>(m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexWrap));
}

EBuildingBlocks_FlexAxisJustification::Enum CBuildingBlocks_FlexContainerPolicy::GetFlexAxisJustificationAsEnum() const
{
	if (m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexAxisJustification) < 0
		|| m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexAxisJustification) >= 7)
	{
		cigHandleCodeAssertStaticMessage(
			"m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexAxisJustification) >= 0 && m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexAxisJustification) < EBuildingBlocks_FlexAxisJustification::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.cpp:571;EBuildingBlocks_FlexAxisJustification : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_FlexAxisJustification::Enum>(m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexAxisJustification));
}

EBuildingBlocks_FlexAxisJustification::Enum CBuildingBlocks_FlexContainerPolicy::GetFlexCrossAxisJustificationAsEnum() const
{
	if (m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexCrossAxisJustification) < 0
		|| m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexCrossAxisJustification) >= 7)
	{
		cigHandleCodeAssertStaticMessage(
			"m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexCrossAxisJustification) >= 0 && m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexCrossAxisJustification) < EBuildingBlocks_FlexAxisJustification::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.cpp:578;EBuildingBlocks_FlexAxisJustification : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_FlexAxisJustification::Enum>(m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexCrossAxisJustification));
}

EBuildingBlocks_FlexItemAlignment::Enum CBuildingBlocks_FlexContainerPolicy::GetFlexItemAlignmentAsEnum() const
{
	if (m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexItemAlignment) < 0
		|| m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexItemAlignment) >= 4)
	{
		cigHandleCodeAssertStaticMessage(
			"m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexItemAlignment) >= 0 && m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexItemAlignment) < EBuildingBlocks_FlexItemAlignment::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.cpp:585;EBuildingBlocks_FlexItemAlignment : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_FlexItemAlignment::Enum>(m_rSceneNode.GetField(EBuildingBlocksIntegerField::FlexItemAlignment));
}

int64 CBuildingBlocks_FlexContainerPolicy::GetIntegerField(EBuildingBlocksIntegerField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksIntegerField::FlexItemAlignment:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_itemAlignment : 0;
	case EBuildingBlocksIntegerField::FlexAxisJustification:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_axisJustification : 0;
	case EBuildingBlocksIntegerField::FlexCrossAxisJustification:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_crossAxisJustification : 0;
	case EBuildingBlocksIntegerField::FlexDirection:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_direction : 0;
	case EBuildingBlocksIntegerField::FlexWrap:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_wrap : 2;
	default:
		return 0;
	}
}

float CBuildingBlocks_FlexContainerPolicy::GetNumberField(EBuildingBlocksNumberField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksNumberField::FlexColumnSpacing:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_columnSpacing : 0.0f;
	case EBuildingBlocksNumberField::FlexRowSpacing:
		return m_pWidgetDef != nullptr ? m_pWidgetDef->m_rowSpacing : 0.0f;
	default:
		return 0.0f;
	}
}

void CBuildingBlocks_FlexContainerPolicy::JustifyElements(
	const std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& nodeStorage,
	const std::vector<Vec3, TempAllocator<Vec3>>& nodeSizes,
	const std::vector<float, TempAllocator<float>>& adjustedNodeGrowProportions,
	const std::vector<float, TempAllocator<float>>& adjustedNodeShrinkProportions,
	size_t startIdx,
	size_t endIdx,
	float maxCrossAxisSize,
	float remainingSpace,
	float totalGrowProportion,
	float totalShrinkProportion,
	float crossAxisPos,
	bool reverse,
	bool isRow,
	bool doShrink,
	float crossAxisSpacingBefore,
	float crossAxisSpacingAfter,
	uint8 autoSizeComputePass)
{
	const SBuildingBlocks_BoxData padding = m_rSceneNode.GetPaddingValues();
	const Vec4 localBorders = m_rSceneNode.GetLocalBorderWidths();
	const Vec4 borders = m_rSceneNode.GetBorderWidths();
	const Vec3 contentSize = m_rSceneNode.GetContentSize();
	const float axisSpacing = m_rSceneNode.GetField(isRow ? EBuildingBlocksNumberField::FlexColumnSpacing : EBuildingBlocksNumberField::FlexRowSpacing);

	const int count = static_cast<int>(endIdx) - static_cast<int>(startIdx);
	const float totalProportion = (totalGrowProportion > 0.0f) ? totalGrowProportion : totalShrinkProportion;

	float flexSpace = 0.0f;
	float leftoverSpace = 0.0f;
	if (totalProportion > 0.0f && totalProportion < 1.0f)
	{
		leftoverSpace = (1.0f - totalProportion) * remainingSpace;
		flexSpace = remainingSpace;
	}
	else if (totalProportion > 1.0f)
	{
		flexSpace = remainingSpace;
	}
	else
	{
		leftoverSpace = remainingSpace;
	}
	const float adjustedTotalProportion = std::max(1.0f, totalProportion);

	float axisStartOffset = 0.0f;
	float axisGap = 0.0f;
	switch (GetFlexAxisJustificationAsEnum())
	{
	case EBuildingBlocks_FlexAxisJustification::End:
		axisStartOffset = leftoverSpace;
		break;
	case EBuildingBlocks_FlexAxisJustification::Center:
		axisStartOffset = leftoverSpace * 0.5f;
		break;
	case EBuildingBlocks_FlexAxisJustification::SpaceBetween:
		axisGap = leftoverSpace / static_cast<float>(std::max(1, count - 1));
		break;
	case EBuildingBlocks_FlexAxisJustification::SpaceAround:
		axisGap = leftoverSpace / static_cast<float>(std::max(1, count));
		axisStartOffset = axisGap * 0.5f;
		break;
	case EBuildingBlocks_FlexAxisJustification::SpaceEvenly:
		axisGap = leftoverSpace / static_cast<float>(std::max(1, count + 1));
		axisStartOffset = axisGap;
		break;
	case EBuildingBlocks_FlexAxisJustification::Stretch:
		if (!isRow)
		{
			maxCrossAxisSize = std::max(0.0f, maxCrossAxisSize);
		}
		break;
	default:
		break;
	}

	const float borderRight = autoSizeComputePass > 0 ? localBorders.y : borders.y;
	const float borderLeft = autoSizeComputePass > 0 ? localBorders.w : borders.w;
	const float borderBottom = autoSizeComputePass > 0 ? localBorders.z : borders.z;
	const float borderTop = autoSizeComputePass > 0 ? localBorders.x : borders.x;

	const size_t firstVisualIdx = reverse ? (endIdx - 1) : startIdx;
	const size_t lastVisualIdx = reverse ? startIdx : (endIdx - 1);
	const ptrdiff_t step = reverse ? -1 : 1;

	float currAxisPos = axisStartOffset;
	for (ptrdiff_t idx = static_cast<ptrdiff_t>(firstVisualIdx);
		idx >= static_cast<ptrdiff_t>(startIdx) && idx < static_cast<ptrdiff_t>(endIdx);
		idx += step)
	{
		const size_t i = static_cast<size_t>(idx);
		CBuildingBlocks_SceneNode* pNode = nodeStorage[i];
		const SBuildingBlocks_BoxData nodeMargins = pNode->GetMarginValues();
		const Vec3 nodePivot = pNode->GetPivot();
		const float nodeProportion = (totalGrowProportion > 0.0f)
			? adjustedNodeGrowProportions[i]
			: adjustedNodeShrinkProportions[i];

		const float nodeMarginX = nodeMargins.m_left + nodeMargins.m_right;
		const float nodeMarginY = nodeMargins.m_top + nodeMargins.m_bottom;
		const float halfAxisSpacing = axisSpacing * 0.5f;

		const Vec3& rNodeSize = nodeSizes[i];
		float totalNodeAxisSize = isRow ? rNodeSize.x : rNodeSize.y;
		float totalNodeCrossSize = isRow ? rNodeSize.y : rNodeSize.x;
		float innerNodeCrossSize = totalNodeCrossSize - (isRow ? nodeMarginY : nodeMarginX);
		float crossAxisOffset = isRow ? nodeMargins.m_top : nodeMargins.m_left;

		const float crossDifference = maxCrossAxisSize - totalNodeCrossSize;
		if (crossDifference > 0.0f)
		{
			switch (GetFlexItemAlignmentAsEnum())
			{
			case EBuildingBlocks_FlexItemAlignment::End:
				crossAxisOffset += crossDifference;
				break;
			case EBuildingBlocks_FlexItemAlignment::Center:
				crossAxisOffset += crossDifference * 0.5f;
				break;
			case EBuildingBlocks_FlexItemAlignment::Stretch:
			{
				innerNodeCrossSize = maxCrossAxisSize - (isRow ? nodeMarginY : nodeMarginX);
				const float stretchedCross = std::max(1.1920929e-7f, innerNodeCrossSize);
				const Vec3 resizedLayoutSize = isRow
					? Vec3(std::max(1.1920929e-7f, totalNodeAxisSize - nodeMarginX), stretchedCross, rNodeSize.z)
					: Vec3(stretchedCross, std::max(1.1920929e-7f, totalNodeAxisSize - nodeMarginY), rNodeSize.z);
				pNode->SetLayoutSize(resizedLayoutSize);
				break;
			}
			default:
				break;
			}
		}

		if (nodeProportion > 0.0f)
		{
			totalNodeAxisSize += (nodeProportion / adjustedTotalProportion) * flexSpace;
			const Vec3 resizedLayoutSize = isRow
				? Vec3(std::max(1.1920929e-7f, totalNodeAxisSize - nodeMarginX), std::max(1.1920929e-7f, innerNodeCrossSize), rNodeSize.z)
				: Vec3(std::max(1.1920929e-7f, innerNodeCrossSize), std::max(1.1920929e-7f, totalNodeAxisSize - nodeMarginY), rNodeSize.z);
			pNode->SetLayoutSize(resizedLayoutSize);
		}

		float axisSpacingBefore = halfAxisSpacing;
		float axisSpacingAfter = halfAxisSpacing;
		if (i == firstVisualIdx)
		{
			axisSpacingBefore = isRow ? (borderLeft + padding.m_left) : (borderTop + padding.m_top);
		}
		if (i == lastVisualIdx)
		{
			axisSpacingAfter = isRow ? (borderRight + padding.m_right) : (borderBottom + padding.m_bottom);
		}

		const float innerNodeAxisSize = totalNodeAxisSize - (isRow ? nodeMarginX : nodeMarginY);
		const Vec3 targetPos = isRow
			? Vec3(
				currAxisPos + nodeMargins.m_left + innerNodeAxisSize * nodePivot.x,
				crossAxisPos + crossAxisOffset + innerNodeCrossSize * nodePivot.y,
				0.0f)
			: Vec3(
				crossAxisPos + crossAxisOffset + innerNodeCrossSize * nodePivot.x,
				currAxisPos + nodeMargins.m_top + innerNodeAxisSize * nodePivot.y,
				0.0f);

		if (CBuildingBlocks_LayoutItemCommonPolicy* pItemCommonPolicy = pNode->QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
		{
			pItemCommonPolicy->SetLayoutPosition(targetPos);
		}
		else
		{
			pNode->SetLayoutPosition(targetPos);
		}

		const Vec4 adjacentSpacing = isRow
			? Vec4(crossAxisSpacingBefore, crossAxisSpacingAfter, axisSpacingBefore, axisSpacingAfter)
			: Vec4(axisSpacingAfter, axisSpacingBefore, crossAxisSpacingAfter, crossAxisSpacingBefore);
		pNode->SetAdjacentSpacing(adjacentSpacing);

		const Vec3 topLeft(
			targetPos.x - innerNodeAxisSize * nodePivot.x,
			targetPos.y - innerNodeCrossSize * nodePivot.y,
			0.0f);
		const Vec3 finalTopLeft = isRow
			? topLeft
			: Vec3(
				targetPos.x - innerNodeCrossSize * nodePivot.x,
				targetPos.y - innerNodeAxisSize * nodePivot.y,
				0.0f);
		const Vec3 finalLayoutSize = pNode->GetLayoutSize();
		m_layoutBounds.Add(finalTopLeft);
		m_layoutBounds.Add(finalTopLeft + finalLayoutSize);

		currAxisPos += totalNodeAxisSize + axisSpacing + axisGap;
	}
}

uint16 CBuildingBlocks_FlexContainerPolicy::GetReorderIndexFromBounds(
	const Vec4& bounds,
	const Vec3& cursorPos,
	uint16 boundsIdx) const
{
	const EBuildingBlocks_FlexWrap::Enum flexWrap = GetFlexWrapAsEnum();
	const EBuildingBlocks_FlexDirection::Enum flexDirection = GetFlexDirectionAsEnum();
	const bool isReverse = flexDirection == EBuildingBlocks_FlexDirection::RowReverse
		|| flexDirection == EBuildingBlocks_FlexDirection::ColumnReverse;

	const Vec2 topLeft(bounds.x - 1.0f, bounds.y - 1.0f);
	const Vec2 topRight(bounds.x + bounds.z + 1.0f, bounds.y - 1.0f);
	const Vec2 bottomRight(bounds.x + bounds.z + 1.0f, bounds.y + bounds.w + 1.0f);
	const Vec2 bottomLeft(bounds.x - 1.0f, bounds.y + bounds.w + 1.0f);
	const Vec2 cursor2D(cursorPos.x, cursorPos.y);

	bool isAfter = false;
	if (isReverse)
	{
		if (flexWrap != EBuildingBlocks_FlexWrap::WrapReverse)
		{
			if (flexDirection == EBuildingBlocks_FlexDirection::ColumnReverse)
			{
				isAfter = WithinTri(cursor2D, topRight, topLeft, bottomRight);
			}
			else if (flexDirection == EBuildingBlocks_FlexDirection::RowReverse)
			{
				isAfter = WithinTri(cursor2D, bottomLeft, bottomRight, topLeft);
			}
			else
			{
				isAfter = WithinTri(cursor2D, topLeft, bottomLeft, topRight);
			}
			return isAfter ? static_cast<uint16>(boundsIdx + 1) : boundsIdx;
		}
	}
	else if (flexWrap != EBuildingBlocks_FlexWrap::WrapReverse)
	{
		isAfter = WithinTri(cursor2D, bottomRight, topRight, bottomLeft);
		return isAfter ? static_cast<uint16>(boundsIdx + 1) : boundsIdx;
	}

	if (flexDirection == EBuildingBlocks_FlexDirection::Row)
	{
		isAfter = WithinTri(cursor2D, topRight, topLeft, bottomRight);
	}
	else if (flexDirection == EBuildingBlocks_FlexDirection::Column)
	{
		isAfter = WithinTri(cursor2D, bottomLeft, bottomRight, topLeft);
	}
	else
	{
		isAfter = WithinTri(cursor2D, topLeft, bottomLeft, topRight);
	}
	return isAfter ? static_cast<uint16>(boundsIdx + 1) : boundsIdx;
}
