#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

class CBuildingBlocks_OverflowPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_OverflowPolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment);
	virtual ~CBuildingBlocks_OverflowPolicy() override = default;

	EBuildingBlocks_OverflowBehavior::Enum GetOverflowBehavior() const;

	virtual uint32 GetType() const override
	{
		return 0x574C464Fu;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
};
