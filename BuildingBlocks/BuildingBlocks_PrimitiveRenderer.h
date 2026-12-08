#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include <CryCore/BaseTypes.h>

class CBuildingBlocks_SceneNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct IPickableObject;
struct SPrimitiveSegmentedBox;
struct SPrimitiveSegmentedQuad;

class CBuildingBlocks_PrimitiveRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	enum class EHiddenReason : uint8
	{
		eHR_HitTestOnly = 0
	};

	CBuildingBlocks_PrimitiveRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService);
	virtual ~CBuildingBlocks_PrimitiveRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1296650832u;
	}

	virtual uint32 GetType() const override
	{
		return 1296650832u;
	}

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;
	virtual void OnRefreshUVs() override;

private:
	template <typename TPrimitive>
	TPrimitive* CreatePrimitive();

	template <typename TPrimitive>
	void DestroyPrimitive(TPrimitive*& pPrimitive);

	SPrimitiveSegmentedBox* m_pPrimBoxBackground = nullptr;
	SPrimitiveSegmentedQuad* m_pPrimQuadBackground = nullptr;
	IPickableObject* m_pPickableObject = nullptr;
};
