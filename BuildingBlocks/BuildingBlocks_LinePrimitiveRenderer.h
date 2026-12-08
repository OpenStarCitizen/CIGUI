#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include <CryCore/BaseTypes.h>

class CBuildingBlocks_LineSceneNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct SPrimitiveLine;

class CBuildingBlocks_LinePrimitiveRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	CBuildingBlocks_LinePrimitiveRenderer(
		CBuildingBlocks_LineSceneNode& rLineNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
		: CBuildingBlocks_BasePrimitiveRenderer(rLineNode, rPrimitiveService, false)
		, m_rLineNode(&rLineNode)
		, m_pPrim(nullptr)
		, m_addedToService(false)
	{
	}

	virtual ~CBuildingBlocks_LinePrimitiveRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1297107276u;
	}

	virtual uint32 GetType() const override
	{
		return 1297107276u;
	}

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;
	virtual void OnRefreshUVs() override;

private:
	CBuildingBlocks_LineSceneNode* m_rLineNode;
	SPrimitiveLine* m_pPrim;
	bool m_addedToService;
};
