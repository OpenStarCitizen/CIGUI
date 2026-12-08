#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/Policies/BuildingBlocks_OverflowPolicy.h"
#include "BuildingBlocks/BuildingBlocks_PreviewSceneService.h"
#include <CryMath/Cry_Math.h>
#include <CrySystem/DebugGUI/IDebugGUI.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <algorithm>
#include <cmath>
#include <limits>

void CBuildingBlocks_BasePrimitiveRenderer::DebugGUI_OnDraw(IDebugGUI& rDebugGUI)
{
	rDebugGUI.Text("Using Unique RenderSlot: %s", m_useUniqueSlot ? "true" : "false");
	rDebugGUI.Text("Slot: %i", m_slot);
}

void CBuildingBlocks_BasePrimitiveRenderer::Register()
{
	const CBuildingBlocks_SceneNode* pParent = m_rSceneNode->m_parentNode;
	while (pParent != nullptr)
	{
		if (const CBuildingBlocks_OverflowPolicy* const pOverflow = pParent->QueryPolicy<CBuildingBlocks_OverflowPolicy>())
		{
			const uint32 behavior = static_cast<uint32>(pOverflow->GetOverflowBehavior());
			if ((behavior - 2u) <= 1u)
			{
				m_pClippingParent = pParent;
				return;
			}
		}
		pParent = pParent->m_parentNode;
	}
}

bool CBuildingBlocks_BasePrimitiveRenderer::IsPrimVisible() const
{
	const float eps = std::numeric_limits<float>::epsilon();
	return m_rSceneNode->IsVisible() && (m_rSceneNode->m_cachedScale.GetLengthSquared() > eps);
}

SPrimitiveColorN<1> CBuildingBlocks_BasePrimitiveRenderer::MakeColorF1() const
{
	const ColorB sourceColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColor);
	const ColorB linearColor = BuildingBlocks_GammaToLinear(sourceColor);
	constexpr float kInv255 = 1.0f / 255.0f;
	float alpha = static_cast<float>(linearColor.a) * kInv255 * m_rSceneNode->GetAlpha();
	if (alpha > 0.0f)
	{
		alpha = std::max(alpha, kInv255);
	}

	SPrimitiveColorN<1> result;
	result.m_color = ColorF(
		static_cast<float>(linearColor.r) * kInv255,
		static_cast<float>(linearColor.g) * kInv255,
		static_cast<float>(linearColor.b) * kInv255,
		alpha);
	return result;
}

SPrimitiveColorN<4> CBuildingBlocks_BasePrimitiveRenderer::MakeColorF4() const
{
	const SPrimitiveColorN<1> baseColor = MakeColorF1();
	constexpr float kInv255 = 1.0f / 255.0f;

	const ColorB topLeftLinear = BuildingBlocks_GammaToLinear(
		m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColorTL));
	const ColorB topRightLinear = BuildingBlocks_GammaToLinear(
		m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColorTR));
	const ColorB bottomLeftLinear = BuildingBlocks_GammaToLinear(
		m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColorBL));
	const ColorB bottomRightLinear = BuildingBlocks_GammaToLinear(
		m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColorBR));

	SPrimitiveColorN<4> result;
	result.m_values[0] = ColorF(
		(static_cast<float>(topLeftLinear.r) * kInv255) * baseColor.m_color.r,
		(static_cast<float>(topLeftLinear.g) * kInv255) * baseColor.m_color.g,
		(static_cast<float>(topLeftLinear.b) * kInv255) * baseColor.m_color.b,
		(static_cast<float>(topLeftLinear.a) * kInv255) * baseColor.m_color.a);
	result.m_values[2] = ColorF(
		(static_cast<float>(topRightLinear.r) * kInv255) * baseColor.m_color.r,
		(static_cast<float>(topRightLinear.g) * kInv255) * baseColor.m_color.g,
		(static_cast<float>(topRightLinear.b) * kInv255) * baseColor.m_color.b,
		(static_cast<float>(topRightLinear.a) * kInv255) * baseColor.m_color.a);
	result.m_values[1] = ColorF(
		(static_cast<float>(bottomLeftLinear.r) * kInv255) * baseColor.m_color.r,
		(static_cast<float>(bottomLeftLinear.g) * kInv255) * baseColor.m_color.g,
		(static_cast<float>(bottomLeftLinear.b) * kInv255) * baseColor.m_color.b,
		(static_cast<float>(bottomLeftLinear.a) * kInv255) * baseColor.m_color.a);
	result.m_values[3] = ColorF(
		(static_cast<float>(bottomRightLinear.r) * kInv255) * baseColor.m_color.r,
		(static_cast<float>(bottomRightLinear.g) * kInv255) * baseColor.m_color.g,
		(static_cast<float>(bottomRightLinear.b) * kInv255) * baseColor.m_color.b,
		(static_cast<float>(bottomRightLinear.a) * kInv255) * baseColor.m_color.a);
	return result;
}

