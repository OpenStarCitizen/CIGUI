#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.h"

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_LayoutPolicyBase;
struct SBuildingBlocks_StackContainer;

class CBuildingBlocks_StackContainerPolicy : public CBuildingBlocks_LayoutBasePolicy
{
public:
	CBuildingBlocks_StackContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_LayoutPolicyBase& rBaseDef);
	CBuildingBlocks_StackContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_StackContainer& rWidgetDef);
	virtual ~CBuildingBlocks_StackContainerPolicy() override = default;

	virtual uint32 GetType() const override { return 1262572627u; }

	virtual void ProcessLayout(uint8 autoSizeComputePass) override;
	virtual EBuildingBlocks_UnidirectionalScrollDirection::Enum GetImpliedScrollDirection() const override;
	virtual SBuildingBlocks_VirtualScrollPosition CalculateVirtualScrollPosition(const Vec3_tpl<float>& absoluteScrollPos) const override;
	virtual uint64 CalculateVisualElementCount() const override;

protected:
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;

private:
	EBuildingBlocks_StackDirection::Enum GetStackDirection() const;

	const SBuildingBlocks_StackContainer* const m_pWidgetDef;
};
