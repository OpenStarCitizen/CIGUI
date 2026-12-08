#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include "BuildingBlocks/BuildingBlocks_DrawCommands.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector3.h>
#include <vector>

class CBuildingBlocks_SceneNode;

class CBuildingBlocks_Base2DRenderer : public CBuildingBlocks_BaseRenderer
{
public:
	explicit CBuildingBlocks_Base2DRenderer(CBuildingBlocks_SceneNode& rSceneNode)
		: CBuildingBlocks_BaseRenderer(rSceneNode)
		, m_rSceneNode(&rSceneNode)
		, m_currentBasePenPos(ZERO)
		, m_viewBoxDimensions(ZERO)
		, m_viewBoxScaler(IDENTITY)
	{
	}

	virtual ~CBuildingBlocks_Base2DRenderer() override;

	virtual bool OptimizedBaseResize(const Vec3_tpl<float>& newSize, const Vec3_tpl<float>& oldSize) override;
	virtual const char* DebugGUI_GetName() const override = 0;
	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override = 0;

	virtual uint32 GetType() const override
	{
		return 1144144194u;
	}

	virtual void OnActivate() override = 0;
	virtual void OnDeactivate() override = 0;

protected:
	virtual void OnBuildDrawCommands();

	void BuildBaseDrawCommands();
	void BuildSegmentDrawCommands(std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands);
	void DrawBarSegments(
		float currentX,
		float startX,
		float endX,
		float currentY,
		float segmentHeight,
		float segmentWidth,
		const Matrix33_tpl<float>& rotationMat,
		const Vec2_tpl<float>& fillSize,
		const Vec2_tpl<float>& boundsTopLeft,
		const Vec2_tpl<float>& boundsBottomRight,
		float segmentAngle,
		float deltaX,
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands);
	void BuildBorderDrawCommands(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildOuterBorderPath(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildInnerBorderPath(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildSegmentedBorder(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		const SBuildingBlocks_CalculatedBorderData& rBorder);
	void BuildSegmentedBorderSide(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		const Color_tpl<unsigned char>& fillColor,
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
	void CreateBaseMoveTo(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		float x,
		float y);
	void CreateBaseLineTo(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		float x,
		float y);
	void CreateBaseCurveTo(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		float cpX,
		float cpY,
		float x,
		float y);
	void CreateBaseLineOrCurveTo(
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		float x,
		float y);
	bool OptimizedBaseResizeImpl(
		const Vec3_tpl<float>& newSize,
		const Vec3_tpl<float>& oldSize,
		const SBuildingBlocks_CalculatedBorderData& rBorder);
	void ApplyGlobalTransform(
		const std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
		EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior,
		bool enableNineSliceRect,
		bool flipHorizontal,
		bool flipVertical,
		float nineSliceScale,
		float containPositionX,
		float containPositionY);

	CBuildingBlocks_SceneNode* m_rSceneNode;
	SDrawCommand_Batch m_baseDrawCommands;
	SDrawCommand_Batch m_drawCommands;
	Vec2_tpl<float> m_currentBasePenPos;
	Vec2_tpl<float> m_viewBoxDimensions;
	Matrix33_tpl<float> m_viewBoxScaler;
};
