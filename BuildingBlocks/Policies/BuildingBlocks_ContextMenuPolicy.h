#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_ContextMenuPolicyDef;

class CBuildingBlocks_ContextMenuPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_ContextMenuPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_ContextMenuPolicyDef& rWidgetDef);
	virtual ~CBuildingBlocks_ContextMenuPolicy() override = default;

	virtual bool PrepareUpdate() override;

	virtual uint32 GetType() const override
	{
		return 1297634371u;
	}

private:
	const SBuildingBlocks_ContextMenuPolicyDef& m_rWidgetDef;
};
