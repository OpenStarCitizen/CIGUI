#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_SceneOrderingProfile.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Interfaces/IRenderPaintSVG.h"
#include "PaintClippingData.h"
#include "PaintDrawCommands.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>
#include <ICIGUI/IEntityComponentUIPaintRenderNode.h>
#include <memory>

class CBuildingBlocks_BorderPolicy;
struct IBuildingBlocks_SceneOrderingProfile;
struct IDebugGUI;
struct TPaintObjectHandle;

class CBuildingBlocks_BasePaintRenderer : public CBuildingBlocks_BaseRenderer
{
public:
	CBuildingBlocks_BasePaintRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rPaintService);

	virtual ~CBuildingBlocks_BasePaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1380991298u;
	}

	virtual uint32 GetType() const override
	{
		return 1380991298u;
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "Paint";
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return EBuildingBlocks_RendererType::Paint;
	}

	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() override
	{
		return m_pSceneOrderingProfile.get();
	}

	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate();

	void AddPaintCommand(const TPaintObjectHandle& rHandle, const IBuildingBlocks_PaintCommand& rCommand) const
	{
		m_rPaintService->AddPaintCommand(rHandle, rCommand);
	}

	bool ShouldRedraw() const
	{
		return m_rSceneNode->IsVisible()
			&& m_clippingData.clipRect.z > m_clippingData.clipRect.x
			&& m_clippingData.clipRect.w > m_clippingData.clipRect.y;
	}

	void SetTransformCommand(const TPaintObjectHandle& rHandle);
	void SetAlphaCommand(const TPaintObjectHandle& rHandle);
	void SetObjectDirty();

protected:
	virtual void Register() override;
	virtual void Unregister() override;

	CryStringT<char> GetBaseObjectName() const;
	float GetStrokeAlignmentOffset() const;

	CBuildingBlocks_SceneNode* m_rSceneNode;
	IEntityComponentUIPaintRenderNode* m_rPaintService;
	uint32 m_node = 0u;
	std::unique_ptr<IBuildingBlocks_SceneOrderingProfile> m_pSceneOrderingProfile;
	SBuildingBlocks_SceneOrderingProfileKey m_objectOrderKey;
	SBuildingBlocks_SceneOrderingProfileKey m_subObjectOrderKey;
	SBuildingBlocks_PaintClippingData m_clippingData;
	TPaintObjectHandle m_backgroundFillHandle;
	std::unique_ptr<IRenderPaintSVG> m_pSVGHandler;
	Vec3_tpl<float> m_currentPoint;
	uint32 m_currentCurveCount = 0u;
	uint32 m_fillSegmentCount = 0u;
	bool m_strokeExtendOnInit = false;
	bool m_alwaysDynamic = false;
	float m_sortingLayerValue = -1.0f;
	CryStringT<char> m_svgFilePath;
	bool m_svgFileExists = false;
	bool m_slugFileExists = false;

private:
	bool CalculateClippingData(const CBuildingBlocks_BorderPolicy* pBorderPolicy);
	void OnActivateSVG();
	void BuildSegmentDrawCommands(const SBuildingBlocks_CalculatedBorderData& rBorder);
	void DrawBarSegments(
		float currentX,
		float startX,
		float endX,
		float currentY,
		float segmentHeight,
		float segmentWidth,
		const Matrix33_tpl<float>& rotationMat,
		const Vec2_tpl<float>& boundsTopLeft,
		const Vec2_tpl<float>& boundsBottomRight,
		float segmentAngle,
		float deltaX,
		const SBuildingBlocks_CalculatedBorderData& rBorder);
	bool ClampBarSegmentToRoundedCorners(
		const SBuildingBlocks_CalculatedBorderData& rBorder,
		Vec2_tpl<float>& bottomLeft,
		Vec2_tpl<float>& topLeft,
		Vec2_tpl<float>& topRight,
		Vec2_tpl<float>& bottomRight,
		const Vec2_tpl<float>& boundsBottomRight,
		bool& topSide,
		bool& bottomSide);
	void BuildOuterBorderPath(const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildInnerBorderPath(const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildSegmentedBorder(const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildSegmentedBorderSide(
		const Color_tpl<uint8>& fillColor,
		const Matrix33_tpl<float>& xformVec,
		float tW,
		float lRX,
		float lRY,
		bool lRChamfer,
		float rRX,
		float rRY,
		bool rRChamfer,
		float lW,
		float rW,
		float w);
	void CreateBaseMoveTo(float x, float y, bool newSegment);
	void CreateBaseLineTo(float x, float y);
	void CreateBaseCurveTo(float cpX, float cpY, float x, float y);
	void CreateBaseLineOrCurveTo(float x, float y);
};
