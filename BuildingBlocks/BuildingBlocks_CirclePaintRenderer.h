#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "PaintObjectHandle.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Vector2.h>

class CBuildingBlocks_SceneNode;
struct IEntityComponentUIPaintRenderNode;

class CBuildingBlocks_CirclePaintRenderer : public CBuildingBlocks_BasePaintRenderer
{
public:
	CBuildingBlocks_CirclePaintRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rRenderNode)
		: CBuildingBlocks_BasePaintRenderer(rSceneNode, rRenderNode)
		, m_startAnglePos(0.0f, 0.0f)
		, m_startAnglePivot(0.0f, 0.0f)
		, m_progressAnglePos(0.0f, 0.0f)
		, m_progressAnglePivot(0.0f, 0.0f)
		, m_startAngleRotation(0.0f)
		, m_progressAngleRotation(0.0f)
	{
	}

	virtual ~CBuildingBlocks_CirclePaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1095780675u;
	}

	virtual uint32 GetType() const override
	{
		return 1095780675u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;

	const Vec2& GetStartAnglePos() const
	{
		return m_startAnglePos;
	}

	const Vec2& GetStartAnglePivot() const
	{
		return m_startAnglePivot;
	}

	const Vec2& GetProgressAnglePos() const
	{
		return m_progressAnglePos;
	}

	const Vec2& GetProgressAnglePivot() const
	{
		return m_progressAnglePivot;
	}

	float GetStartAngleRotation() const
	{
		return m_startAngleRotation;
	}

	float GetProgressAngleRotation() const
	{
		return m_progressAngleRotation;
	}

private:
	void MoveTo(bool hasFill, bool hasStroke, const Vec2& point);
	void LineTo(bool hasFill, bool hasStroke, const Vec2& point);
	void CurveTo(bool hasFill, bool hasStroke, const Vec2& controlPoint, const Vec2& anchorPoint);

	Vec2 m_startAnglePos;
	Vec2 m_startAnglePivot;
	Vec2 m_progressAnglePos;
	Vec2 m_progressAnglePivot;
	float m_startAngleRotation;
	float m_progressAngleRotation;
	TPaintObjectHandle m_fillHandle;
	TPaintObjectHandle m_strokeHandle;
};
