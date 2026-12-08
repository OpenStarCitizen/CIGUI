#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_Base2DRenderer.h"

#include "BuildingBlocks/BuildingBlocks_SVGParser.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/Policies/BuildingBlocks_BorderPolicy.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryMath/Cry_Math.h>
#include <CryString/CryString.h>
#include <CrySystem/ISystem.h>
#include <CryThreading/IJobManager.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <vector>

namespace Paint
{
	bool CalculateLineClip(
		Vec2_tpl<float>& p0,
		Vec2_tpl<float>& p1,
		float xMin,
		float xMax,
		float yMin,
		float yMax)
	{
		enum EOutCode : int
		{
			INSIDE = 0,
			LEFT = 1,
			RIGHT = 2,
			BOTTOM = 4,
			TOP = 8
		};

		int outcode0 = INSIDE;
		if (p0.x < xMin)
		{
			outcode0 |= LEFT;
		}
		else if (p0.x > xMax)
		{
			outcode0 |= RIGHT;
		}
		if (p0.y < yMin)
		{
			outcode0 |= BOTTOM;
		}
		else if (p0.y > yMax)
		{
			outcode0 |= TOP;
		}

		int outcode1 = INSIDE;
		if (p1.x < xMin)
		{
			outcode1 |= LEFT;
		}
		else if (p1.x > xMax)
		{
			outcode1 |= RIGHT;
		}
		if (p1.y < yMin)
		{
			outcode1 |= BOTTOM;
		}
		else if (p1.y > yMax)
		{
			outcode1 |= TOP;
		}

		while ((outcode0 | outcode1) != 0)
		{
			if ((outcode0 & outcode1) != 0)
			{
				return false;
			}

			const int outcodeOut = (outcode1 > outcode0) ? outcode1 : outcode0;
			float x = 0.0f;
			float y = 0.0f;

			if ((outcodeOut & TOP) != 0)
			{
				x = p0.x + (p1.x - p0.x) * (yMax - p0.y) / (p1.y - p0.y);
				y = yMax;
			}
			else if ((outcodeOut & BOTTOM) != 0)
			{
				x = p0.x + (p1.x - p0.x) * (yMin - p0.y) / (p1.y - p0.y);
				y = yMin;
			}
			else if ((outcodeOut & RIGHT) != 0)
			{
				y = p0.y + (p1.y - p0.y) * (xMax - p0.x) / (p1.x - p0.x);
				x = xMax;
			}
			else if ((outcodeOut & LEFT) != 0)
			{
				y = p0.y + (p1.y - p0.y) * (xMin - p0.x) / (p1.x - p0.x);
				x = xMin;
			}

			int newOutcode = INSIDE;
			if (x < xMin)
			{
				newOutcode |= LEFT;
			}
			else if (x > xMax)
			{
				newOutcode |= RIGHT;
			}
			if (y < yMin)
			{
				newOutcode |= BOTTOM;
			}
			else if (y > yMax)
			{
				newOutcode |= TOP;
			}

			if (outcodeOut == outcode0)
			{
				p0.x = x;
				p0.y = y;
				outcode0 = newOutcode;
			}
			else
			{
				p1.x = x;
				p1.y = y;
				outcode1 = newOutcode;
			}
		}

		return true;
	}
}

namespace
{
	uint32 PackColorARGB(const Color_tpl<unsigned char>& color)
	{
		return (static_cast<uint32>(color.a) << 24)
			| (static_cast<uint32>(color.r) << 16)
			| (static_cast<uint32>(color.g) << 8)
			| static_cast<uint32>(color.b);
	}

	bool Matrix33IsNotIdentity(const Matrix33_tpl<float>& mat)
	{
		const float diff =
			fabsf(1.0f - mat.m00) + fabsf(mat.m01) + fabsf(mat.m02) +
			fabsf(mat.m10) + fabsf(1.0f - mat.m11) + fabsf(mat.m12) +
			fabsf(mat.m20) + fabsf(mat.m21) + fabsf(1.0f - mat.m22);
		return diff > 0.0f;
	}
}

CBuildingBlocks_Base2DRenderer::~CBuildingBlocks_Base2DRenderer()
{
	m_baseDrawCommands.ClearDrawCommands();
	m_drawCommands.ClearDrawCommands();
}

void CBuildingBlocks_Base2DRenderer::OnBuildDrawCommands()
{
	const CryStringT<char>& svgPath = m_rSceneNode->GetField(EBuildingBlocksStringField::SvgPath);
	if (svgPath.empty())
	{
		return;
	}

	CBuildingBlocks_SVGParser* const pSVGParser = CBuildingBlocks_SVGParser::s_svgParserInstance;
	if (pSVGParser == nullptr)
	{
		return;
	}

	if (pSVGParser->m_isInitializing && pSVGParser->m_initJobState.m_pWorkItem != nullptr)
	{
		static const cig::static_function_name funcName(
			"const class std::unordered_map<unsigned int,struct SBuildingBlocks_SVGElementDataBase const *,struct std::hash<unsigned int>,struct std::equal_to<unsigned int>,class std::allocator<struct std::pair<unsigned int const ,struct SBuildingBlocks_SVGElementDataBase const *> > > &__cdecl CBuildingBlocks_SVGParser::GetSVGElements(void) const");
		gEnv->pJobManager->WaitForBackgroundJob(
			pSVGParser->m_initJobState.m_pWorkItem,
			pSVGParser->m_initJobState.m_nSalt,
			funcName);
	}

	const SBuildingBlocks_SVGElementDataBase* const pElementData = pSVGParser->GetSVGData(svgPath.c_str());
	if (pElementData == nullptr)
	{
		return;
	}

	const float playhead = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgPlayhead);
	const SDrawCommand_Batch* const pSourceBatch = pElementData->GetDrawCommands(playhead);
	if (pSourceBatch == nullptr)
	{
		return;
	}

	m_drawCommands.Copy(*pSourceBatch);

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableColorOverlay))
	{
		const Color_tpl<unsigned char>& fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
		m_drawCommands.SetColorOverride(fillColor);
	}
	else
	{
		IBuildingBlocksCanvasEnvironment* pEnv = m_rSceneNode->GetProxyEnvironment();
		if (pEnv == nullptr)
		{
			pEnv = m_rSceneNode->GetEnvironment();
		}
		if (pEnv != nullptr)
		{
			if (const SBuildingBlocks_StyleDef* const pStyleDef = pEnv->GetStyleDef())
			{
				m_drawCommands.SetStyleColors(*pEnv, *pStyleDef);
			}
		}
	}

	const float containPosY = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY);
	const float containPosX = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX);
	const EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior = m_rSceneNode->GetScalingBehaviorAsEnum();

	const Vec4& viewBox = pElementData->m_viewBox;
	const Vec3 contentSize = m_rSceneNode->GetContentSize();
	const Vec3 contentBoxOffset = m_rSceneNode->m_contentBoxOffset;

	m_viewBoxDimensions.x = viewBox.z;
	m_viewBoxDimensions.y = viewBox.w;

	float scaleX = 1.0f;
	float scaleY = 1.0f;
	float offsetX = contentBoxOffset.x - viewBox.x;
	float offsetY = contentBoxOffset.y - viewBox.y;

	if (m_viewBoxDimensions.x > FLT_MIN && m_viewBoxDimensions.y > FLT_MIN &&
		contentSize.x > FLT_MIN && contentSize.y > FLT_MIN)
	{
		switch (static_cast<int>(scalingBehavior))
		{
		case 0:
		{
			const float contentRatio = contentSize.x / contentSize.y;
			const float viewBoxRatio = m_viewBoxDimensions.x / m_viewBoxDimensions.y;
			if (contentRatio > viewBoxRatio)
			{
				scaleX = contentSize.y / m_viewBoxDimensions.y;
				scaleY = scaleX;
				offsetX += (contentSize.x - m_viewBoxDimensions.x * scaleX) * containPosX;
			}
			else
			{
				scaleX = contentSize.x / m_viewBoxDimensions.x;
				scaleY = scaleX;
				offsetY += (contentSize.y - m_viewBoxDimensions.y * scaleY) * containPosY;
			}
			break;
		}
		case 1:
			offsetX += (contentSize.x - m_viewBoxDimensions.x) * 0.5f;
			offsetY += (contentSize.y - m_viewBoxDimensions.y) * 0.5f;
			break;
		case EBuildingBlocks_SVGScalingBehavior::StretchX:
			scaleX = contentSize.x / m_viewBoxDimensions.x;
			break;
		case EBuildingBlocks_SVGScalingBehavior::StretchY:
			scaleY = contentSize.y / m_viewBoxDimensions.y;
			break;
		case EBuildingBlocks_SVGScalingBehavior::StretchXY:
			scaleX = contentSize.x / m_viewBoxDimensions.x;
			scaleY = contentSize.y / m_viewBoxDimensions.y;
			break;
		default:
			break;
		}
	}

	m_viewBoxScaler.m00 = scaleX;
	m_viewBoxScaler.m01 = 0.0f;
	m_viewBoxScaler.m02 = offsetX;
	m_viewBoxScaler.m10 = 0.0f;
	m_viewBoxScaler.m11 = scaleY;
	m_viewBoxScaler.m12 = offsetY;
	m_viewBoxScaler.m20 = 0.0f;
	m_viewBoxScaler.m21 = 0.0f;
	m_viewBoxScaler.m22 = 1.0f;

	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> svgDrawCommands;
	m_drawCommands.AppendSelfToFlatList(svgDrawCommands, true, false);

	const float nineSliceScale = m_rSceneNode->GetField(EBuildingBlocksNumberField::NineSliceScale);
	const bool flipVertical = m_rSceneNode->GetField(EBuildingBlocksBooleanField::SvgFlipVertical);
	const bool flipHorizontal = m_rSceneNode->GetField(EBuildingBlocksBooleanField::SvgFlipHorizontal);
	const bool enableNineSliceRect = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableNineSliceRect);

	ApplyGlobalTransform(
		svgDrawCommands,
		scalingBehavior,
		enableNineSliceRect,
		flipHorizontal,
		flipVertical,
		nineSliceScale,
		containPosX,
		containPosY);
}