void CBuildingBlocks_BasePrimitiveRenderer::UpdateBox(SPrimitiveSegmentedBox& rPrim)
{
	const SPrimitiveColorN<1> col = MakeColorF1();
	const Vec3_tpl<float> size = m_rSceneNode->GetSize();
	const Matrix34_tpl<float> localMat = Matrix34_tpl<float>::Create(
		m_rSceneNode->m_cachedScale,
		m_rSceneNode->m_cachedRotation,
		m_rSceneNode->m_cachedTranslation);
	const Matrix34_tpl<float> matScene = Matrix34_tpl<float>(GetPreviewScene()->GetSceneTransform()) * localMat;

	if (m_rSceneNode->m_appliedRadialTransform != 0.0f
		|| m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
	{
		const EBuildingBlocks_CurvatureAxis::Enum curvatureAxis = m_rSceneNode->GetRootCurvatureAxisAsEnum();
		const CBuildingBlocks_SceneNode* pRadialSource = m_rSceneNode;
		if (pRadialSource->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f)
		{
			while (pRadialSource->m_parentNode != nullptr)
			{
				pRadialSource = pRadialSource->m_parentNode;
				if (pRadialSource->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
				{
					break;
				}
			}
		}

		const int64 radialSubdivisions = pRadialSource->GetField(EBuildingBlocksIntegerField::RadialPolyResolution);
		const float clampedRatio = std::min(1.0f, std::max(0.0f, m_rSceneNode->m_appliedRadialTransformRatio));
		const float segmentCountF = std::max(
			2.0f,
			std::ceil(static_cast<float>(static_cast<uint8>(radialSubdivisions)) * clampedRatio) + 1.0f);
		const float slantFactor = m_rSceneNode->GetRootConicSlantFactor();
		SetupCurvedBoxTransform(
			rPrim,
			matScene,
			size,
			curvatureAxis,
			static_cast<size_t>(segmentCountF),
			slantFactor);
	}
	else
	{
		rPrim.SetSimpleCube(matScene, size);
	}

	rPrim.m_bIncludeInGroundingEffects = m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects);
	const ColorB packedColor(
		static_cast<uint8>(col.m_color.r * 255.0f),
		static_cast<uint8>(col.m_color.g * 255.0f),
		static_cast<uint8>(col.m_color.b * 255.0f),
		static_cast<uint8>(col.m_color.a * 255.0f));
	rPrim.m_color = packedColor.pack_abgr8888();
}

void CBuildingBlocks_BasePrimitiveRenderer::UpdateQuad(SPrimitiveSegmentedQuad& rPrim)
{
	const Matrix34_tpl<float> localMat = Matrix34_tpl<float>::Create(
		m_rSceneNode->m_cachedScale,
		m_rSceneNode->m_cachedRotation,
		m_rSceneNode->m_cachedTranslation);
	Matrix34_tpl<float> matScene = Matrix34_tpl<float>(GetPreviewScene()->GetSceneTransform()) * localMat;
	Vec3_tpl<float> size = m_rSceneNode->m_calculatedSize;

	if (m_rSceneNode->m_appliedRadialTransform != 0.0f
		|| m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
	{
		const EBuildingBlocks_CurvatureAxis::Enum curvatureAxis = m_rSceneNode->GetRootCurvatureAxisAsEnum();
		const CBuildingBlocks_SceneNode* pRadialSource = m_rSceneNode;
		if (pRadialSource->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f)
		{
			while (pRadialSource->m_parentNode != nullptr)
			{
				pRadialSource = pRadialSource->m_parentNode;
				if (pRadialSource->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
				{
					break;
				}
			}
		}

		const int64 radialSubdivisions = pRadialSource->GetField(EBuildingBlocksIntegerField::RadialPolyResolution);
		const float clampedRatio = std::min(1.0f, std::max(0.0f, m_rSceneNode->m_appliedRadialTransformRatio));
		const float segmentCountF = std::max(
			2.0f,
			std::ceil(static_cast<float>(static_cast<uint8>(radialSubdivisions)) * clampedRatio) + 1.0f);
		const float slantFactor = m_rSceneNode->GetRootConicSlantFactor();
		SetupCurvedQuadTransform(
			rPrim,
			matScene,
			size,
			curvatureAxis,
			static_cast<size_t>(segmentCountF),
			slantFactor,
			0.0f,
			1.0f);
	}
	else
	{
		if (m_pClippingParent != nullptr)
		{
			Vec3_tpl<float> translationCorrection = m_rSceneNode->m_cachedTranslation;
			const Vec3_tpl<float> scale = m_rSceneNode->m_cachedScale;
			ClipQuadPrimitive(*m_pClippingParent, translationCorrection, scale, rPrim, size);
			if (translationCorrection.x != 0.0f || translationCorrection.y != 0.0f || translationCorrection.z != 0.0f)
			{
				matScene.SetTranslation(matScene.TransformPoint(translationCorrection));
			}
		}

		SetupSimpleQuadTransform(rPrim, matScene, size, 0.0f, 1.0f);
	}

	rPrim.SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
	rPrim.SetColor(MakeColorF4());
	rPrim.m_vUvStart.x = m_rSceneNode->GetField(EBuildingBlocksNumberField::UStart);
	rPrim.m_vUvStart.y = m_rSceneNode->GetField(EBuildingBlocksNumberField::VStart);
	rPrim.m_vUvSize = m_rSceneNode->GetUVSize();
}

void CBuildingBlocks_BasePrimitiveRenderer::ClipQuadPrimitive(
	const CBuildingBlocks_SceneNode& clippingParent,
	Vec3_tpl<float>& rINOUT_translation,
	const Vec3_tpl<float>& scale,
	SPrimitiveSegmentedQuad& rOUT_Prim,
	Vec3_tpl<float>& rOUT_size)
{
	const float eps = std::numeric_limits<float>::epsilon();
	if (std::abs(scale.x) <= eps || std::abs(scale.y) <= eps)
	{
		return;
	}

	float clippedWidth = rOUT_size.x;
	float clippedHeight = rOUT_size.y;
	float maxParentOffsetX = 0.0f;
	float maxParentOffsetY = 0.0f;

	const CBuildingBlocks_SceneNode* pNode = &clippingParent;
	while (pNode != nullptr)
	{
		if (const CBuildingBlocks_OverflowPolicy* const pOverflow = pNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>())
		{
			const uint32 behavior = static_cast<uint32>(pOverflow->GetOverflowBehavior());
			if ((behavior - 2u) <= 1u)
			{
				const Matrix34_tpl<float> nodeMat = Matrix34_tpl<float>::Create(
					pNode->m_cachedScale,
					pNode->m_cachedRotation,
					pNode->m_cachedTranslation);
				const Matrix34_tpl<float> invNodeMat = nodeMat.GetInverted();
				const Vec3_tpl<float> localPos = invNodeMat.TransformPoint(rINOUT_translation);
				clippedWidth = std::min(clippedWidth, pNode->m_calculatedSize.x - localPos.x);
				clippedHeight = std::min(clippedHeight, pNode->m_calculatedSize.y - localPos.y);
			}
		}

		maxParentOffsetX = std::max(maxParentOffsetX, pNode->m_cachedTranslation.x / pNode->m_cachedScale.x);
		maxParentOffsetY = std::max(maxParentOffsetY, pNode->m_cachedTranslation.y / pNode->m_cachedScale.y);
		pNode = pNode->m_parentNode;
	}

	rINOUT_translation.x = (rINOUT_translation.x / scale.x) - maxParentOffsetX;
	rINOUT_translation.y = (rINOUT_translation.y / scale.y) - maxParentOffsetY;
	rOUT_Prim.m_vUvStart.x = 0.0f;
	rOUT_Prim.m_vUvStart.y = 0.0f;
	rOUT_Prim.m_vUvSize.x = 1.0f;
	rOUT_Prim.m_vUvSize.y = 1.0f;
	rOUT_size.x = clippedWidth;
	rOUT_size.y = clippedHeight;
}

void CBuildingBlocks_BasePrimitiveRenderer::SetupSimpleQuadTransform(
	SPrimitiveSegmentedQuad& rPrim,
	const Matrix34_tpl<float>& rMat,
	const Vec3_tpl<float>& rSize,
	float zPosOffset,
	float sizeScalar)
{
	const Vec3_tpl<float> vSize = rSize * sizeScalar;
	const Vec3_tpl<float> localOffset(
		(rSize.x - vSize.x) * 0.5f,
		(rSize.y - vSize.y) * 0.5f,
		zPosOffset);
	Matrix34_tpl<float> offsetMat = rMat;
	offsetMat.SetTranslation(rMat.GetTranslation() + rMat.TransformVector(localOffset));
	rPrim.SetSimplePlane(offsetMat, vSize);
}

void CBuildingBlocks_BasePrimitiveRenderer::SetupCurvedQuadTransform(
	SPrimitiveSegmentedQuad& rPrim,
	const Matrix34_tpl<float>& rMat,
	const Vec3_tpl<float>& rSize,
	EBuildingBlocks_CurvatureAxis::Enum curvatureAxis,
	size_t vertexPairs,
	float conicSlantFactor,
	float radiusPosOffset,
	float sizeScalar)
{
	const Vec3_tpl<float> posOffset = m_rSceneNode->m_postTransformSizeOffset;
	const float appliedRadial = m_rSceneNode->m_appliedRadialTransform;
	const bool isRadialRoot = m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f;

	const float scaledW = rSize.x * sizeScalar;
	const float scaledH = rSize.y * sizeScalar;
	const float startX = (rSize.x - scaledW) * 0.5f;
	const float endX = rSize.x - startX;
	const float startY = (rSize.y - scaledH) * 0.5f;
	const float endY = rSize.y - startY;

	rPrim.ClearVertices();
	rPrim.ReserveVertices(2u * vertexPairs);
	rPrim.SetFlag(0x40u, curvatureAxis != EBuildingBlocks_CurvatureAxis::Y);

	float slantCos = 0.0f;
	float slantSin = 0.0f;
	if (conicSlantFactor != 0.0f)
	{
		const float angleRad = std::abs(conicSlantFactor) * gf_PI * 0.5f;
		slantSin = std::sin(angleRad);
		slantCos = std::cos(angleRad);
	}

	const float signAppliedRadial = (appliedRadial > 0.0f) ? 1.0f : -1.0f;
	const float signConicSlant = (conicSlantFactor > 0.0f) ? 1.0f : -1.0f;
	const bool reverseCurvature = curvatureAxis == EBuildingBlocks_CurvatureAxis::X;

	for (size_t i = 0; i < vertexPairs; ++i)
	{
		const float t = (vertexPairs > 1u)
			? static_cast<float>(i) / static_cast<float>(vertexPairs - 1u)
			: 0.0f;

		Vec3_tpl<float> v0(0.0f, 0.0f, 0.0f);
		Vec3_tpl<float> v1(0.0f, 0.0f, 0.0f);
		if (reverseCurvature)
		{
			const float y = startY + (endY - startY) * t;
			v0 = Vec3_tpl<float>(startX, y, 0.0f);
			v1 = Vec3_tpl<float>(endX, y, 0.0f);
		}
		else
		{
			const float x = startX + (endX - startX) * t;
			v0 = Vec3_tpl<float>(x, startY, 0.0f);
			v1 = Vec3_tpl<float>(x, endY, 0.0f);
		}

		float v0RadiusOffset = radiusPosOffset;
		float v1RadiusOffset = radiusPosOffset;

		if (conicSlantFactor != 0.0f)
		{
			const float span = reverseCurvature ? endX : endY;
			const float slantDepth = span * slantSin;
			const float slantInset = span * (1.0f - slantCos);

			if (reverseCurvature)
			{
				const float signedInset = slantInset * signAppliedRadial;
				v0.x += (conicSlantFactor > 0.0f) ? 0.0f : slantDepth;
				v1.x += (conicSlantFactor > 0.0f) ? -slantDepth : 0.0f;
				v0RadiusOffset += (conicSlantFactor > 0.0f) ? 0.0f : signedInset * signConicSlant;
				v1RadiusOffset += (conicSlantFactor > 0.0f) ? signedInset * signConicSlant : 0.0f;
			}
			else
			{
				const float signedInset = slantInset * signAppliedRadial;
				v0.y += (conicSlantFactor > 0.0f) ? 0.0f : slantDepth;
				v1.y += (conicSlantFactor > 0.0f) ? -slantDepth : 0.0f;
				v0RadiusOffset += (conicSlantFactor > 0.0f) ? 0.0f : signedInset * signConicSlant;
				v1RadiusOffset += (conicSlantFactor > 0.0f) ? signedInset * signConicSlant : 0.0f;
			}
		}

		if (isRadialRoot)
		{
			v0 += posOffset;
			v1 += posOffset;
		}

		m_rSceneNode->LinearToRadial(v0, false, v0RadiusOffset);
		m_rSceneNode->LinearToRadial(v1, false, v1RadiusOffset);
		rPrim.AddSegmentVertexPair(rMat, v0, v1);
	}
}

void CBuildingBlocks_BasePrimitiveRenderer::SetupCurvedBoxTransform(
	SPrimitiveSegmentedBox& rPrim,
	const Matrix34_tpl<float>& rMat,
	const Vec3_tpl<float>& rSize,
	EBuildingBlocks_CurvatureAxis::Enum curvatureAxis,
	size_t vertexQuartets,
	float conicSlantFactor)
{
	const Vec3_tpl<float> posOffset = m_rSceneNode->m_postTransformSizeOffset;
	const float appliedRadial = m_rSceneNode->m_appliedRadialTransform;
	const bool isRadialRoot = m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f;

	rPrim.ClearVertices();
	rPrim.ReserveVertices(4u * vertexQuartets);
	rPrim.m_bCurvedNormals = (curvatureAxis != EBuildingBlocks_CurvatureAxis::Y);

	float slantCos = 0.0f;
	float slantSin = 0.0f;
	if (conicSlantFactor != 0.0f)
	{
		const float angleRad = std::abs(conicSlantFactor) * gf_PI * 0.5f;
		slantSin = std::sin(angleRad);
		slantCos = std::cos(angleRad);
	}

	const float signAppliedRadial = (appliedRadial > 0.0f) ? 1.0f : -1.0f;
	const float signConicSlant = (conicSlantFactor > 0.0f) ? 1.0f : -1.0f;
	const bool reverseCurvature = curvatureAxis == EBuildingBlocks_CurvatureAxis::X;

	for (size_t i = 0; i < vertexQuartets; ++i)
	{
		const float t = (vertexQuartets > 1u)
			? static_cast<float>(i) / static_cast<float>(vertexQuartets - 1u)
			: 0.0f;

		Vec3_tpl<float> v0(0.0f, 0.0f, 0.0f);
		Vec3_tpl<float> v1(0.0f, 0.0f, rSize.z);
		Vec3_tpl<float> v2(0.0f, 0.0f, 0.0f);
		Vec3_tpl<float> v3(0.0f, 0.0f, rSize.z);

		if (reverseCurvature)
		{
			const float y = rSize.y * t;
			v0.x = 0.0f;
			v0.y = y;
			v1.x = 0.0f;
			v1.y = y;
			v2.x = rSize.x;
			v2.y = y;
			v3.x = rSize.x;
			v3.y = y;
		}
		else
		{
			const float x = rSize.x * t;
			v0.x = x;
			v0.y = 0.0f;
			v1.x = x;
			v1.y = 0.0f;
			v2.x = x;
			v2.y = rSize.y;
			v3.x = x;
			v3.y = rSize.y;
		}

		float v0RadiusOffset = 0.0f;
		float v1RadiusOffset = 0.0f;
		float v2RadiusOffset = 0.0f;
		float v3RadiusOffset = 0.0f;

		if (conicSlantFactor != 0.0f)
		{
			const float span = reverseCurvature ? rSize.x : rSize.y;
			const float slantDepth = span * slantSin;
			const float slantInset = span * (1.0f - slantCos);
			const float signedInset = slantInset * signAppliedRadial * signConicSlant;

			if (reverseCurvature)
			{
				v0.x += (conicSlantFactor > 0.0f) ? 0.0f : slantDepth;
				v1.x += (conicSlantFactor > 0.0f) ? 0.0f : slantDepth;
				v2.x += (conicSlantFactor > 0.0f) ? -slantDepth : 0.0f;
				v3.x += (conicSlantFactor > 0.0f) ? -slantDepth : 0.0f;
				v0RadiusOffset += (conicSlantFactor > 0.0f) ? 0.0f : signedInset;
				v1RadiusOffset += (conicSlantFactor > 0.0f) ? 0.0f : signedInset;
				v2RadiusOffset += (conicSlantFactor > 0.0f) ? signedInset : 0.0f;
				v3RadiusOffset += (conicSlantFactor > 0.0f) ? signedInset : 0.0f;
			}
			else
			{
				v0.y += (conicSlantFactor > 0.0f) ? 0.0f : slantDepth;
				v1.y += (conicSlantFactor > 0.0f) ? 0.0f : slantDepth;
				v2.y += (conicSlantFactor > 0.0f) ? -slantDepth : 0.0f;
				v3.y += (conicSlantFactor > 0.0f) ? -slantDepth : 0.0f;
				v0RadiusOffset += (conicSlantFactor > 0.0f) ? 0.0f : signedInset;
				v1RadiusOffset += (conicSlantFactor > 0.0f) ? 0.0f : signedInset;
				v2RadiusOffset += (conicSlantFactor > 0.0f) ? signedInset : 0.0f;
				v3RadiusOffset += (conicSlantFactor > 0.0f) ? signedInset : 0.0f;
			}
		}

		if (isRadialRoot)
		{
			v0 += posOffset;
			v1 += posOffset;
			v2 += posOffset;
			v3 += posOffset;
		}

		m_rSceneNode->LinearToRadial(v0, false, v0RadiusOffset);
		m_rSceneNode->LinearToRadial(v1, false, v1RadiusOffset);
		m_rSceneNode->LinearToRadial(v2, false, v2RadiusOffset);
		m_rSceneNode->LinearToRadial(v3, false, v3RadiusOffset);
		rPrim.AddSegmentVertexQuartet(rMat, v0, v1, v2, v3);
	}
}

const char* CBuildingBlocks_BasePrimitiveRenderer::GetMaterialPath() const
{
	const CryStringT<char>& materialPath = m_rSceneNode->GetField(
		static_cast<EBuildingBlocksStringField::Enum>(0x2Au));
	if (materialPath.empty())
	{
		return m_rPrimitiveService->GetDefaultMaterialName();
	}
	return materialPath.c_str();
}

void CBuildingBlocks_BasePrimitiveRenderer::UpdatePrimitiveEffect()
{
	m_rPrimitiveService->SetSlotInterference(
		m_slot,
		m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(0x65u)));
}

void CBuildingBlocks_BasePrimitiveRenderer::Update()
{
	if (m_rSceneNode->IsDirty(0x20000ull))
	{
		OnRefreshUVs();
	}

	bool shouldReactivate = m_rSceneNode->IsDirty(0x4000ull);
	if (m_rSceneNode->IsDirty(0x80ull))
	{
		const bool useUniqueSlot = !m_rSceneNode->GetField(EBuildingBlocksBooleanField::PrimitiveIsGrouped);
		if (useUniqueSlot != m_useUniqueSlot)
		{
			m_useUniqueSlot = useUniqueSlot;
			shouldReactivate = true;
		}
	}

	if (shouldReactivate)
	{
		OnDeactivate();
		OnActivate();
	}

	OnUpdate();

	if (m_rSceneNode->IsDirty(0x40000ull))
	{
		UpdatePrimitiveEffect();
	}
}
