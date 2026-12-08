#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CirclePaintRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMovie/IUIAnimationSystem.h>
#include <CryString/CryFixedString.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
	EBuildingBlocks_PaintLineSettings::ELineJoins ToPaintLineJoins(EBuildingBlocks_StrokeJointStyle::Enum jointStyle)
	{
		switch (jointStyle)
		{
		case EBuildingBlocks_StrokeJointStyle::Bevel:
			return EBuildingBlocks_PaintLineSettings::LineJoin_Bevel;
		case EBuildingBlocks_StrokeJointStyle::Miter:
			return EBuildingBlocks_PaintLineSettings::LineJoin_Miter;
		default:
			return EBuildingBlocks_PaintLineSettings::LineJoin_Round;
		}
	}

	EBuildingBlocks_PaintLineSettings::ELineCap ToPaintLineCap(EBuildingBlocks_StrokeCapStyle::Enum capStyle)
	{
		switch (capStyle)
		{
		case EBuildingBlocks_StrokeCapStyle::Square:
			return EBuildingBlocks_PaintLineSettings::LineCap_Square;
		case EBuildingBlocks_StrokeCapStyle::None:
			return EBuildingBlocks_PaintLineSettings::LineCap_None;
		default:
			return EBuildingBlocks_PaintLineSettings::LineCap_Round;
		}
	}

	ColorB ScaleColorAlpha(const ColorB& color, float alphaScale)
	{
		return ColorB(
			color.r,
			color.g,
			color.b,
			static_cast<uint8>(clamp_tpl(static_cast<float>(color.a) * alphaScale, 0.0f, 255.0f)));
	}

	float ComputeCirclePaintSegmentEase(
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

void CBuildingBlocks_CirclePaintRenderer::OnActivate()
{
	CBuildingBlocks_BasePaintRenderer::OnActivate();

	const bool doFill = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoFill);
	const bool doStroke = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoStroke);
	if (!doFill && !doStroke)
	{
		return;
	}

	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	CryStackStringT<char, 512> baseName = GetBaseObjectName();
	baseName.append("_Circle");

	if (doFill)
	{
		if (!m_rPaintService->IsHandleValid(m_fillHandle))
		{
			const SPaintObjectCreationParams params(
				baseName.c_str(),
				&m_objectOrderKey,
				m_pPreviewScene,
				m_sortValue,
				m_rSceneNode->DoesSortViaPivot(),
				false,
				false,
				false);
			m_rPaintService->CreateShapeObject(m_fillHandle, params);
			SetObjectDirty();
		}
	}
	else if (m_rPaintService->IsHandleValid(m_fillHandle))
	{
		m_rPaintService->DestroyObject(m_fillHandle);
	}

	if (doStroke)
	{
		if (!m_rPaintService->IsHandleValid(m_strokeHandle))
		{
			CryStackStringT<char, 512> outlineName(baseName.c_str());
			outlineName.append("Outline");

			const SPaintObjectCreationParams params(
				outlineName.c_str(),
				&m_objectOrderKey,
				m_pPreviewScene,
				m_sortValue,
				m_rSceneNode->DoesSortViaPivot(),
				true,
				true,
				true);
			m_rPaintService->CreateLineObject(m_strokeHandle, params);
			SetObjectDirty();
		}
	}
	else if (m_rPaintService->IsHandleValid(m_strokeHandle))
	{
		m_rPaintService->DestroyObject(m_strokeHandle);
	}
}

void CBuildingBlocks_CirclePaintRenderer::OnDeactivate()
{
	CBuildingBlocks_BasePaintRenderer::OnDeactivate();
	m_rPaintService->DestroyObject(m_fillHandle);
	m_rPaintService->DestroyObject(m_strokeHandle);
}

