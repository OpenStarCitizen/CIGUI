#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"
#include <CryCore/BaseTypes.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksFlashService;

class CBuildingBlocks_PolygonFlashRenderer : public CBuildingBlocks_BaseFlashRenderer
{
public:
	CBuildingBlocks_PolygonFlashRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksFlashService& rFlashService)
		: CBuildingBlocks_BaseFlashRenderer(rSceneNode, rFlashService)
	{
	}

	virtual ~CBuildingBlocks_PolygonFlashRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279678800u;
	}

	virtual uint32 GetType() const override
	{
		return 1279678800u;
	}

protected:
	virtual void OnBuildDrawCommands() override;
};
