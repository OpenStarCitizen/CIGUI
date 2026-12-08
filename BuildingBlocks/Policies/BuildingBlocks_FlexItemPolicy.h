#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_FlexItem;

class CBuildingBlocks_FlexItemPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_FlexItemPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_FlexItemPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_FlexItem& rWidgetDef);
	virtual ~CBuildingBlocks_FlexItemPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 1230523462u;
	}

protected:
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;

private:
	const SBuildingBlocks_FlexItem* const m_pWidgetDef;
};