void CBuildingBlocks_Base2DRenderer::BuildBaseDrawCommands()
{
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> drawCommands;
	const SBuildingBlocks_CalculatedBorderData* pBorderData = &SBuildingBlocks_CalculatedBorderData::Zero;

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBackground))
	{
		const Color_tpl<unsigned char>& bgColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColor);
		drawCommands.push_back(new SDrawCommand_BeginFill(bgColor));

		const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
		const SBuildingBlocks_CalculatedBorderData* const pOuterBorder =
			(pBorderPolicy != nullptr) ? &pBorderPolicy->GetCalculatedBorderData() : &SBuildingBlocks_CalculatedBorderData::Zero;
		BuildOuterBorderPath(drawCommands, *pOuterBorder);

		drawCommands.push_back(new SDrawCommand_EndFill());
	}

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill))
	{
		BuildSegmentDrawCommands(drawCommands);
	}

	if (const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>())
	{
		pBorderData = &pBorderPolicy->GetCalculatedBorderData();
	}
	BuildBorderDrawCommands(drawCommands, *pBorderData);

	if (!drawCommands.empty())
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill))
		{
			const float totalRadius =
				m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderTopRightRadius) +
				m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderTopLeftRadius) +
				m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderBottomLeftRadius) +
				m_rSceneNode->GetField(EBuildingBlocksNumberField::BorderBottomRightRadius);
			if (totalRadius > 0.0f)
			{
				m_baseDrawCommands.m_drawFullAlways = true;
			}
		}

		m_baseDrawCommands.SetDrawCommands(drawCommands, false);
	}
}

void CBuildingBlocks_Base2DRenderer::DrawBarSegments(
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
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands)
{
	if (currentX < startX)
	{
		return;
	}

	const bool useClip = (segmentAngle != 0.0f);
	float posX = currentX;

	while (posX <= endX && (deltaX >= 0.0f ? (posX <= boundsBottomRight.x) : (posX + segmentWidth >= boundsTopLeft.x)))
	{
		Vec2_tpl<float> topLeft(posX, currentY);
		Vec2_tpl<float> topRight(posX + segmentWidth, currentY);
		Vec2_tpl<float> bottomRight(posX + segmentWidth, currentY + segmentHeight);
		Vec2_tpl<float> bottomLeft(posX, currentY + segmentHeight);

		if (useClip)
		{
			const Vec3_tpl<float> rTL = rotationMat * Vec3_tpl<float>(topLeft.x, topLeft.y, 1.0f);
			const Vec3_tpl<float> rTR = rotationMat * Vec3_tpl<float>(topRight.x, topRight.y, 1.0f);
			const Vec3_tpl<float> rBR = rotationMat * Vec3_tpl<float>(bottomRight.x, bottomRight.y, 1.0f);
			const Vec3_tpl<float> rBL = rotationMat * Vec3_tpl<float>(bottomLeft.x, bottomLeft.y, 1.0f);

			topLeft = Vec2_tpl<float>(rTL.x, rTL.y);
			topRight = Vec2_tpl<float>(rTR.x, rTR.y);
			bottomRight = Vec2_tpl<float>(rBR.x, rBR.y);
			bottomLeft = Vec2_tpl<float>(rBL.x, rBL.y);

			Vec2_tpl<float> edgeTopStart = topLeft;
			Vec2_tpl<float> edgeTopEnd = topRight;
			Vec2_tpl<float> edgeRightStart = topRight;
			Vec2_tpl<float> edgeRightEnd = bottomRight;
			Vec2_tpl<float> edgeBottomStart = bottomRight;
			Vec2_tpl<float> edgeBottomEnd = bottomLeft;
			Vec2_tpl<float> edgeLeftStart = bottomLeft;
			Vec2_tpl<float> edgeLeftEnd = topLeft;

			const bool hasTop = Paint::CalculateLineClip(edgeTopStart, edgeTopEnd, 0.0f, fillSize.x, 0.0f, fillSize.y);
			const bool hasRight = Paint::CalculateLineClip(edgeRightStart, edgeRightEnd, 0.0f, fillSize.x, 0.0f, fillSize.y);
			const bool hasBottom = Paint::CalculateLineClip(edgeBottomStart, edgeBottomEnd, 0.0f, fillSize.x, 0.0f, fillSize.y);
			const bool hasLeft = Paint::CalculateLineClip(edgeLeftStart, edgeLeftEnd, 0.0f, fillSize.x, 0.0f, fillSize.y);

			if (hasTop || hasRight || hasBottom || hasLeft)
			{
				if (hasTop)
				{
					CreateBaseMoveTo(drawCommands, edgeTopStart.x, edgeTopStart.y);
					CreateBaseLineOrCurveTo(drawCommands, edgeTopEnd.x, edgeTopEnd.y);
				}
				else if (hasRight)
				{
					CreateBaseMoveTo(drawCommands, edgeRightStart.x, edgeRightStart.y);
				}
				else if (hasBottom)
				{
					CreateBaseMoveTo(drawCommands, edgeBottomStart.x, edgeBottomStart.y);
				}
				else
				{
					CreateBaseMoveTo(drawCommands, edgeLeftStart.x, edgeLeftStart.y);
				}

				if (hasRight)
				{
					if (!hasTop)
					{
						CreateBaseLineTo(drawCommands, edgeRightStart.x, edgeRightStart.y);
					}
					CreateBaseLineTo(drawCommands, edgeRightEnd.x, edgeRightEnd.y);
				}
				if (hasBottom)
				{
					if (!hasRight)
					{
						CreateBaseLineTo(drawCommands, edgeBottomStart.x, edgeBottomStart.y);
					}
					CreateBaseLineOrCurveTo(drawCommands, edgeBottomEnd.x, edgeBottomEnd.y);
				}
				if (hasLeft)
				{
					if (!hasBottom)
					{
						CreateBaseLineTo(drawCommands, edgeLeftStart.x, edgeLeftStart.y);
					}
					CreateBaseLineTo(drawCommands, edgeLeftEnd.x, edgeLeftEnd.y);
				}
			}
		}
		else
		{
			const float clampedLeft = clamp_tpl(topLeft.x, 0.0f, fillSize.x);
			const float clampedRight = clamp_tpl(topRight.x, 0.0f, fillSize.x);
			const float clampedTop = clamp_tpl(topLeft.y, 0.0f, fillSize.y);
			const float clampedBottom = clamp_tpl(bottomLeft.y, 0.0f, fillSize.y);

			if (clampedRight > clampedLeft && clampedBottom > clampedTop)
			{
				CreateBaseMoveTo(drawCommands, clampedLeft, clampedTop);
				CreateBaseLineOrCurveTo(drawCommands, clampedRight, clampedTop);
				CreateBaseLineTo(drawCommands, clampedRight, clampedBottom);
				CreateBaseLineOrCurveTo(drawCommands, clampedLeft, clampedBottom);
				CreateBaseLineTo(drawCommands, clampedLeft, clampedTop);
			}
		}

		if (deltaX == 0.0f)
		{
			break;
		}
		posX += deltaX;
	}
}

