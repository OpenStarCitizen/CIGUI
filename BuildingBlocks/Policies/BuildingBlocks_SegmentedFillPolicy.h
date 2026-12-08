#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

struct SBuildingBlocks_SegmentedFill;

class CBuildingBlocks_SegmentedFillPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_SegmentedFillPolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_SegmentedFillPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_SegmentedFill& rDef);
	virtual ~CBuildingBlocks_SegmentedFillPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x46474553u;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
	virtual const Color_tpl<uint8>& GetColorField(EBuildingBlocksColorField::Enum field) const override;

private:
	const Color_tpl<uint8> m_segmentColor;
};
