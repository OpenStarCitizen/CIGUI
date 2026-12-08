#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_Interactions;

class CBuildingBlocks_InteractionPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_InteractionPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_Interactions& rPolicyDef);
	virtual ~CBuildingBlocks_InteractionPolicy() override = default;

	virtual uint32 GetType() const override { return 1347702345u; }

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
};
