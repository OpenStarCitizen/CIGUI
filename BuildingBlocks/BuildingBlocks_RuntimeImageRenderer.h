#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeImageSceneNode.h"
#include <CryCore/BaseTypes.h>

struct IEntityComponentUIPrimitiveRenderNode;
struct IPickableObject;
struct SPrimitiveSegmentedQuad;

class CBuildingBlocks_RuntimeImageRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	CBuildingBlocks_RuntimeImageRenderer(
		CBuildingBlocks_RuntimeImageSceneNode& rRuntimeImageNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
		: CBuildingBlocks_BasePrimitiveRenderer(
			rRuntimeImageNode,
			rPrimitiveService,
			!rRuntimeImageNode.GetField(EBuildingBlocksBooleanField::PrimitiveIsGrouped))
		, m_rRuntimeImageNode(&rRuntimeImageNode)
		, m_pPrim(nullptr)
		, m_pPickableObject(nullptr)
		, m_addedToService(false)
	{
	}

	virtual ~CBuildingBlocks_RuntimeImageRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1297110098u;
	}

	virtual uint32 GetType() const override
	{
		return 1297110098u;
	}

	virtual void Update() override;

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;

private:
	void RemovePrimFromService();

	const CBuildingBlocks_RuntimeImageSceneNode* m_rRuntimeImageNode = nullptr;
	SPrimitiveSegmentedQuad* m_pPrim = nullptr;
	IPickableObject* m_pPickableObject = nullptr;
	bool m_addedToService = false;
};
