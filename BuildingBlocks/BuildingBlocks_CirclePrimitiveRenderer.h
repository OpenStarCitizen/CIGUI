#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include <CryCore/BaseTypes.h>

class CBuildingBlocks_CircleSceneNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct IPickableObject;
struct SPrimitiveRing;

class CBuildingBlocks_CirclePrimitiveRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	CBuildingBlocks_CirclePrimitiveRenderer(
		CBuildingBlocks_CircleSceneNode& rCircleNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService,
		bool usingRadialUVs);
	virtual ~CBuildingBlocks_CirclePrimitiveRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1297109571u;
	}

	virtual uint32 GetType() const override
	{
		return 1297109571u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;
	virtual void OnRefreshUVs() override;

	void RemovePickable();

private:
	void AddPrimToService(SPrimitiveRing* pPrim, bool& rAddedToService);

	const bool m_usingRadialUVs;
	IPickableObject* m_pPickableObject;
	SPrimitiveRing* m_pStrokePrim;
	SPrimitiveRing* m_pFillPrim;
	bool m_addedStrokeToService;
	bool m_addedFillToService;
};
