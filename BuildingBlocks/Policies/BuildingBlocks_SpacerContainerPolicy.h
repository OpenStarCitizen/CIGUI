#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_LayoutBasePolicy.h"
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <vector>

struct SBuildingBlocks_SpacerContainer;

class CBuildingBlocks_SpacerContainerPolicy : public CBuildingBlocks_LayoutBasePolicy
{
public:
	struct SLayoutItem
	{
		Vec3_tpl<float> m_offset;
		CBuildingBlocks_SceneNode* m_pNode = nullptr;
		uint32 m_frameID = 0;

		SLayoutItem(const Vec3_tpl<float>& offset, CBuildingBlocks_SceneNode* pNode, uint32 frameID)
			: m_offset(offset)
			, m_pNode(pNode)
			, m_frameID(frameID)
		{
		}

		Vec3_tpl<float> CalcOrigin() const;
		AABB_tpl<float> CalcBounds(float spacing, float boundsScale) const;
	};

	CBuildingBlocks_SpacerContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_LayoutPolicyBase& rWidgetDef);
	CBuildingBlocks_SpacerContainerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_SpacerContainer& rWidgetDef);
	virtual ~CBuildingBlocks_SpacerContainerPolicy() override = default;

	virtual bool PrepareUpdate() override;

	virtual uint32 GetType() const override
	{
		return 0x52435053u;
	}

	virtual void ProcessLayout(uint8 autoSizeComputePass) override;

private:
	const float m_pushSpeed;
	const float m_spacing;
	const float m_boundsScale;
	const float m_recoveryScale;
	const bool m_useSphere;
	std::vector<SLayoutItem> m_layoutItems;
	float m_frameTimeRemainder;
	bool m_isRecovering;
};
