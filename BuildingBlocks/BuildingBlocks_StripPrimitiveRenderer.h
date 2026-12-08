#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include <CryCore/BaseTypes.h>
#include <CryString/CryString.h>

class CBuildingBlocks_StripSceneNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct SPrimitiveStrip;

class CBuildingBlocks_StripPrimitiveRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	CBuildingBlocks_StripPrimitiveRenderer(
		CBuildingBlocks_StripSceneNode& rStripNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService);
	~CBuildingBlocks_StripPrimitiveRenderer() override = default;

	uint32 GetType() const override { return 1297110099u; }

protected:
	void OnActivate() override;
	void OnDeactivate() override;
	void OnUpdate() override;
	void OnRefreshUVs() override;

private:
	CBuildingBlocks_StripSceneNode* m_rStripNode;
	SPrimitiveStrip* m_pPrimStrip;
	CryStringT<char> m_materialOverrideName;
	uint8 m_boundsResetCounter;
};
