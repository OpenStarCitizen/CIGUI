#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

struct SBuildingBlocks_RadialTransform;

class CBuildingBlocks_RadialTransformPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_RadialTransformPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_RadialTransform& rPolicyDef);
	virtual ~CBuildingBlocks_RadialTransformPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x54444152u;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
};
