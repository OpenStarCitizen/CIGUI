#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include <CryCore/BaseTypes.h>

class CBuildingBlocks_SliceSceneNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct IPickableObject;
struct SPrimitiveSegmentedQuad;

class CBuildingBlocks_SlicePrimitiveRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	enum class EHiddenReason : uint8
	{
		eHR_InvalidSlice = 0,
		eHR_ClippedHost = 1
	};

	CBuildingBlocks_SlicePrimitiveRenderer(
		CBuildingBlocks_SliceSceneNode& rSliceNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService);
	~CBuildingBlocks_SlicePrimitiveRenderer() override = default;

	void Update() override;
	uint32 GetType() const override { return 1297108051u; }

protected:
	void OnActivate() override;
	void OnDeactivate() override;

private:
	void RemovePrimFromService();

	const CBuildingBlocks_SliceSceneNode* m_rSliceNode;
	SPrimitiveSegmentedQuad* m_pPrim;
	IPickableObject* m_pPickableObject;
	bool m_addedToService;
};
