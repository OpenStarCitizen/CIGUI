#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "PaintObjectHandle.h"

class CBuildingBlocks_LineListSceneNode;
struct IEntityComponentUIPaintRenderNode;

class CBuildingBlocks_LineListPaintRenderer : public CBuildingBlocks_BasePaintRenderer
{
public:
	CBuildingBlocks_LineListPaintRenderer(
		CBuildingBlocks_LineListSceneNode& rLineListNode,
		IEntityComponentUIPaintRenderNode& rRenderNode)
		: CBuildingBlocks_BasePaintRenderer(rLineListNode, rRenderNode)
		, m_rLineListNode(&rLineListNode)
	{
	}

	virtual ~CBuildingBlocks_LineListPaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1095781452u;
	}

	virtual uint32 GetType() const override
	{
		return 1095781452u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;

private:
	const CBuildingBlocks_LineListSceneNode* m_rLineListNode;
	TPaintObjectHandle m_strokeHandle;
};