void CBuildingBlocks_Base2DRenderer::BuildSegmentDrawCommands(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands)
{
	float segmentAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentAngle);
	if (segmentAngle >= 90.0f)
	{
		segmentAngle -= 180.0f;
	}
	else if (segmentAngle < -90.0f)
	{
		segmentAngle += 180.0f;
	}

	const float segmentXOffset = m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentXOffset);
	float segmentSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentSize);
	float segmentSpacingSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentSpacingSize);

	const EBuildingBlocks_SizeBehavior::Enum sizeBehavior = m_rSceneNode->GetSegmentSizeBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum spacingBehavior = m_rSceneNode->GetSegmentSpacingBehaviorAsEnum();

	const Vec3 size = m_rSceneNode->GetSize();
	const Vec3 pivot = m_rSceneNode->GetPivot();

	if (sizeBehavior == EBuildingBlocks_SizeBehavior::PercentOfX)
	{
		segmentSize *= size.x;
	}
	else if (sizeBehavior == EBuildingBlocks_SizeBehavior::PercentOfY)
	{
		segmentSize *= size.y;
	}

	if (spacingBehavior == EBuildingBlocks_SizeBehavior::PercentOfX)
	{
		segmentSpacingSize *= size.x;
	}
	else if (spacingBehavior == EBuildingBlocks_SizeBehavior::PercentOfY)
	{
		segmentSpacingSize *= size.y;
	}

	if (segmentSize <= 0.0f)
	{
		return;
	}

	const Color_tpl<unsigned char>& segmentColor = m_rSceneNode->GetField(EBuildingBlocksColorField::SegmentColor);
	drawCommands.push_back(new SDrawCommand_BeginFill(segmentColor));

	const float angleRad = DEG2RAD(segmentAngle);
	const float cosA = cosf(angleRad);
	const float sinA = sinf(angleRad);

	Matrix33_tpl<float> rotationMat(IDENTITY);
	rotationMat.m00 = cosA;
	rotationMat.m01 = -sinA;
	rotationMat.m02 = pivot.x * (1.0f - cosA) + pivot.y * sinA;
	rotationMat.m10 = sinA;
	rotationMat.m11 = cosA;
	rotationMat.m12 = pivot.y * (1.0f - cosA) - pivot.x * sinA;

	const Vec2_tpl<float> fillSize(size.x, size.y);
	const float invCos = (fabsf(cosA) > 0.0001f) ? (1.0f / fabsf(cosA)) : 1.0f;
	const float boundExtentX = size.x * invCos + size.y * fabsf(sinA);
	const float boundExtentY = size.y * invCos + size.x * fabsf(sinA);
	const float minX = pivot.x - boundExtentX;
	const float maxX = pivot.x + boundExtentX;
	const float minY = pivot.y - boundExtentY;
	const float maxY = pivot.y + boundExtentY;

	const Vec2_tpl<float> boundsTopLeft(minX, minY);
	const Vec2_tpl<float> boundsBottomRight(maxX, maxY);
	const float step = segmentSize + segmentSpacingSize;
	const float segmentHeight = maxY - minY;
	const float startPosX = segmentXOffset * size.x;

	DrawBarSegments(
		startPosX,
		minX,
		maxX,
		minY,
		segmentHeight,
		segmentSize,
		rotationMat,
		fillSize,
		boundsTopLeft,
		boundsBottomRight,
		segmentAngle,
		step,
		drawCommands);

	DrawBarSegments(
		startPosX - step,
		minX,
		maxX,
		minY,
		segmentHeight,
		segmentSize,
		rotationMat,
		fillSize,
		boundsTopLeft,
		boundsBottomRight,
		segmentAngle,
		-step,
		drawCommands);

	drawCommands.push_back(new SDrawCommand_EndFill());
}

void CBuildingBlocks_Base2DRenderer::BuildBorderDrawCommands(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	if (rBorder.m_TW <= 0.0f && rBorder.m_RW <= 0.0f && rBorder.m_BW <= 0.0f && rBorder.m_LW <= 0.0f)
	{
		return;
	}

	const Color_tpl<unsigned char>& topColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorTop);
	const Color_tpl<unsigned char>& rightColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorRight);
	const Color_tpl<unsigned char>& bottomColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorBottom);
	const Color_tpl<unsigned char>& leftColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorLeft);

	if (topColor == rightColor && topColor == bottomColor && topColor == leftColor)
	{
		drawCommands.push_back(new SDrawCommand_BeginFill(topColor));
		BuildOuterBorderPath(drawCommands, rBorder);
		BuildInnerBorderPath(drawCommands, rBorder);
		drawCommands.push_back(new SDrawCommand_EndFill());
	}
	else
	{
		BuildSegmentedBorder(drawCommands, rBorder);
	}
}

void CBuildingBlocks_Base2DRenderer::BuildOuterBorderPath(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	const float cos225 = 0.92387953f;
	const float cos45 = 0.70710678f;
	const float sin225 = 0.38268343f;
	const Vec3 size = m_rSceneNode->GetSize();

	CreateBaseMoveTo(drawCommands, rBorder.m_TlOuterRadiusX, 0.0f);

	if (size.x > rBorder.m_TlOuterRadiusX + rBorder.m_TrOuterRadiusX)
	{
		CreateBaseLineOrCurveTo(drawCommands, size.x - rBorder.m_TrOuterRadiusX, 0.0f);
	}

	if (rBorder.m_TrOuterRadiusX > 0.0f)
	{
		const float cornerX = size.x - rBorder.m_TrOuterRadiusX;
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer))
		{
			CreateBaseLineTo(drawCommands, size.x, rBorder.m_TrOuterRadiusY);
		}
		else
		{
			const float ctrlYScale = rBorder.m_TrOuterRadiusY / cos225;
			const float ctrlXScale = rBorder.m_TrOuterRadiusX / cos225;

			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * sin225,
				rBorder.m_TrOuterRadiusY - ctrlYScale * cos225,
				cornerX + rBorder.m_TrOuterRadiusX * cos45,
				rBorder.m_TrOuterRadiusY - rBorder.m_TrOuterRadiusY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * cos225,
				rBorder.m_TrOuterRadiusY - ctrlYScale * sin225,
				size.x,
				rBorder.m_TrOuterRadiusY);
		}
	}

	if (size.y > rBorder.m_TrOuterRadiusY + rBorder.m_BrOuterRadiusY)
	{
		CreateBaseLineOrCurveTo(drawCommands, size.x, size.y - rBorder.m_BrOuterRadiusY);
	}

	if (rBorder.m_BrOuterRadiusX > 0.0f)
	{
		const float cornerX = size.x - rBorder.m_BrOuterRadiusX;
		const float cornerY = size.y - rBorder.m_BrOuterRadiusY;
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer))
		{
			CreateBaseLineTo(drawCommands, cornerX, size.y);
		}
		else
		{
			const float ctrlXScale = rBorder.m_BrOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_BrOuterRadiusY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				cornerX + rBorder.m_BrOuterRadiusX * cos45,
				cornerY + rBorder.m_BrOuterRadiusY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				cornerX,
				size.y);
		}
	}

	if (size.x > rBorder.m_BrOuterRadiusX + rBorder.m_BlOuterRadiusX)
	{
		CreateBaseLineOrCurveTo(drawCommands, rBorder.m_BlOuterRadiusX, size.y);
	}

	if (rBorder.m_BlOuterRadiusX > 0.0f)
	{
		const float cornerY = size.y - rBorder.m_BlOuterRadiusY;
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer))
		{
			CreateBaseLineTo(drawCommands, 0.0f, cornerY);
		}
		else
		{
			const float ctrlXScale = rBorder.m_BlOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_BlOuterRadiusY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				rBorder.m_BlOuterRadiusX - ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				rBorder.m_BlOuterRadiusX - rBorder.m_BlOuterRadiusX * cos45,
				cornerY + rBorder.m_BlOuterRadiusY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				rBorder.m_BlOuterRadiusX - ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				0.0f,
				cornerY);
		}
	}

	if (size.y > rBorder.m_BlOuterRadiusY + rBorder.m_TlOuterRadiusY)
	{
		CreateBaseLineOrCurveTo(drawCommands, 0.0f, rBorder.m_TlOuterRadiusY);
	}

	if (rBorder.m_TlOuterRadiusX > 0.0f)
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer))
		{
			CreateBaseLineTo(drawCommands, rBorder.m_TlOuterRadiusX, 0.0f);
		}
		else
		{
			const float ctrlXScale = rBorder.m_TlOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_TlOuterRadiusY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				rBorder.m_TlOuterRadiusX - ctrlXScale * cos225,
				rBorder.m_TlOuterRadiusY - ctrlYScale * sin225,
				rBorder.m_TlOuterRadiusX - rBorder.m_TlOuterRadiusX * cos45,
				rBorder.m_TlOuterRadiusY - rBorder.m_TlOuterRadiusY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				rBorder.m_TlOuterRadiusX - ctrlXScale * sin225,
				rBorder.m_TlOuterRadiusY - ctrlYScale * cos225,
				rBorder.m_TlOuterRadiusX,
				0.0f);
		}
	}
}