void CBuildingBlocks_CirclePaintRenderer::OnUpdate()
{
	CBuildingBlocks_BasePaintRenderer::OnUpdate();

	const bool doFill = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoFill);
	const bool doStroke = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoStroke);
	if (!doFill && !doStroke)
	{
		if (m_rPaintService->IsHandleValid(m_fillHandle))
		{
			m_rPaintService->DestroyObject(m_fillHandle);
		}
		if (m_rPaintService->IsHandleValid(m_strokeHandle))
		{
			m_rPaintService->DestroyObject(m_strokeHandle);
		}
		return;
	}

	if (m_rSceneNode->IsDirty(4uLL))
	{
		if (m_rPaintService->IsHandleValid(m_fillHandle))
		{
			SetTransformCommand(m_fillHandle);
		}
		if (m_rPaintService->IsHandleValid(m_strokeHandle))
		{
			SetTransformCommand(m_strokeHandle);
		}
	}

	if (m_rSceneNode->IsDirty(1uLL))
	{
		const float alpha = m_rSceneNode->GetAlpha();
		if (m_rPaintService->IsHandleValid(m_fillHandle))
		{
			AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetAlphaCommand(alpha));
		}
		if (m_rPaintService->IsHandleValid(m_strokeHandle))
		{
			AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintSetAlphaCommand(alpha));
		}
	}

	if (m_rSceneNode->IsDirty(5uLL))
	{
		const bool visible = ShouldRedraw();
		if (m_rPaintService->IsHandleValid(m_fillHandle))
		{
			AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetVisibleCommand(visible));
		}
		if (m_rPaintService->IsHandleValid(m_strokeHandle))
		{
			AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintSetVisibleCommand(visible));
		}
	}

	if (!m_rSceneNode->IsDirty(0x3C0uLL))
	{
		return;
	}

	const bool hasFill = doFill && m_rPaintService->IsHandleValid(m_fillHandle);
	const bool hasStroke = doStroke && m_rPaintService->IsHandleValid(m_strokeHandle);
	if (!hasFill && !hasStroke)
	{
		return;
	}

	const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const float startAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::StartAngle);
	const float minMeterClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MinMeterClamp);
	const float maxMeterClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MaxMeterClamp);
	const int64 segments = std::max<int64>(1, m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(52)));
	const EBuildingBlocks_PaintLineSettings::ELineJoins lineJoins = ToPaintLineJoins(
		static_cast<EBuildingBlocks_StrokeJointStyle::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::StrokeJointStyle)));
	const EBuildingBlocks_PaintLineSettings::ELineCap lineCap = ToPaintLineCap(
		static_cast<EBuildingBlocks_StrokeCapStyle::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::StrokeCapStyle)));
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

	if (hasFill)
	{
		AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintBeginDrawCommand());
	}
	if (hasStroke)
	{
		AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintBeginDrawCommand());
	}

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
				easeValue = ComputeCirclePaintSegmentEase(segmentEasing, drawnSegAngle, segAngle, targetDeg);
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

			if (hasStroke)
			{
				const ColorB linearStroke = BuildingBlocks_GammaToLinear(ScaleColorAlpha(strokeColor, alphaScale));
				AddPaintCommand(
					m_strokeHandle,
					SBuildingBlocks_PaintSetLineStyleCommand(
						false,
						strokeWidth,
						linearStroke,
						lineJoins,
						lineCap,
						0.0f,
						std::vector<float>(),
						0.0f));
			}

			if (hasFill)
			{
				const ColorB linearFill = BuildingBlocks_GammaToLinear(ScaleColorAlpha(fillColor, alphaScale));
				AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetFillColorCommand(linearFill));
			}

			const float outerStartAngle = angle + outerHalfGap - gapAngle * 0.5f;
			const float outerEndAngle = outerStartAngle + segStepRemaining;
			const float outerStartRad = DEG2RAD(outerStartAngle);
			const Vec2 outerStartPt(
				cx + segOuterRx * std::cos(outerStartRad),
				cy + segOuterRy * std::sin(outerStartRad) * inv);
			MoveTo(hasFill, hasStroke, outerStartPt);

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
				CurveTo(hasFill, hasStroke, ctrlPt, endPt);
				curOuter = nextOuter;
			}

			const float innerStartAngle = angle + segStepRemaining;
			const float innerEndAngle = angle;
			const float innerStartRad = DEG2RAD(innerStartAngle);
			const Vec2 innerStartPt(
				cx + segInnerRx * std::cos(innerStartRad),
				cy + segInnerRy * std::sin(innerStartRad) * inv);
			LineTo(hasFill, hasStroke, innerStartPt);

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
				CurveTo(hasFill, hasStroke, ctrlPt, endPt);
				curInner = nextInner;
			}

			LineTo(hasFill, hasStroke, outerStartPt);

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

		if (hasFill && segments <= 1)
		{
			if ((progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip && progress <= 1.0f)
				|| (progress > 0.0f && progress < 1.0f))
			{
				LineTo(hasFill, false, Vec2(cx, cy));
				LineTo(hasFill, false, initialPoint);
			}
		}
	}
	else
	{
		if (hasStroke)
		{
			const ColorB linearStroke = BuildingBlocks_GammaToLinear(strokeColor);
			AddPaintCommand(
				m_strokeHandle,
				SBuildingBlocks_PaintSetLineStyleCommand(
					false,
					strokeWidth,
					linearStroke,
					lineJoins,
					lineCap,
					0.0f,
					std::vector<float>(),
					0.0f));
		}

		if (hasFill && segments <= 1)
		{
			const ColorB linearFill = BuildingBlocks_GammaToLinear(fillColor);
			AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetFillColorCommand(linearFill));
		}

		MoveTo(hasFill, hasStroke, initialPoint);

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
				easeValue = ComputeCirclePaintSegmentEase(segmentEasing, drawnSegAngle, segAngle, targetDeg);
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
					MoveTo(
						hasFill,
						hasStroke,
						Vec2(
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
				if (hasStroke)
				{
					const ColorB linearStroke = BuildingBlocks_GammaToLinear(ScaleColorAlpha(strokeColor, alphaScale));
					AddPaintCommand(
						m_strokeHandle,
						SBuildingBlocks_PaintSetLineStyleCommand(
							false,
							strokeWidth,
							linearStroke,
							lineJoins,
							lineCap,
							0.0f,
							std::vector<float>(),
							0.0f));
				}
				if (hasFill && segments <= 1)
				{
					const ColorB linearFill = BuildingBlocks_GammaToLinear(ScaleColorAlpha(fillColor, alphaScale));
					AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetFillColorCommand(linearFill));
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
				CurveTo(hasFill, hasStroke, ctrlPt, endPt);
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
				MoveTo(
					hasFill,
					hasStroke,
					Vec2(
						cx + rx * std::cos(nextRad),
						cy + ry * std::sin(nextRad) * inv));
			}
		}

		if (hasFill && segments <= 1)
		{
			if ((progressBehavior != EBuildingBlocks_SegmentProgressBehavior::Clip && progress <= 1.0f)
				|| (progress > 0.0f && progress < 1.0f))
			{
				LineTo(hasFill, false, Vec2(cx, cy));
				LineTo(hasFill, false, initialPoint);
			}
		}
	}

	const float finalRad = DEG2RAD(angle);
	m_progressAngleRotation = angle * inv;
	m_progressAnglePivot = Vec2(
		1.0f - (std::cos(finalRad) + 1.0f) * 0.5f,
		1.0f - (std::sin(finalRad) * inv + 1.0f) * 0.5f);

	if (hasFill)
	{
		AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintEndDrawCommand(m_clippingData));
	}
	if (hasStroke)
	{
		AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintEndDrawCommand(m_clippingData));
	}
}

