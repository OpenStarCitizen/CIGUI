#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

class CBuildingBlocks_PaddingPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_PaddingPolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment);
	virtual ~CBuildingBlocks_PaddingPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x50444150u;
	}

protected:
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
};
