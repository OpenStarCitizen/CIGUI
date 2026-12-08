#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Math/Cry_Geo.h>
#include <vector>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_FlexContainer;
struct SBuildingBlocks_LayoutPolicyBase;

class CBuildingBlocks_FlexContainerPolicy : public CBuildingBlocks_LayoutBasePolicy
{
public:
	CBuildingBlocks_FlexContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_LayoutPolicyBase& rDef);
	CBuildingBlocks_FlexContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_FlexContainer& rWidgetDef);
	virtual ~CBuildingBlocks_FlexContainerPolicy() override = default;

	virtual void ProcessLayout(uint8 autoSizeComputePass) override;
	virtual EBuildingBlocks_UnidirectionalScrollDirection::Enum GetImpliedScrollDirection() const override;

	virtual uint32 GetType() const override
	{
		return 1480936518u;
	}

protected:
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
	virtual uint16 GetReorderIndexFromBounds(const Vec4& bounds, const Vec3& cursorPos, uint16 boundsIdx) const override;

private:
	EBuildingBlocks_FlexDirection::Enum GetFlexDirectionAsEnum() const;
	EBuildingBlocks_FlexWrap::Enum GetFlexWrapAsEnum() const;
	EBuildingBlocks_FlexAxisJustification::Enum GetFlexAxisJustificationAsEnum() const;
	EBuildingBlocks_FlexAxisJustification::Enum GetFlexCrossAxisJustificationAsEnum() const;
	EBuildingBlocks_FlexItemAlignment::Enum GetFlexItemAlignmentAsEnum() const;

	void JustifyElements(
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
		uint8 autoSizeComputePass);

	const SBuildingBlocks_FlexContainer* const m_pWidgetDef;
	float m_flexAxisTotalSize;
	float m_flexCrossAxisTotalSize;
};
