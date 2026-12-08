#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

struct SBuildingBlocks_PrimitiveSettingsDef;

class CBuildingBlocks_PrimitivePolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_PrimitivePolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_PrimitiveSettingsDef& rPolicyDef);
	virtual ~CBuildingBlocks_PrimitivePolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x4D495250u;
	}

protected:
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
};
