#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

class CBuildingBlocks_MarginPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_MarginPolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment);
	virtual ~CBuildingBlocks_MarginPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x4752414Du;
	}

protected:
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
};