void CBuildingBlocks_CirclePaintRenderer::MoveTo(bool hasFill, bool hasStroke, const Vec2& point)
{
	const SBuildingBlocks_PaintMoveToCommand cmd(point.x, point.y, true);
	if (hasFill)
	{
		AddPaintCommand(m_fillHandle, cmd);
	}
	if (hasStroke)
	{
		AddPaintCommand(m_strokeHandle, cmd);
	}
}

void CBuildingBlocks_CirclePaintRenderer::LineTo(bool hasFill, bool hasStroke, const Vec2& point)
{
	const SBuildingBlocks_PaintLineToCommand cmd(point.x, point.y);
	if (hasFill)
	{
		AddPaintCommand(m_fillHandle, cmd);
	}
	if (hasStroke)
	{
		AddPaintCommand(m_strokeHandle, cmd);
	}
}

void CBuildingBlocks_CirclePaintRenderer::CurveTo(
	bool hasFill,
	bool hasStroke,
	const Vec2& controlPoint,
	const Vec2& anchorPoint)
{
	const SBuildingBlocks_PaintCurveToCommand cmd(controlPoint.x, controlPoint.y, anchorPoint.x, anchorPoint.y);
	if (hasFill)
	{
		AddPaintCommand(m_fillHandle, cmd);
	}
	if (hasStroke)
	{
		AddPaintCommand(m_strokeHandle, cmd);
	}
}
