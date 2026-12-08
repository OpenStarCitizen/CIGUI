#pragma once

#include "Interfaces/IRenderPaintSVG.h"
#include "PaintObjectHandle.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Vector2.h>
#include <CryThreading/IJobManager.h>

class CBuildingBlocks_BasePaintRenderer;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksPreviewScene;
struct IEntityComponentUIPaintRenderNode;
struct SBuildingBlocks_PaintClippingData;
struct SBuildingBlocks_SceneOrderingProfileKey;
struct SPaintSVGElementDataBase;

struct IPaintSVGEntry
{
	virtual ~IPaintSVGEntry() = default;
	virtual void OnSVGElementLoaded(const SPaintSVGElementDataBase* pSVGElementData) = 0;
	virtual SBackgroundWorkState* GetBackgroundWorkState() = 0;
};

struct SRenderPaintStaticSVG : public IRenderPaintSVG
{
	SRenderPaintStaticSVG(
		CBuildingBlocks_BasePaintRenderer& rPaintRenderer,
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rPaintService,
		IBuildingBlocksPreviewScene& rPreviewScene,
		SBuildingBlocks_SceneOrderingProfileKey& rObjectOrderKey,
		float sortValue,
		SBuildingBlocks_PaintClippingData& rClippingData);
	virtual ~SRenderPaintStaticSVG() override = default;

	virtual void PrepareUpdate() override {}
	virtual void Activate() override;
	virtual void Deactivate() override;
	virtual void Update() override;
	virtual IRenderPaintSVG::EType GetType() const override { return IRenderPaintSVG::STATIC; }

	TPaintObjectHandle m_handle;
	CBuildingBlocks_BasePaintRenderer* m_rRenderer = nullptr;
	CBuildingBlocks_SceneNode* m_rShapeNode = nullptr;
	IEntityComponentUIPaintRenderNode* m_rPaintService = nullptr;
	IBuildingBlocksPreviewScene* m_rPreviewScene = nullptr;
	SBuildingBlocks_SceneOrderingProfileKey* m_rObjectOrderKey = nullptr;
	SBuildingBlocks_PaintClippingData* m_rClippingData = nullptr;
	Vec2_tpl<float> m_viewBoxDimensions = Vec2_tpl<float>(0.0f, 0.0f);
	float m_sortValue = 0.0f;
};

struct SRenderPaintDynamicSVG
	: public IRenderPaintSVG
	, public IPaintSVGEntry
{
	SRenderPaintDynamicSVG(
		CBuildingBlocks_BasePaintRenderer& rPaintRenderer,
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rPaintService,
		IBuildingBlocksPreviewScene& rPreviewScene,
		SBuildingBlocks_SceneOrderingProfileKey& rObjectOrderKey,
		float sortValue,
		SBuildingBlocks_PaintClippingData& rClippingData);
	virtual ~SRenderPaintDynamicSVG() override;

	virtual void PrepareUpdate() override;
	virtual void Activate() override;
	virtual void Deactivate() override;
	virtual void Update() override;
	virtual IRenderPaintSVG::EType GetType() const override { return static_cast<IRenderPaintSVG::EType>(2); }

	virtual void OnSVGElementLoaded(const SPaintSVGElementDataBase* pSVGElementData) override;
	virtual SBackgroundWorkState* GetBackgroundWorkState() override;

	void LoadFile();
	void UnloadFile();

	TPaintObjectHandle m_fillHandle;
	TPaintObjectHandle m_strokeHandle;
	const SPaintSVGElementDataBase* m_pSVGElementDatabase = nullptr;
	const SPaintSVGElementDataBase* m_pLoadedSVGElementDatabase = nullptr;
	CBuildingBlocks_BasePaintRenderer* m_rRenderer = nullptr;
	CBuildingBlocks_SceneNode* m_rShapeNode = nullptr;
	IEntityComponentUIPaintRenderNode* m_rPaintService = nullptr;
	IBuildingBlocksPreviewScene* m_rPreviewScene = nullptr;
	SBuildingBlocks_SceneOrderingProfileKey* m_rObjectOrderKey = nullptr;
	SBuildingBlocks_PaintClippingData* m_rClippingData = nullptr;
	SBackgroundWorkState m_backgroundWorkState;
	Vec2_tpl<float> m_viewBoxDimensions = Vec2_tpl<float>(0.0f, 0.0f);
	float m_sortValue = 0.0f;
};
