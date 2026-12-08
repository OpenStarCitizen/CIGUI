#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Vector2.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksFlashService;

class CBuildingBlocks_CircleFlashRenderer : public CBuildingBlocks_BaseFlashRenderer
{
public:
	CBuildingBlocks_CircleFlashRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksFlashService& rFlashService)
		: CBuildingBlocks_BaseFlashRenderer(rSceneNode, rFlashService)
		, m_startAnglePos(0.0f, 0.0f)
		, m_startAnglePivot(0.0f, 0.0f)
		, m_progressAnglePos(0.0f, 0.0f)
		, m_progressAnglePivot(0.0f, 0.0f)
		, m_startAngleRotation(0.0f)
		, m_progressAngleRotation(0.0f)
	{
	}

	virtual ~CBuildingBlocks_CircleFlashRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279674691u;
	}

	virtual uint32 GetType() const override
	{
		return 1279674691u;
	}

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

protected:
	virtual void OnBuildDrawCommands() override;

private:
	Vec2 m_startAnglePos;
	Vec2 m_startAnglePivot;
	Vec2 m_progressAnglePos;
	Vec2 m_progressAnglePivot;
	float m_startAngleRotation;
	float m_progressAngleRotation;
};