void CBuildingBlocks_Base2DRenderer::BuildInnerBorderPath(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	const float cos225 = 0.92387953f;
	const float cos45 = 0.70710678f;
	const float sin225 = 0.38268343f;
	const Vec3 size = m_rSceneNode->GetSize();

	const float tlInnerRX = std::max(0.0f, rBorder.m_TlOuterRadiusX - rBorder.m_LW);
	const float tlInnerRY = std::max(0.0f, rBorder.m_TlOuterRadiusY - rBorder.m_TW);
	const float trInnerRX = std::max(0.0f, rBorder.m_TrOuterRadiusX - rBorder.m_RW);
	const float trInnerRY = std::max(0.0f, rBorder.m_TrOuterRadiusY - rBorder.m_TW);
	const float brInnerRX = std::max(0.0f, rBorder.m_BrOuterRadiusX - rBorder.m_RW);
	const float brInnerRY = std::max(0.0f, rBorder.m_BrOuterRadiusY - rBorder.m_BW);
	const float blInnerRX = std::max(0.0f, rBorder.m_BlOuterRadiusX - rBorder.m_LW);
	const float blInnerRY = std::max(0.0f, rBorder.m_BlOuterRadiusY - rBorder.m_BW);

	const bool tlChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer) && (tlInnerRX > 0.0f) && (tlInnerRY > 0.0f);
	const bool trChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer) && (trInnerRX > 0.0f) && (trInnerRY > 0.0f);
	const bool brChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer) && (brInnerRX > 0.0f) && (brInnerRY > 0.0f);
	const bool blChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer) && (blInnerRX > 0.0f) && (blInnerRY > 0.0f);

	const float topChamferOffsetL = tlChamfer ? (sin225 * rBorder.m_TW) : 0.0f;
	const float topChamferOffsetR = trChamfer ? (sin225 * rBorder.m_TW) : 0.0f;
	const float rightChamferOffsetT = trChamfer ? (sin225 * rBorder.m_RW) : 0.0f;
	const float rightChamferOffsetB = brChamfer ? (sin225 * rBorder.m_RW) : 0.0f;
	const float bottomChamferOffsetR = brChamfer ? (sin225 * rBorder.m_BW) : 0.0f;
	const float bottomChamferOffsetL = blChamfer ? (sin225 * rBorder.m_BW) : 0.0f;
	const float leftChamferOffsetB = blChamfer ? (sin225 * rBorder.m_LW) : 0.0f;
	const float leftChamferOffsetT = tlChamfer ? (sin225 * rBorder.m_LW) : 0.0f;

	const float innerLeft = rBorder.m_LW;
	const float innerTop = rBorder.m_TW;
	const float innerRight = size.x - rBorder.m_RW;
	const float innerBottom = size.y - rBorder.m_BW;

	const float startX = std::max(rBorder.m_LW, rBorder.m_TlOuterRadiusX) + topChamferOffsetL;
	const float startY = innerTop;
	CreateBaseMoveTo(drawCommands, startX, startY);

	if (size.x > rBorder.m_TlOuterRadiusX + rBorder.m_TrOuterRadiusX + topChamferOffsetL + topChamferOffsetR)
	{
		CreateBaseLineOrCurveTo(
			drawCommands,
			innerRight - trInnerRX - topChamferOffsetR,
			innerTop);
	}

	if (trInnerRX > 0.0f && trInnerRY > 0.0f)
	{
		const float cornerX = innerRight - trInnerRX;
		const float cornerY = innerTop + trInnerRY;
		if (trChamfer)
		{
			CreateBaseLineTo(drawCommands, innerRight, cornerY + rightChamferOffsetT);
		}
		else
		{
			const float ctrlXScale = trInnerRX / cos225;
			const float ctrlYScale = trInnerRY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * sin225,
				cornerY - ctrlYScale * cos225,
				cornerX + trInnerRX * cos45,
				cornerY - trInnerRY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * cos225,
				cornerY - ctrlYScale * sin225,
				innerRight,
				cornerY);
		}
	}
	else
	{
		CreateBaseLineTo(drawCommands, innerRight, innerTop);
	}

	if (size.y > rBorder.m_TrOuterRadiusY + rBorder.m_BrOuterRadiusY + rightChamferOffsetT + rightChamferOffsetB)
	{
		CreateBaseLineOrCurveTo(
			drawCommands,
			innerRight,
			innerBottom - brInnerRY - rightChamferOffsetB);
	}

	if (brInnerRX > 0.0f && brInnerRY > 0.0f)
	{
		const float cornerX = innerRight - brInnerRX;
		const float cornerY = innerBottom - brInnerRY;
		if (brChamfer)
		{
			CreateBaseLineTo(drawCommands, cornerX - bottomChamferOffsetR, innerBottom);
		}
		else
		{
			const float ctrlXScale = brInnerRX / cos225;
			const float ctrlYScale = brInnerRY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				cornerX + brInnerRX * cos45,
				cornerY + brInnerRY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				cornerX + ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				cornerX,
				innerBottom);
		}
	}
	else
	{
		CreateBaseLineTo(drawCommands, innerRight, innerBottom);
	}

	if (size.x > rBorder.m_BrOuterRadiusX + rBorder.m_BlOuterRadiusX + bottomChamferOffsetR + bottomChamferOffsetL)
	{
		CreateBaseLineOrCurveTo(
			drawCommands,
			innerLeft + blInnerRX + bottomChamferOffsetL,
			innerBottom);
	}

	if (blInnerRX > 0.0f && blInnerRY > 0.0f)
	{
		const float cornerX = innerLeft + blInnerRX;
		const float cornerY = innerBottom - blInnerRY;
		if (blChamfer)
		{
			CreateBaseLineTo(drawCommands, innerLeft, cornerY - leftChamferOffsetB);
		}
		else
		{
			const float ctrlXScale = blInnerRX / cos225;
			const float ctrlYScale = blInnerRY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				cornerX - ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				cornerX - blInnerRX * cos45,
				cornerY + blInnerRY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				cornerX - ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				innerLeft,
				cornerY);
		}
	}
	else
	{
		CreateBaseLineTo(drawCommands, innerLeft, innerBottom);
	}

	if (size.y > rBorder.m_BlOuterRadiusY + rBorder.m_TlOuterRadiusY + leftChamferOffsetB + leftChamferOffsetT)
	{
		CreateBaseLineOrCurveTo(
			drawCommands,
			innerLeft,
			innerTop + tlInnerRY + leftChamferOffsetT);
	}

	if (tlInnerRX > 0.0f && tlInnerRY > 0.0f)
	{
		const float cornerX = innerLeft + tlInnerRX;
		const float cornerY = innerTop + tlInnerRY;
		if (tlChamfer)
		{
			CreateBaseLineTo(drawCommands, startX, startY);
		}
		else
		{
			const float ctrlXScale = tlInnerRX / cos225;
			const float ctrlYScale = tlInnerRY / cos225;

			CreateBaseCurveTo(
				drawCommands,
				cornerX - ctrlXScale * cos225,
				cornerY - ctrlYScale * sin225,
				cornerX - tlInnerRX * cos45,
				cornerY - tlInnerRY * cos45);
			CreateBaseCurveTo(
				drawCommands,
				cornerX - ctrlXScale * sin225,
				cornerY - ctrlYScale * cos225,
				startX,
				startY);
		}
	}
	else
	{
		CreateBaseLineTo(drawCommands, startX, startY);
	}
}

