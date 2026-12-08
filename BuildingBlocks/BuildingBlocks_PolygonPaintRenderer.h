#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "PaintObjectHandle.h"
#include <CryCore/BaseTypes.h>

class CBuildingBlocks_SceneNode;
struct IEntityComponentUIPaintRenderNode;

class CBuildingBlocks_PolygonPaintRenderer : public CBuildingBlocks_BasePaintRenderer
{
public:
	CBuildingBlocks_PolygonPaintRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rRenderNode)
		: CBuildingBlocks_BasePaintRenderer(rSceneNode, rRenderNode)
	{
	}

	virtual ~CBuildingBlocks_PolygonPaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1095784784u;
	}

	virtual uint32 GetType() const override
	{
		return 1095784784u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;

private:
	void UpdateDraw(TPaintObjectHandle& rShapeHandle);

	TPaintObjectHandle m_fillHandle;
	TPaintObjectHandle m_strokeHandle;
};
