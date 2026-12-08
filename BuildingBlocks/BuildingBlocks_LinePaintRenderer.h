#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "PaintObjectHandle.h"

class CBuildingBlocks_LineSceneNode;
struct IEntityComponentUIPaintRenderNode;

class CBuildingBlocks_LinePaintRenderer : public CBuildingBlocks_BasePaintRenderer
{
public:
	CBuildingBlocks_LinePaintRenderer(
		CBuildingBlocks_LineSceneNode& rLineNode,
		IEntityComponentUIPaintRenderNode& rRenderNode)
		: CBuildingBlocks_BasePaintRenderer(rLineNode, rRenderNode)
		, m_rLineNode(&rLineNode)
	{
	}

	virtual ~CBuildingBlocks_LinePaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1380993356u;
	}

	virtual uint32 GetType() const override
	{
		return 1380993356u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;

private:
	const CBuildingBlocks_LineSceneNode* m_rLineNode;
	TPaintObjectHandle m_strokeHandle;
};