void CBuildingBlocks_Base2DRenderer::BuildSegmentedBorder(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	const Vec3 size = m_rSceneNode->GetSize();
	const bool tlChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer);
	const bool trChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer);
	const bool brChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer);
	const bool blChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer);

	if (rBorder.m_TW > 0.0f)
	{
		Matrix33_tpl<float> topTransform(IDENTITY);
		const Color_tpl<unsigned char>& topColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorTop);
		BuildSegmentedBorderSide(
			drawCommands,
			topColor,
			topTransform,
			rBorder.m_TW,
			rBorder.m_TlOuterRadiusX,
			rBorder.m_TlOuterRadiusY,
			tlChamfer,
			rBorder.m_TrOuterRadiusX,
			rBorder.m_TrOuterRadiusY,
			trChamfer,
			rBorder.m_LW,
			rBorder.m_RW,
			size.x);
	}

	if (rBorder.m_RW > 0.0f)
	{
		Matrix33_tpl<float> rightTransform(ZERO);
		rightTransform.m01 = -1.0f;
		rightTransform.m02 = size.x;
		rightTransform.m10 = 1.0f;
		rightTransform.m22 = 1.0f;

		const Color_tpl<unsigned char>& rightColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorRight);
		BuildSegmentedBorderSide(
			drawCommands,
			rightColor,
			rightTransform,
			rBorder.m_RW,
			rBorder.m_TrOuterRadiusY,
			rBorder.m_TrOuterRadiusX,
			trChamfer,
			rBorder.m_BrOuterRadiusY,
			rBorder.m_BrOuterRadiusX,
			brChamfer,
			rBorder.m_TW,
			rBorder.m_BW,
			size.y);
	}

	if (rBorder.m_BW > 0.0f)
	{
		Matrix33_tpl<float> bottomTransform(ZERO);
		bottomTransform.m00 = -1.0f;
		bottomTransform.m02 = size.x;
		bottomTransform.m11 = -1.0f;
		bottomTransform.m12 = size.y;
		bottomTransform.m22 = 1.0f;

		const Color_tpl<unsigned char>& bottomColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorBottom);
		BuildSegmentedBorderSide(
			drawCommands,
			bottomColor,
			bottomTransform,
			rBorder.m_BW,
			rBorder.m_BrOuterRadiusX,
			rBorder.m_BrOuterRadiusY,
			brChamfer,
			rBorder.m_BlOuterRadiusX,
			rBorder.m_BlOuterRadiusY,
			blChamfer,
			rBorder.m_RW,
			rBorder.m_LW,
			size.x);
	}

	if (rBorder.m_LW > 0.0f)
	{
		Matrix33_tpl<float> leftTransform(ZERO);
		leftTransform.m01 = 1.0f;
		leftTransform.m10 = -1.0f;
		leftTransform.m12 = size.y;
		leftTransform.m22 = 1.0f;

		const Color_tpl<unsigned char>& leftColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorLeft);
		BuildSegmentedBorderSide(
			drawCommands,
			leftColor,
			leftTransform,
			rBorder.m_LW,
			rBorder.m_BlOuterRadiusY,
			rBorder.m_BlOuterRadiusX,
			blChamfer,
			rBorder.m_TlOuterRadiusY,
			rBorder.m_TlOuterRadiusX,
			tlChamfer,
			rBorder.m_BW,
			rBorder.m_TW,
			size.y);
	}
}

