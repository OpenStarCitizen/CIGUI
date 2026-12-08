#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_PolygonFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <algorithm>
#include <cmath>
#include <vector>

void CBuildingBlocks_PolygonFlashRenderer::OnBuildDrawCommands()
{
	std::vector<SDrawCommand> drawCommands;

	const bool doFill = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(8));
	const bool doStroke = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(9));
	if (!doFill && !doStroke)
	{
		m_drawCommands.SetDrawCommands(drawCommands, false);
		return;
	}

	const int64 sides = std::max<int64>(3, m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(53)));
	const float starFactor = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(18));
	const float startAngleDeg = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(123));
	const Vec3 size = m_rSceneNode->GetSize();
	const float halfW = size.x * 0.5f;
	const float halfH = size.y * 0.5f;

	if (doStroke)
	{
		const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
		const ColorB strokeColor = m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor);
		const int64 capStyle = m_rSceneNode->GetField(EBuildingBlocksIntegerField::StrokeCapStyle);
		const int64 jointStyle = m_rSceneNode->GetField(EBuildingBlocksIntegerField::StrokeJointStyle);
		drawCommands.push_back(SDrawCommand_SetLineStyle(
			strokeWidth,
			strokeColor,
			false,
			static_cast<EBuildingBlocks_LineScaleStyle::Enum>(0),
			static_cast<EBuildingBlocks_StrokeCapStyle::Enum>(capStyle),
			static_cast<EBuildingBlocks_StrokeJointStyle::Enum>(jointStyle)));
	}

	if (doFill)
	{
		const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
		drawCommands.push_back(SDrawCommand_BeginFill(fillColor));
	}

	const float startRad = DEG2RAD(startAngleDeg) - (gf_PI * 0.5f);
	const bool isStar = (starFactor > 0.0f);
	const int64 vertexCount = isStar ? (sides * 2) : sides;
	const float stepRad = (gf_PI * 2.0f) / static_cast<float>(vertexCount);

	const bool useRoundedCorners = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(0x1B));
	const float cornerRadii[4] =
	{
		m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderTopLeftRadius),
		m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderTopRightRadius),
		m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderBottomRightRadius),
		m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius)
	};

	std::vector<Vec2> points;
	points.reserve(static_cast<size_t>(vertexCount));
	for (int64 i = 0; i < vertexCount; ++i)
	{
		const float angle = startRad + (static_cast<float>(i) * stepRad);
		const float radiusScale = (isStar && (i % 2 != 0)) ? std::clamp(starFactor, 0.0f, 1.0f) : 1.0f;
		const float px = halfW + std::cos(angle) * (halfW * radiusScale);
		const float py = halfH + std::sin(angle) * (halfH * radiusScale);
		points.emplace_back(px, py);
	}

	if (!points.empty())
	{
		const float cornerRadius = useRoundedCorners ? std::max({ cornerRadii[0], cornerRadii[1], cornerRadii[2], cornerRadii[3] }) : 0.0f;
		if (cornerRadius > 0.0f && points.size() >= 3)
		{
			const Vec2 firstPrev = points.back();
			const Vec2 firstCurr = points.front();
			Vec2 firstDir = firstCurr - firstPrev;
			const float firstLen = firstDir.GetLength();
			if (firstLen > 0.0001f)
			{
				firstDir /= firstLen;
			}
			const float firstClamped = std::min(cornerRadius, firstLen * 0.5f);
			const Vec2 startPt = firstCurr - (firstDir * firstClamped);
			drawCommands.push_back(SDrawCommand_MoveTo(startPt.x, startPt.y));

			for (size_t i = 0; i < points.size(); ++i)
			{
				const Vec2 prevPt = points[(i + points.size() - 1) % points.size()];
				const Vec2 currPt = points[i];
				const Vec2 nextPt = points[(i + 1) % points.size()];

				Vec2 inDir = currPt - prevPt;
				const float inLen = inDir.GetLength();
				if (inLen > 0.0001f)
				{
					inDir /= inLen;
				}
				Vec2 outDir = nextPt - currPt;
				const float outLen = outDir.GetLength();
				if (outLen > 0.0001f)
				{
					outDir /= outLen;
				}

				const float clampedIn = std::min(cornerRadius, inLen * 0.5f);
				const float clampedOut = std::min(cornerRadius, outLen * 0.5f);
				const Vec2 enterPt = currPt - (inDir * clampedIn);
				const Vec2 exitPt = currPt + (outDir * clampedOut);

				if (i > 0)
				{
					drawCommands.push_back(SDrawCommand_LineTo(enterPt.x, enterPt.y));
				}
				drawCommands.push_back(SDrawCommand_CurveTo(currPt.x, currPt.y, exitPt.x, exitPt.y));
			}
		}
		else
		{
			drawCommands.push_back(SDrawCommand_MoveTo(points[0].x, points[0].y));
			for (size_t i = 1; i < points.size(); ++i)
			{
				drawCommands.push_back(SDrawCommand_LineTo(points[i].x, points[i].y));
			}
			drawCommands.push_back(SDrawCommand_LineTo(points[0].x, points[0].y));
		}
	}

	if (doFill)
	{
		drawCommands.push_back(SDrawCommand_EndFill());
	}

	m_drawCommands.SetDrawCommands(drawCommands, false);
}
