#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"

class CBuildingBlocks_LineListSceneNode;
struct IBuildingBlocksFlashService;

class CBuildingBlocks_LineListFlashRenderer : public CBuildingBlocks_BaseFlashRenderer
{
public:
	CBuildingBlocks_LineListFlashRenderer(
		CBuildingBlocks_LineListSceneNode& rLineListNode,
		IBuildingBlocksFlashService& rFlashService)
		: CBuildingBlocks_BaseFlashRenderer(rLineListNode, rFlashService)
		, m_rLineListNode(&rLineListNode)
	{
	}

	virtual ~CBuildingBlocks_LineListFlashRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279675468u;
	}

	virtual uint32 GetType() const override
	{
		return 1279675468u;
	}

protected:
	virtual void OnBuildDrawCommands() override;

private:
	const CBuildingBlocks_LineListSceneNode* m_rLineListNode;
};