void CBuildingBlocks_Base2DRenderer::BuildSegmentedBorderSide(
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
	float w)
{
	if (tW <= 0.0f)
	{
		return;
	}

	const float lInnerRX = std::max(0.0f, lRX - lW);
	const float lInnerRY = std::max(0.0f, lRY - tW);
	const float rInnerRX = std::max(0.0f, rRX - rW);
	const float rInnerRY = std::max(0.0f, rRY - tW);

	const float leftJoinX = (lW > 0.0f) ? (lW * (lRX / std::max(0.0001f, lRX))) : 0.0f;
	const float rightJoinX = (rW > 0.0f) ? (rW * (rRX / std::max(0.0001f, rRX))) : 0.0f;

	const float outerStartX = std::max(0.0f, lRX * (1.0f - cosf(gf_PI * 0.25f)));
	const float outerStartY = (lRX > 0.0f && lRY > 0.0f) ? (lRY * (1.0f - sinf(gf_PI * 0.25f))) : 0.0f;
	const float outerLeftEndX = lRX;
	const float outerRightStartX = w - rRX;
	const float outerEndX = w - std::max(0.0f, rRX * (1.0f - cosf(gf_PI * 0.25f)));
	const float outerEndY = (rRX > 0.0f && rRY > 0.0f) ? (rRY * (1.0f - sinf(gf_PI * 0.25f))) : 0.0f;

	const float innerLeftX = std::max(leftJoinX, lW);
	const float innerRightX = w - std::max(rightJoinX, rW);

	drawCommands.push_back(new SDrawCommand_BeginFill(fillColor));

	const Vec3_tpl<float> startPt = xformVec * Vec3_tpl<float>(outerStartX, outerStartY, 1.0f);
	CreateBaseMoveTo(drawCommands, startPt.x, startPt.y);

	if (lRX > 0.0f && lRY > 0.0f)
	{
		if (lRChamfer)
		{
			const Vec3_tpl<float> topStart = xformVec * Vec3_tpl<float>(outerLeftEndX, 0.0f, 1.0f);
			CreateBaseLineTo(drawCommands, topStart.x, topStart.y);
		}
		else
		{
			const float maxStep = gf_PI * 0.25f;
			const float startAngle = -gf_PI * 0.75f;
			const float endAngle = -gf_PI * 0.5f;
			float angle = startAngle;
			while (angle < endAngle)
			{
				const float nextAngle = std::min(endAngle, angle + maxStep);
				const float midAngle = (angle + nextAngle) * 0.5f;
				const float invCos = 1.0f / cosf((nextAngle - angle) * 0.5f);

				const float cxLocal = lRX + cosf(midAngle) * lRX * invCos;
				const float cyLocal = lRY + sinf(midAngle) * lRY * invCos;
				const float axLocal = lRX + cosf(nextAngle) * lRX;
				const float ayLocal = lRY + sinf(nextAngle) * lRY;

				const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(cxLocal, cyLocal, 1.0f);
				const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(axLocal, ayLocal, 1.0f);
				CreateBaseCurveTo(drawCommands, cp.x, cp.y, anchor.x, anchor.y);
				angle = nextAngle;
			}
		}
	}

	if (outerRightStartX > outerLeftEndX)
	{
		const Vec3_tpl<float> topEnd = xformVec * Vec3_tpl<float>(outerRightStartX, 0.0f, 1.0f);
		CreateBaseLineOrCurveTo(drawCommands, topEnd.x, topEnd.y);
	}

	if (rRX > 0.0f && rRY > 0.0f)
	{
		if (rRChamfer)
		{
			const Vec3_tpl<float> endPt = xformVec * Vec3_tpl<float>(outerEndX, outerEndY, 1.0f);
			CreateBaseLineTo(drawCommands, endPt.x, endPt.y);
		}
		else
		{
			const float maxStep = gf_PI * 0.25f;
			const float startAngle = -gf_PI * 0.5f;
			const float endAngle = -gf_PI * 0.25f;
			float angle = startAngle;
			while (angle < endAngle)
			{
				const float nextAngle = std::min(endAngle, angle + maxStep);
				const float midAngle = (angle + nextAngle) * 0.5f;
				const float invCos = 1.0f / cosf((nextAngle - angle) * 0.5f);

				const float cxLocal = outerRightStartX + cosf(midAngle) * rRX * invCos;
				const float cyLocal = rRY + sinf(midAngle) * rRY * invCos;
				const float axLocal = outerRightStartX + cosf(nextAngle) * rRX;
				const float ayLocal = rRY + sinf(nextAngle) * rRY;

				const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(cxLocal, cyLocal, 1.0f);
				const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(axLocal, ayLocal, 1.0f);
				CreateBaseCurveTo(drawCommands, cp.x, cp.y, anchor.x, anchor.y);
				angle = nextAngle;
			}
		}
	}

	if (rInnerRX > 0.0f && rInnerRY > 0.0f)
	{
		const float innerMidX = (w - rW) - rInnerRX + cosf(-gf_PI * 0.25f) * rInnerRX;
		const float innerMidY = tW + rInnerRY + sinf(-gf_PI * 0.25f) * rInnerRY;
		const Vec3_tpl<float> innerRightCorner = xformVec * Vec3_tpl<float>(innerMidX, innerMidY, 1.0f);
		CreateBaseLineTo(drawCommands, innerRightCorner.x, innerRightCorner.y);

		if (rRChamfer)
		{
			const Vec3_tpl<float> innerTopRight = xformVec * Vec3_tpl<float>((w - rW) - rInnerRX, tW, 1.0f);
			CreateBaseLineTo(drawCommands, innerTopRight.x, innerTopRight.y);
		}
		else
		{
			const float maxStep = gf_PI * 0.25f;
			float angle = -gf_PI * 0.25f;
			const float endAngle = -gf_PI * 0.5f;
			while (angle > endAngle)
			{
				const float nextAngle = std::max(endAngle, angle - maxStep);
				const float midAngle = (angle + nextAngle) * 0.5f;
				const float invCos = 1.0f / cosf((angle - nextAngle) * 0.5f);

				const float cxLocal = (w - rW) - rInnerRX + cosf(midAngle) * rInnerRX * invCos;
				const float cyLocal = tW + rInnerRY + sinf(midAngle) * rInnerRY * invCos;
				const float axLocal = (w - rW) - rInnerRX + cosf(nextAngle) * rInnerRX;
				const float ayLocal = tW + rInnerRY + sinf(nextAngle) * rInnerRY;

				const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(cxLocal, cyLocal, 1.0f);
				const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(axLocal, ayLocal, 1.0f);
				CreateBaseCurveTo(drawCommands, cp.x, cp.y, anchor.x, anchor.y);
				angle = nextAngle;
			}
		}
	}
	else
	{
		const Vec3_tpl<float> innerRightPt = xformVec * Vec3_tpl<float>(innerRightX, tW, 1.0f);
		CreateBaseLineTo(drawCommands, innerRightPt.x, innerRightPt.y);
	}

	const float innerTopLeftTargetX = (lInnerRX > 0.0f && lInnerRY > 0.0f) ? (lW + lInnerRX) : innerLeftX;
	const float innerTopRightStartX = (rInnerRX > 0.0f && rInnerRY > 0.0f) ? ((w - rW) - rInnerRX) : innerRightX;
	if (innerTopRightStartX > innerTopLeftTargetX)
	{
		const Vec3_tpl<float> innerTopLeftPt = xformVec * Vec3_tpl<float>(innerTopLeftTargetX, tW, 1.0f);
		CreateBaseLineOrCurveTo(drawCommands, innerTopLeftPt.x, innerTopLeftPt.y);
	}

	if (lInnerRX > 0.0f && lInnerRY > 0.0f)
	{
		if (lRChamfer)
		{
			const float innerMidX = lW + lInnerRX + cosf(-gf_PI * 0.75f) * lInnerRX;
			const float innerMidY = tW + lInnerRY + sinf(-gf_PI * 0.75f) * lInnerRY;
			const Vec3_tpl<float> innerLeftCorner = xformVec * Vec3_tpl<float>(innerMidX, innerMidY, 1.0f);
			CreateBaseLineTo(drawCommands, innerLeftCorner.x, innerLeftCorner.y);
		}
		else
		{
			const float maxStep = gf_PI * 0.25f;
			float angle = -gf_PI * 0.5f;
			const float endAngle = -gf_PI * 0.75f;
			while (angle > endAngle)
			{
				const float nextAngle = std::max(endAngle, angle - maxStep);
				const float midAngle = (angle + nextAngle) * 0.5f;
				const float invCos = 1.0f / cosf((angle - nextAngle) * 0.5f);

				const float cxLocal = lW + lInnerRX + cosf(midAngle) * lInnerRX * invCos;
				const float cyLocal = tW + lInnerRY + sinf(midAngle) * lInnerRY * invCos;
				const float axLocal = lW + lInnerRX + cosf(nextAngle) * lInnerRX;
				const float ayLocal = tW + lInnerRY + sinf(nextAngle) * lInnerRY;

				const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(cxLocal, cyLocal, 1.0f);
				const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(axLocal, ayLocal, 1.0f);
				CreateBaseCurveTo(drawCommands, cp.x, cp.y, anchor.x, anchor.y);
				angle = nextAngle;
			}
		}
	}
	else
	{
		const Vec3_tpl<float> innerLeftPt = xformVec * Vec3_tpl<float>(innerLeftX, tW, 1.0f);
		CreateBaseLineTo(drawCommands, innerLeftPt.x, innerLeftPt.y);
	}

	CreateBaseLineTo(drawCommands, startPt.x, startPt.y);
	drawCommands.push_back(new SDrawCommand_EndFill());
}

void CBuildingBlocks_Base2DRenderer::CreateBaseMoveTo(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	float x,
	float y)
{
	m_currentBasePenPos.x = x;
	m_currentBasePenPos.y = y;

	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	drawCommands.push_back(new SDrawCommand_MoveTo(pt.x, pt.y));
}

void CBuildingBlocks_Base2DRenderer::CreateBaseLineTo(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	float x,
	float y)
{
	m_currentBasePenPos.x = x;
	m_currentBasePenPos.y = y;

	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	drawCommands.push_back(new SDrawCommand_LineTo(pt.x, pt.y));
}

