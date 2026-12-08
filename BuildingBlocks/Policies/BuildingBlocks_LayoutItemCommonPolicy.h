#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <CryMath/Cry_Vector3.h>
#include <CrySystem/TimeValue.h>

struct SBuildingBlocks_LayoutItemCommon;

class CBuildingBlocks_LayoutItemCommonPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_LayoutItemCommonPolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_LayoutItemCommonPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_LayoutItemCommon& rWidgetDef);
	virtual ~CBuildingBlocks_LayoutItemCommonPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x4E52544Cu;
	}

	void SetLayoutPosition(const Vec3_tpl<float>& rTargetPosition);
	bool IncrementTransition();
	void OrderChanged(int64 order);

	Vec3_tpl<float> GetTargetPosition() const
	{
		if (m_rSceneNode.GetField(EBuildingBlocksNumberField::LayoutTransitionDuration) > 0.0f)
		{
			return m_targetPosition;
		}
		return m_rSceneNode.GetLayoutPosition();
	}

protected:
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;

private:
	Vec3_tpl<float> m_targetPosition;
	Vec3_tpl<float> m_originPosition;
	const SBuildingBlocks_LayoutItemCommon* const m_pWidgetDef;
	CTimeValue m_startTime;
	bool m_isInitialized;
	bool m_done;
};
