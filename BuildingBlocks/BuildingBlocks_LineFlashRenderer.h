#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"

class CBuildingBlocks_LineSceneNode;
struct IBuildingBlocksFlashService;

class CBuildingBlocks_LineFlashRenderer : public CBuildingBlocks_BaseFlashRenderer
{
public:
	CBuildingBlocks_LineFlashRenderer(
		CBuildingBlocks_LineSceneNode& rLineNode,
		IBuildingBlocksFlashService& rFlashService)
		: CBuildingBlocks_BaseFlashRenderer(rLineNode, rFlashService)
		, m_rLineNode(&rLineNode)
	{
	}

	virtual ~CBuildingBlocks_LineFlashRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279674700u;
	}

	virtual uint32 GetType() const override
	{
		return 1279674700u;
	}

protected:
	virtual void OnBuildDrawCommands() override;

private:
	const CBuildingBlocks_LineSceneNode* m_rLineNode;
};
