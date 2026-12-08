#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Math/Cry_Vector4.h>
#include <vector>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_GridPackContainer;
struct SBuildingBlocks_LayoutPolicyBase;

class CBuildingBlocks_GridPackContainerPolicy : public CBuildingBlocks_LayoutBasePolicy
{
public:
	CBuildingBlocks_GridPackContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_LayoutPolicyBase& rDef);
	CBuildingBlocks_GridPackContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_GridPackContainer& rWidgetDef);
	virtual ~CBuildingBlocks_GridPackContainerPolicy() override = default;

	virtual uint32 GetType() const override { return 1263551559u; }

	virtual void ProcessLayout(uint8 autoSizeComputePass) override;
	virtual EBuildingBlocks_UnidirectionalScrollDirection::Enum GetImpliedScrollDirection() const override;
	virtual SBuildingBlocks_VirtualScrollPosition CalculateVirtualScrollPosition(const Vec3& absoluteScrollPos) const override;
	virtual uint64 CalculateVisualElementCount() const override;

protected:
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;

private:
	EBuildingBlocks_GridPackDirection::Enum GetGridPackDirectionAsEnum() const;
	Vec4 Pack(std::vector<Vec4, TempAllocator<Vec4>>& spaces, const Vec4& nodeRect) const;
	static void MergeRects(std::vector<Vec4, TempAllocator<Vec4>>& spaces);

	const SBuildingBlocks_GridPackContainer* const m_pWidgetDef;
};
