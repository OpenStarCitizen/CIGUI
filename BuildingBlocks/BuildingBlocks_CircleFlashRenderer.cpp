#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CircleFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_DrawCommands.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMovie/IUIAnimationSystem.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
	uint32 PackFlashARGB(const ColorB& color, float alphaScale)
	{
		const uint8 a = static_cast<uint8>(clamp_tpl(static_cast<float>(color.a) * alphaScale, 0.0f, 255.0f));
		return (static_cast<uint32>(a) << 24)
			| (static_cast<uint32>(color.r) << 16)
			| (static_cast<uint32>(color.g) << 8)
			| static_cast<uint32>(color.b);
	}

	float ComputeSegmentEase(
		UIAnimation::EEaseType easeType,
		float drawnSegAngle,
		float segAngle,
		float targetDeg)
	{
		const float segIndex = std::floor(drawnSegAngle / segAngle);
		const float segStart = segIndex * segAngle;
		const float t = clamp_tpl((targetDeg - segStart) / segAngle, 0.0f, 1.0f);
		return UIAnimation::DoEaseFunction<float>(easeType, t, 0.0f, 1.0f, 1.0f);
	}
}

void CBuildingBlocks_CircleFlashRenderer::OnBuildDrawCommands()
{
	const bool doFill = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoFill);
	const bool doStroke = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoStroke);
	if (!doFill && !doStroke)
	{
		return;
	}

	const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const float startAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::StartAngle);
	const float minMeterClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MinMeterClamp);
	const float maxMeterClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MaxMeterClamp);
	const int64 segments = std::max<int64>(1, m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(52)));
	const EBuildingBlocks_StrokeJointStyle::Enum jointStyle = static_cast<EBuildingBlocks_StrokeJointStyle::Enum>(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::StrokeJointStyle));
	const EBuildingBlocks_StrokeCapStyle::Enum capStyle = static_cast<EBuildingBlocks_StrokeCapStyle::Enum>(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::StrokeCapStyle));
	const EBuildingBlocks_SegmentProgressBehavior::Enum progressBehavior = m_rSceneNode->GetSegmentProgressBehaviorAsEnum();
	const UIAnimation::EEaseType segmentEasing = static_cast<UIAnimation::EEaseType>(
		m_rSceneNode->GetField(EBuildingBlocksIntegerField::SegmentEasing));

	const float strokeAlignOffset = GetStrokeAlignmentOffset();
	const Vec3 contentSize = m_rSceneNode->GetContentSize();
	const Vec3 contentBoxOffset = m_rSceneNode->GetContentBoxOffset();

	const float rx = contentSize.x * 0.5f + strokeAlignOffset;
	const float ry = contentSize.y * 0.5f + strokeAlignOffset;
	const float cx = contentSize.x * 0.5f + contentBoxOffset.x;
	const float cy = contentSize.y * 0.5f + contentBoxOffset.y;

	const float minProgressClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MinProgressClamp);
	const float maxProgressClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MaxProgressClamp);
	const float progressValue = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(113));
	const float progress = minProgressClamp + progressValue * (maxProgressClamp - minProgressClamp);
	const float inv = m_rSceneNode->GetField(EBuildingBlocksBooleanField::Flip) ? -1.0f : 1.0f;

	const bool parallelGaps = m_rSceneNode->GetField(EBuildingBlocksBooleanField::ParallelGaps);
	const bool fillStroke = m_rSceneNode->GetField(EBuildingBlocksBooleanField::FillStroke);
	const float rawGapAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::GapAngle);

	const float fullSegAngle = 360.0f / static_cast<float>(segments);
	const float gapAngle = (parallelGaps && fillStroke)
		? std::min(180.0f, std::min(fullSegAngle, rawGapAngle))
		: std::min(fullSegAngle, rawGapAngle);
	const float segAngle = fullSegAngle - gapAngle;
	const float totalSegDegrees = static_cast<float>(segments) * segAngle;

	if (segAngle < 1.1920929e-7f || totalSegDegrees < 1.1920929e-7f)
	{
		return;
	}

	const float activeSegs = std::ceil((totalSegDegrees * progress) / segAngle);
	const float minMeterSegIdx = std::floor((minMeterClamp * 360.0f) / fullSegAngle);
	const float maxMeterSegIdx = std::floor((maxMeterClamp * 360.0f) / fullSegAngle);
	const float minAngleBase = minMeterSegIdx * fullSegAngle + gapAngle * 0.5f;
	const float minSegProgress = std::max(0.0f, std::min(segAngle, minMeterClamp * 360.0f - minAngleBase));
	const float maxAngleBase = maxMeterSegIdx * fullSegAngle + gapAngle * 0.5f;
	const float maxSegLocal = std::max(0.0f, std::min(segAngle, maxMeterClamp * 360.0f - maxAngleBase));
	const float maxTargetDeg = maxSegLocal + maxMeterSegIdx * segAngle;

	const float rawTargetDeg = (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::Clip)
		? (totalSegDegrees * progress)
		: (segAngle * activeSegs);
	const float targetDeg = std::min(maxTargetDeg, rawTargetDeg);

	float drawnSegAngle = minMeterSegIdx * segAngle + minSegProgress;
	float segDrawn = minSegProgress;

	float angle = std::fmod(minAngleBase + startAngle + minSegProgress, 360.0f);
	if (angle < 0.0f)
	{
		angle += 360.0f;
	}

	const ColorB strokeColor = m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor);
	const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);

	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> drawCommands;

	const float startRad = DEG2RAD(angle);
	m_startAngleRotation = angle * inv;
	m_startAnglePivot = Vec2(
		1.0f - (std::cos(startRad) + 1.0f) * 0.5f,
		1.0f - (std::sin(startRad) * inv + 1.0f) * 0.5f);

	const Vec2 initialPoint(
		cx + rx * std::cos(startRad),
		cy + ry * std::sin(startRad) * inv);
	m_startAnglePos = initialPoint;
	m_progressAnglePos = initialPoint;

	if (fillStroke)
	{
		const float halfStroke = (strokeAlignOffset == 0.0f) ? (strokeWidth * 0.5f) : std::fabs(strokeAlignOffset);
		const float outerRx = rx + halfStroke;
		const float outerRy = ry + halfStroke;
		float innerRx = rx - halfStroke;
		float innerRy = ry - halfStroke;

		const float sinHalfGap = std::sin(DEG2RAD(gapAngle * 0.5f));
		if (parallelGaps)
		{
			const float sinHalfSeg = std::sin(DEG2RAD(180.0f / static_cast<float>(segments)));
			if (segments > 1)
			{
				if (outerRx * sinHalfGap > innerRx * sinHalfSeg)
				{
					innerRx = std::max(0.1f, (outerRx * sinHalfGap) / sinHalfSeg);
				}
				if (outerRy * sinHalfGap > innerRy * sinHalfSeg)
				{
					innerRy = std::max(0.1f, (outerRy * sinHalfGap) / sinHalfSeg);
				}
			}
			else
			{
				innerRx = std::max(outerRx * sinHalfGap, innerRx);
				innerRy = std::max(outerRy * sinHalfGap, innerRy);
			}
		}

		const float outerGapAngle = parallelGaps
			? RAD2DEG(std::asin(clamp_tpl((sinHalfGap * innerRx) / std::max(0.1f, outerRx), -1.0f, 1.0f))) * 2.0f
			: gapAngle;
		const float outerHalfGap = outerGapAngle * 0.5f;

		while (drawnSegAngle < targetDeg)
		{
			const float segStepRemaining = std::min(segAngle - segDrawn, targetDeg - drawnSegAngle);
			if (segStepRemaining <= 1.1920929e-7f)
			{
				break;
			}

			float easeValue = 1.0f;
			if (progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip)
			{
				easeValue = ComputeSegmentEase(segmentEasing, drawnSegAngle, segAngle, targetDeg);
			}

			if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::Visibility && easeValue < 1.0f)
			{
				drawnSegAngle += segStepRemaining;
				segDrawn += segStepRemaining;
				angle = BuildingBlocks_WrapDegrees(angle + segStepRemaining);
				if (segDrawn >= segAngle - 1.1920929e-7f)
				{
					segDrawn = 0.0f;
					angle = BuildingBlocks_WrapDegrees(angle + gapAngle);
				}
				continue;
			}

			float alphaScale = 1.0f;
			float segInnerRx = innerRx;
			float segInnerRy = innerRy;
			float segOuterRx = outerRx;
			float segOuterRy = outerRy;

			if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::Alpha)
			{
				alphaScale = easeValue;
			}
			else if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessIn
				|| progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessInAlpha)
			{
				segInnerRx = innerRx + (outerRx - innerRx) * (1.0f - easeValue);
				segInnerRy = innerRy + (outerRy - innerRy) * (1.0f - easeValue);
				if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessInAlpha)
				{
					alphaScale = easeValue;
				}
			}
			else if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessOut
				|| progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessOutAlpha)
			{
				segOuterRx = innerRx + (outerRx - innerRx) * easeValue;
				segOuterRy = innerRy + (outerRy - innerRy) * easeValue;
				if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessOutAlpha)
				{
					alphaScale = easeValue;
				}
			}

			if (doStroke)
			{
				drawCommands.push_back(new SDrawCommand_SetLineStyle(
					strokeWidth,
					PackFlashARGB(strokeColor, alphaScale),
					EBuildingBlocks_ColorStyle::LAST,
					false,
					EBuildingBlocks_LineScaleStyle::Normal,
					capStyle,
					jointStyle,
					3.0f));
			}
			if (doFill)
			{
				drawCommands.push_back(new SDrawCommand_BeginFill(PackFlashARGB(fillColor, alphaScale)));
			}

			const float outerStartAngle = angle + outerHalfGap - gapAngle * 0.5f;
			const float outerEndAngle = outerStartAngle + segStepRemaining;
			const float outerStartRad = DEG2RAD(outerStartAngle);
			const Vec2 outerStartPt(
				cx + segOuterRx * std::cos(outerStartRad),
				cy + segOuterRy * std::sin(outerStartRad) * inv);
			drawCommands.push_back(new SDrawCommand_MoveTo(outerStartPt.x, outerStartPt.y));

			float curOuter = outerStartAngle;
			while (curOuter < outerEndAngle)
			{
				const float step = std::min(45.0f, outerEndAngle - curOuter);
				const float nextOuter = curOuter + step;
				const float midRad = DEG2RAD(curOuter + step * 0.5f);
				const float endRad = DEG2RAD(nextOuter);
				const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
				const Vec2 ctrlPt(
					cx + segOuterRx * invCos * std::cos(midRad),
					cy + segOuterRy * invCos * std::sin(midRad) * inv);
				const Vec2 endPt(
					cx + segOuterRx * std::cos(endRad),
					cy + segOuterRy * std::sin(endRad) * inv);
				drawCommands.push_back(new SDrawCommand_CurveTo(ctrlPt.x, ctrlPt.y, endPt.x, endPt.y));
				curOuter = nextOuter;
			}

			const float innerStartAngle = angle + segStepRemaining;
			const float innerEndAngle = angle;
			const float innerStartRad = DEG2RAD(innerStartAngle);
			const Vec2 innerStartPt(
				cx + segInnerRx * std::cos(innerStartRad),
				cy + segInnerRy * std::sin(innerStartRad) * inv);
			drawCommands.push_back(new SDrawCommand_LineTo(innerStartPt.x, innerStartPt.y));

			float curInner = innerStartAngle;
			while (curInner > innerEndAngle)
			{
				const float step = std::min(45.0f, curInner - innerEndAngle);
				const float nextInner = curInner - step;
				const float midRad = DEG2RAD(curInner - step * 0.5f);
				const float endRad = DEG2RAD(nextInner);
				const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
				const Vec2 ctrlPt(
					cx + segInnerRx * invCos * std::cos(midRad),
					cy + segInnerRy * invCos * std::sin(midRad) * inv);
				const Vec2 endPt(
					cx + segInnerRx * std::cos(endRad),
					cy + segInnerRy * std::sin(endRad) * inv);
				drawCommands.push_back(new SDrawCommand_CurveTo(ctrlPt.x, ctrlPt.y, endPt.x, endPt.y));
				curInner = nextInner;
			}

			drawCommands.push_back(new SDrawCommand_LineTo(outerStartPt.x, outerStartPt.y));

			if (doFill)
			{
				drawCommands.push_back(new SDrawCommand_EndFill());
			}

			drawnSegAngle += segStepRemaining;
			segDrawn += segStepRemaining;
			angle = BuildingBlocks_WrapDegrees(angle + segStepRemaining);

			const float endAngleRad = DEG2RAD(angle);
			m_progressAnglePos = Vec2(
				cx + rx * std::cos(endAngleRad),
				cy + ry * std::sin(endAngleRad) * inv);

			if (segments > 1 && segDrawn >= segAngle - 1.1920929e-7f)
			{
				segDrawn = 0.0f;
				angle = BuildingBlocks_WrapDegrees(angle + gapAngle);
			}
		}

		if (doFill && segments <= 1)
		{
			if ((progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip && progress <= 1.0f)
				|| (progress > 0.0f && progress < 1.0f))
			{
				drawCommands.push_back(new SDrawCommand_LineTo(cx, cy));
				drawCommands.push_back(new SDrawCommand_LineTo(initialPoint.x, initialPoint.y));
			}
			drawCommands.push_back(new SDrawCommand_EndFill());
		}
	}
	else
	{
		if (doStroke)
		{
			drawCommands.push_back(new SDrawCommand_SetLineStyle(
				strokeWidth,
				PackFlashARGB(strokeColor, 1.0f),
				EBuildingBlocks_ColorStyle::LAST,
				false,
				EBuildingBlocks_LineScaleStyle::Normal,
				capStyle,
				jointStyle,
				3.0f));
		}

		if (doFill && segments <= 1)
		{
			drawCommands.push_back(new SDrawCommand_BeginFill(PackFlashARGB(fillColor, 1.0f)));
		}

		drawCommands.push_back(new SDrawCommand_MoveTo(initialPoint.x, initialPoint.y));

		while (drawnSegAngle < targetDeg)
		{
			const float segStepRemaining = std::min(segAngle - segDrawn, targetDeg - drawnSegAngle);
			if (segStepRemaining <= 1.1920929e-7f)
			{
				break;
			}

			float easeValue = 1.0f;
			if (progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip)
			{
				easeValue = ComputeSegmentEase(segmentEasing, drawnSegAngle, segAngle, targetDeg);
			}

			if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::Visibility && easeValue < 1.0f)
			{
				drawnSegAngle += segStepRemaining;
				segDrawn += segStepRemaining;
				angle = BuildingBlocks_WrapDegrees(angle + segStepRemaining);
				if (segments > 1 && segDrawn >= segAngle - 1.1920929e-7f)
				{
					segDrawn = 0.0f;
					angle = BuildingBlocks_WrapDegrees(angle + gapAngle);
					const float nextRad = DEG2RAD(angle);
					drawCommands.push_back(new SDrawCommand_MoveTo(
						cx + rx * std::cos(nextRad),
						cy + ry * std::sin(nextRad) * inv));
				}
				continue;
			}

			float alphaScale = 1.0f;
			float segRx = rx;
			float segRy = ry;

			if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::Alpha)
			{
				alphaScale = easeValue;
			}
			else if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessIn
				|| progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessInAlpha)
			{
				segRx = rx * easeValue;
				segRy = ry * easeValue;
				if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessInAlpha)
				{
					alphaScale = easeValue;
				}
			}
			else if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessOut
				|| progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessOutAlpha)
			{
				segRx = rx * (2.0f - easeValue);
				segRy = ry * (2.0f - easeValue);
				if (progressBehavior == EBuildingBlocks_SegmentProgressBehavior::ThicknessOutAlpha)
				{
					alphaScale = easeValue;
				}
			}

			if (progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip)
			{
				if (doStroke)
				{
					drawCommands.push_back(new SDrawCommand_SetLineStyle(
						strokeWidth,
						PackFlashARGB(strokeColor, alphaScale),
						EBuildingBlocks_ColorStyle::LAST,
						false,
						EBuildingBlocks_LineScaleStyle::Normal,
						capStyle,
						jointStyle,
						3.0f));
				}
				if (doFill && segments <= 1)
				{
					drawCommands.push_back(new SDrawCommand_EndFill());
					drawCommands.push_back(new SDrawCommand_BeginFill(PackFlashARGB(fillColor, alphaScale)));
				}
			}

			const float segEndAngle = angle + segStepRemaining;
			float curAngle = angle;
			while (curAngle < segEndAngle)
			{
				const float step = std::min(45.0f, segEndAngle - curAngle);
				const float nextAngle = curAngle + step;
				const float midRad = DEG2RAD(curAngle + step * 0.5f);
				const float endRad = DEG2RAD(nextAngle);
				const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
				const Vec2 ctrlPt(
					cx + segRx * invCos * std::cos(midRad),
					cy + segRy * invCos * std::sin(midRad) * inv);
				const Vec2 endPt(
					cx + segRx * std::cos(endRad),
					cy + segRy * std::sin(endRad) * inv);
				drawCommands.push_back(new SDrawCommand_CurveTo(ctrlPt.x, ctrlPt.y, endPt.x, endPt.y));
				m_progressAnglePos = endPt;
				curAngle = nextAngle;
			}

			drawnSegAngle += segStepRemaining;
			segDrawn += segStepRemaining;
			angle = BuildingBlocks_WrapDegrees(angle + segStepRemaining);

			if (segments > 1 && segDrawn >= segAngle - 1.1920929e-7f)
			{
				segDrawn = 0.0f;
				angle = BuildingBlocks_WrapDegrees(angle + gapAngle);
				const float nextRad = DEG2RAD(angle);
				drawCommands.push_back(new SDrawCommand_MoveTo(
					cx + rx * std::cos(nextRad),
					cy + ry * std::sin(nextRad) * inv));
			}
		}

		if (doFill && segments <= 1)
		{
			if ((progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip && progress <= 1.0f)
				|| (progress > 0.0f && progress < 1.0f))
			{
				drawCommands.push_back(new SDrawCommand_LineTo(cx, cy));
				drawCommands.push_back(new SDrawCommand_LineTo(initialPoint.x, initialPoint.y));
			}
			drawCommands.push_back(new SDrawCommand_EndFill());
		}
	}

	const float finalRad = DEG2RAD(angle);
	m_progressAngleRotation = angle * inv;
	m_progressAnglePivot = Vec2(
		1.0f - (std::cos(finalRad) + 1.0f) * 0.5f,
		1.0f - (std::sin(finalRad) * inv + 1.0f) * 0.5f);

	if (!drawCommands.empty())
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill))
		{
			const float fadeSum =
				m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderTopLeftRadius)
				+ m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderTopRightRadius)
				+ m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderBottomRightRadius)
				+ m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius);
			if (fadeSum != 0.0f)
			{
				m_drawCommands.m_drawFullAlways = true;
			}
		}
		m_drawCommands.SetDrawCommands(drawCommands, false);
	}
}