void CBuildingBlocks_Base2DRenderer::CreateBaseCurveTo(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	float cpX,
	float cpY,
	float x,
	float y)
{
	m_currentBasePenPos.x = x;
	m_currentBasePenPos.y = y;

	Vec3_tpl<float> cp(cpX, cpY, 0.0f);
	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(cp, true, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	drawCommands.push_back(new SDrawCommand_CurveTo(cp.x, cp.y, pt.x, pt.y));
}

void CBuildingBlocks_Base2DRenderer::CreateBaseLineOrCurveTo(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	float x,
	float y)
{
	if (!m_rSceneNode->GetField(EBuildingBlocksBooleanField::InheritRadialRotation) ||
		!m_rSceneNode->GetField(EBuildingBlocksBooleanField::InheritRadialShapeWarp))
	{
		CreateBaseLineTo(drawCommands, x, y);
		return;
	}

	const Vec4 adjacentSpacing = m_rSceneNode->m_adjacentSpacing;
	const Vec3 postTransformOffset = m_rSceneNode->m_postTransformSizeOffset;
	const Vec3 calculatedPos = m_rSceneNode->GetCalculatedPosition();
	const Vec3 calculatedSize = m_rSceneNode->GetSize();

	const float safeWidth = (calculatedSize.x > FLT_MIN) ? calculatedSize.x : 1.0f;
	const float safeHeight = (calculatedSize.y > FLT_MIN) ? calculatedSize.y : 1.0f;
	const float baseAppliedRadialTransform = m_rSceneNode->m_appliedRadialTransform;
	const float baseAppliedRadialRotation = m_rSceneNode->m_appliedRadialRotation;

	float radialTransformRatio = m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
	float pivotOffset = 0.0f;
	float radiusBase = 0.0f;
	float totalAngleSpan = 0.0f;
	float angleSign = 1.0f;

	if (fabsf(radialTransformRatio) > FLT_MIN)
	{
		if (radialTransformRatio <= 0.0f)
		{
			const float offsetRatio = postTransformOffset.x * (m_currentBasePenPos.x / safeWidth);
			radiusBase = (m_currentBasePenPos.x - offsetRatio) + baseAppliedRadialRotation;
			pivotOffset = ((1.0f - (m_currentBasePenPos.x / safeWidth)) * postTransformOffset.x + m_currentBasePenPos.x) - radiusBase;
		}
		else
		{
			const float offsetRatio = postTransformOffset.x * (m_currentBasePenPos.x / safeWidth);
			radiusBase = baseAppliedRadialRotation - (m_currentBasePenPos.x - offsetRatio);
			pivotOffset = baseAppliedRadialRotation;
		}
		totalAngleSpan = fabsf(radialTransformRatio) * (-gf_PI);
		angleSign = 0.5f * safeHeight;
	}
	else if (const CBuildingBlocks_SceneNode* const pParent = m_rSceneNode->m_parentNode)
	{
		radialTransformRatio = pParent->m_appliedRadialTransformRatio;
		const float parentRotation = pParent->m_appliedRadialRotation;
		if (radialTransformRatio == 0.0f)
		{
			totalAngleSpan = (-gf_PI) - baseAppliedRadialTransform;
			const float r = (parentRotation - calculatedPos.x) - x;
			radiusBase = r;
			const float centerAngle = totalAngleSpan;
			pivotOffset = cosf(centerAngle) * (-r - x);
			angleSign = sinf(centerAngle) * (-r - x);
		}
		else
		{
			const float r = parentRotation + calculatedPos.x + x;
			radiusBase = r;
			totalAngleSpan = baseAppliedRadialTransform;
			pivotOffset = cosf(totalAngleSpan) * (-(r - x));
			angleSign = sinf(totalAngleSpan) * (-(r - x));
		}
	}

	if (radialTransformRatio != 0.0f)
	{
		const float prevY = m_currentBasePenPos.y;
		const float halfSpan = totalAngleSpan;
		const float spanFull = halfSpan * 2.0f;

		float startArcAngle = halfSpan - (prevY / safeHeight) * spanFull;
		float endArcAngle = halfSpan - (y / safeHeight) * spanFull;

		const float safeSpanDiv = (fabsf(radiusBase) > FLT_MIN) ? radiusBase : 1.0f;
		const bool bReverse = (radialTransformRatio > 0.0f);

		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::MaintainGapLength))
		{
			float innerR = (fabsf(baseAppliedRadialRotation) > FLT_MIN) ? baseAppliedRadialRotation : 1.0f;
			if (const CBuildingBlocks_SceneNode* const pParent = m_rSceneNode->m_parentNode)
			{
				const float diff = innerR - (pParent->GetSize().x - pParent->m_postTransformSizeOffset.x);
				innerR = (fabsf(diff) > FLT_MIN) ? diff : 1.0f;
			}
			const float gapStart = std::max(0.0f, (adjacentSpacing.z / innerR) - (adjacentSpacing.z / safeSpanDiv));
			const float gapEnd = std::max(0.0f, (adjacentSpacing.x / innerR) - (adjacentSpacing.x / safeSpanDiv));
			startArcAngle += gapEnd;
			endArcAngle += gapEnd;
			if (fabsf(endArcAngle - startArcAngle) <= gapStart)
			{
				const float centerX = pivotOffset;
				const float centerY = angleSign;
				(void)centerX;
				(void)centerY;
			}
		}

		const float radius = safeHeight * 0.5f;
		float remainingAngle = fabsf(endArcAngle - startArcAngle);
		if (remainingAngle > 0.0f)
		{
			float coveredAngle = 0.0f;
			float currentAngle = startArcAngle;
			while (coveredAngle < remainingAngle)
			{
				const float stepAngle = std::min(gf_PI * 0.25f, remainingAngle - coveredAngle);
				coveredAngle += stepAngle;
				const float invCos = radius / cosf(stepAngle * 0.5f);

				float signedStep = stepAngle;
				if (bReverse)
				{
					currentAngle -= stepAngle;
					signedStep = -stepAngle;
				}
				else
				{
					currentAngle += stepAngle;
				}

				float ctrlAngle = currentAngle - (signedStep * 0.5f);
				float anchorAngle = currentAngle;
				if (bReverse)
				{
					ctrlAngle = (-gf_PI) - ctrlAngle;
					anchorAngle = (-gf_PI) - currentAngle;
				}

				const float cx = pivotOffset + cosf(ctrlAngle) * invCos;
				const float cy = angleSign + sinf(ctrlAngle) * invCos;
				const float ax = pivotOffset + cosf(anchorAngle) * radius;
				const float ay = angleSign + sinf(anchorAngle) * radius;
				drawCommands.push_back(new SDrawCommand_CurveTo(cx, cy, ax, ay));
			}
		}

		m_currentBasePenPos.x = x;
		m_currentBasePenPos.y = y;
		return;
	}

	m_currentBasePenPos.x = x;
	m_currentBasePenPos.y = y;
	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	drawCommands.push_back(new SDrawCommand_LineTo(pt.x, pt.y));
}

bool CBuildingBlocks_Base2DRenderer::OptimizedBaseResize(
	const Vec3_tpl<float>& newSize,
	const Vec3_tpl<float>& oldSize)
{
	const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
	const SBuildingBlocks_CalculatedBorderData& rBorder =
		(pBorderPolicy != nullptr) ? pBorderPolicy->GetCalculatedBorderData() : SBuildingBlocks_CalculatedBorderData::Zero;
	return OptimizedBaseResizeImpl(newSize, oldSize, rBorder);
}

bool CBuildingBlocks_Base2DRenderer::OptimizedBaseResizeImpl(
	const Vec3_tpl<float>& newSize,
	const Vec3_tpl<float>& oldSize,
	const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	if (m_rSceneNode->GetBorderTopLeftRadiusBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto ||
		m_rSceneNode->GetBorderTopRightRadiusBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto ||
		m_rSceneNode->GetBorderBottomRightRadiusBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto ||
		m_rSceneNode->GetBorderBottomLeftRadiusBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto)
	{
		return false;
	}

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::InheritRadialShapeWarp))
	{
		if (m_rSceneNode->m_appliedRadialTransformRatio != 0.0f ||
			m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
		{
			return false;
		}
	}

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill))
	{
		return false;
	}

	if (!m_rSceneNode->GetField(EBuildingBlocksStringField::SvgPath).empty())
	{
		return false;
	}

	const float chamferScale = 0.38268343f;
	const float edgeTolerance = 0.01f;

	const float tlChamferX = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer) ? (chamferScale * rBorder.m_TW) : 0.0f;
	const float tlMarginX = std::max(rBorder.m_LW, rBorder.m_TlOuterRadiusX) + tlChamferX;

	const float trChamferX = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer) ? (chamferScale * rBorder.m_TW) : 0.0f;
	const float trMarginX = std::max(rBorder.m_RW, rBorder.m_TrOuterRadiusX) + trChamferX;

	const float brChamferX = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer) ? (chamferScale * rBorder.m_BW) : 0.0f;
	const float brMarginX = std::max(rBorder.m_RW, rBorder.m_BrOuterRadiusX) + brChamferX;

	const float tlChamferY = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer) ? (chamferScale * rBorder.m_LW) : 0.0f;
	const float tlMarginY = std::max(rBorder.m_TW, rBorder.m_TlOuterRadiusY) + tlChamferY;

	const float trChamferY = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer) ? (chamferScale * rBorder.m_RW) : 0.0f;
	const float trMarginY = std::max(rBorder.m_TW, rBorder.m_TrOuterRadiusY) + trChamferY;

	const float brChamferY = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer) ? (chamferScale * rBorder.m_RW) : 0.0f;
	const float brMarginY = std::max(rBorder.m_BW, rBorder.m_BrOuterRadiusY) + brChamferY;

	const float blChamferX = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer) ? (chamferScale * rBorder.m_BW) : 0.0f;
	const float blMarginX = std::max(rBorder.m_LW, rBorder.m_BlOuterRadiusX) + blChamferX;

	const float blChamferY = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer) ? (chamferScale * rBorder.m_LW) : 0.0f;
	const float blMarginY = std::max(rBorder.m_BW, rBorder.m_BlOuterRadiusY) + blChamferY;

	Matrix33_tpl<float> translateXY(IDENTITY);
	Matrix33_tpl<float> translateX(IDENTITY);
	Matrix33_tpl<float> translateY(IDENTITY);

	const bool widthChanged = (newSize.x != oldSize.x);
	const bool heightChanged = (newSize.y != oldSize.y);

	if (widthChanged)
	{
		const float minTopW = tlMarginX + trMarginX + edgeTolerance;
		const float minBottomW = blMarginX + brMarginX + edgeTolerance;
		if (newSize.x < minTopW || newSize.x < minBottomW || oldSize.x < minTopW || oldSize.x < minBottomW)
		{
			return false;
		}
		const float deltaW = newSize.x - oldSize.x;
		translateXY.m02 = deltaW;
		translateX.m02 = deltaW;
	}

	if (heightChanged)
	{
		const float minLeftH = tlMarginY + blMarginY + edgeTolerance;
		const float minRightH = trMarginY + brMarginY + edgeTolerance;
		if (newSize.y < minLeftH || newSize.y < minRightH || oldSize.y < minLeftH || oldSize.y < minRightH)
		{
			return false;
		}
		const float deltaH = newSize.y - oldSize.y;
		translateXY.m12 = deltaH;
		translateY.m12 = deltaH;
	}

	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> flatCommands;
	m_baseDrawCommands.AppendSelfToFlatList(flatCommands, true, false);

	Vec2_tpl<float> pt;
	for (IDrawCommand* const pCmd : flatCommands)
	{
		if (pCmd == nullptr || !pCmd->IsPointCommand())
		{
			continue;
		}

		pt = pCmd->GetEndPoint();

		const bool inRightHalf = widthChanged && (pt.x > oldSize.x - trMarginX - edgeTolerance || pt.x > oldSize.x - brMarginX - edgeTolerance);
		const bool inBottomHalf = heightChanged && (pt.y > oldSize.y - brMarginY - edgeTolerance || pt.y > oldSize.y - blMarginY - edgeTolerance);

		if (inRightHalf && inBottomHalf)
		{
			pCmd->ApplyMatrixTransform(translateXY);
		}
		else if (inRightHalf)
		{
			pCmd->ApplyMatrixTransform(translateX);
		}
		else if (inBottomHalf)
		{
			pCmd->ApplyMatrixTransform(translateY);
		}
	}

	return true;
}

void CBuildingBlocks_Base2DRenderer::ApplyGlobalTransform(
	const std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& drawCommands,
	EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior,
	bool enableNineSliceRect,
	bool flipHorizontal,
	bool flipVertical,
	float nineSliceScale,
	float containPositionX,
	float containPositionY)
{
	const int scalingInt = static_cast<int>(scalingBehavior);
	const bool allowNineSliceHoriz = (scalingInt == EBuildingBlocks_SVGScalingBehavior::StretchX || scalingInt == EBuildingBlocks_SVGScalingBehavior::StretchXY);
	const bool allowNineSliceVert = (scalingInt == EBuildingBlocks_SVGScalingBehavior::StretchY || scalingInt == EBuildingBlocks_SVGScalingBehavior::StretchXY);

	const float nineSliceLeftNorm = m_rSceneNode->GetField(EBuildingBlocksNumberField::NineSliceLeft);
	const float nineSliceRightNorm = m_rSceneNode->GetField(EBuildingBlocksNumberField::NineSliceRight);
	const float nineSliceTopNorm = m_rSceneNode->GetField(EBuildingBlocksNumberField::NineSliceTop);
	const float nineSliceBottomNorm = m_rSceneNode->GetField(EBuildingBlocksNumberField::NineSliceBottom);

	const bool calculateNineSliceH = allowNineSliceHoriz && ((nineSliceLeftNorm + nineSliceRightNorm) < 1.0f);
	const bool calculateNineSliceV = allowNineSliceVert && ((nineSliceTopNorm + nineSliceBottomNorm) < 1.0f);
	const bool useNineSlice = enableNineSliceRect && (calculateNineSliceH || calculateNineSliceV);
	const bool useMirror = flipHorizontal || flipVertical;

	const float effectiveScale = useNineSlice ? nineSliceScale : 1.0f;

	const Vec3 contentSize = m_rSceneNode->GetContentSize();
	const Vec3 contentBoxOffset = m_rSceneNode->m_contentBoxOffset;

	const float leftSliceX = nineSliceLeftNorm * m_viewBoxDimensions.x;
	const float rightSliceX = nineSliceRightNorm * m_viewBoxDimensions.x;
	const float topSliceY = nineSliceTopNorm * m_viewBoxDimensions.y;
	const float bottomSliceY = nineSliceBottomNorm * m_viewBoxDimensions.y;

	Matrix33_tpl<float> mirrorTransform(IDENTITY);

	if (flipHorizontal)
	{
		mirrorTransform.m00 = -1.0f;
		mirrorTransform.m02 = (m_viewBoxDimensions.x * m_viewBoxScaler.m00) + (2.0f * contentBoxOffset.x);
		if (scalingInt == 1)
		{
			mirrorTransform.m02 += (contentSize.x - m_viewBoxDimensions.x);
		}
		else if (scalingInt == 0)
		{
			const float scaledWidth = m_viewBoxDimensions.x * m_viewBoxScaler.m00;
			if (scaledWidth < contentSize.x && containPositionX > 0.0f)
			{
				mirrorTransform.m02 += (contentSize.x - scaledWidth) * containPositionX;
			}
		}
	}

	if (flipVertical)
	{
		mirrorTransform.m11 = -1.0f;
		mirrorTransform.m12 = (m_viewBoxDimensions.y * m_viewBoxScaler.m11) + (2.0f * contentBoxOffset.y);
		if (scalingInt == 1)
		{
			mirrorTransform.m12 += (contentSize.y - m_viewBoxDimensions.y);
		}
		else if (scalingInt == 0)
		{
			const float scaledHeight = m_viewBoxDimensions.y * m_viewBoxScaler.m11;
			if (scaledHeight < contentSize.y && containPositionY > 0.0f)
			{
				mirrorTransform.m12 += (contentSize.y - scaledHeight) * containPositionY;
			}
		}
	}

	Vec2_tpl<float> pt;
	for (IDrawCommand* const pCmd : drawCommands)
	{
		if (pCmd == nullptr || !pCmd->IsPointCommand())
		{
			continue;
		}

		Matrix33_tpl<float> scaler = m_viewBoxScaler;
		if (useNineSlice)
		{
			pt = pCmd->GetEndPoint();
			const float targetW = contentSize.x;
			const float targetH = contentSize.y;
			const float srcMiddleW = std::max(FLT_MIN, m_viewBoxDimensions.x - leftSliceX - rightSliceX);
			const float srcMiddleH = std::max(FLT_MIN, m_viewBoxDimensions.y - topSliceY - bottomSliceY);
			const float dstMiddleW = std::max(0.0f, targetW - (leftSliceX + rightSliceX) * effectiveScale);
			const float dstMiddleH = std::max(0.0f, targetH - (topSliceY + bottomSliceY) * effectiveScale);

			if (calculateNineSliceH || effectiveScale != 1.0f)
			{
				if (pt.x <= leftSliceX)
				{
					scaler.m00 = effectiveScale;
				}
				else if (pt.x >= m_viewBoxDimensions.x - rightSliceX)
				{
					scaler.m00 = effectiveScale;
					scaler.m02 += targetW - m_viewBoxDimensions.x * effectiveScale;
				}
				else
				{
					scaler.m00 = dstMiddleW / srcMiddleW;
					scaler.m02 += leftSliceX * (effectiveScale - scaler.m00);
				}
			}

			if (calculateNineSliceV || effectiveScale != 1.0f)
			{
				if (pt.y <= topSliceY)
				{
					scaler.m11 = effectiveScale;
				}
				else if (pt.y >= m_viewBoxDimensions.y - bottomSliceY)
				{
					scaler.m11 = effectiveScale;
					scaler.m12 += targetH - m_viewBoxDimensions.y * effectiveScale;
				}
				else
				{
					scaler.m11 = dstMiddleH / srcMiddleH;
					scaler.m12 += topSliceY * (effectiveScale - scaler.m11);
				}
			}
		}

		if (Matrix33IsNotIdentity(scaler))
		{
			pCmd->ApplyMatrixTransform(scaler);
		}
		if (useMirror)
		{
			pCmd->ApplyMatrixTransform(mirrorTransform);
		}
	}
}
