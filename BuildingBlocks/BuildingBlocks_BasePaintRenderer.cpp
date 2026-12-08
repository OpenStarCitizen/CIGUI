#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"

#include "BuildingBlocks/Policies/BuildingBlocks_BorderPolicy.h"
#include "BuildingBlocks/BuildingBlocks_CustomShapePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/Policies/BuildingBlocks_OverflowPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SVGFillPolicy.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/DataCoreString.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ICryPak.h>
#include <CrySystem/IDebugGUI.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace
{
	int CircleLineIntersection(
		float radius,
		Vec2_tpl<float> centre,
		Vec2_tpl<float> lineStart,
		Vec2_tpl<float> lineEnd,
		std::array<Vec2_tpl<float>, 2>& points)
	{
		const float slope = (lineEnd.y - lineStart.y) / (lineEnd.x - lineStart.x);
		const float intercept = lineStart.y - slope * lineStart.x;

		const float a = slope * slope + 1.0f;
		const float b = 2.0f * (slope * intercept - slope * centre.y - centre.x);
		const float c = centre.y * centre.y - radius * radius + centre.x * centre.x - 2.0f * centre.y * intercept + intercept * intercept;
		const float discriminant = b * b - 4.0f * a * c;
		if (discriminant < 0.0f)
		{
			return 0;
		}

		const float sqrtDisc = std::sqrt(discriminant);
		const float x0 = (sqrtDisc - b) / (2.0f * a);
		const float x1 = (-b - sqrtDisc) / (2.0f * a);

		points[0].x = x0;
		points[0].y = x0 * slope + intercept;
		points[1].x = x1;
		points[1].y = x1 * slope + intercept;
		return 2;
	}
}

CBuildingBlocks_BasePaintRenderer::CBuildingBlocks_BasePaintRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPaintRenderNode& rPaintService)
	: CBuildingBlocks_BaseRenderer(rSceneNode)
	, m_rSceneNode(&rSceneNode)
	, m_rPaintService(&rPaintService)
	, m_objectOrderKey(0xFFu, -1)
	, m_subObjectOrderKey(0xFFu, -1)
	, m_currentPoint(ZERO)
	, m_sortingLayerValue(-1.0f)
{
	if ((m_rSceneNode->GetSupportedRenderers() & 0xCu) != 0)
	{
		const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
		const bool hasOverflowClip = pOverflowPolicy != nullptr
			&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;
		if (m_rSceneNode->m_rDef->GetWidgetType() == eWT_Canvas || hasOverflowClip)
		{
			m_pSceneOrderingProfile = std::make_unique<CBuildingBlocks_SceneOrderingProfile>();
		}
	}

	const float strokeExtent = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeExtent);
	m_strokeExtendOnInit = (strokeExtent >= 0.0f && strokeExtent <= 1.0f);
}

void CBuildingBlocks_BasePaintRenderer::PrepareUpdate()
{
	if (m_pSVGHandler != nullptr)
	{
		m_pSVGHandler->PrepareUpdate();
	}
}

void CBuildingBlocks_BasePaintRenderer::Update()
{
	const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
	if (m_rSceneNode->IsDirty(0x604uLL) && CalculateClippingData(pBorderPolicy))
	{
		if (m_rSceneNode->IsVisible())
		{
			m_rSceneNode->EnableUpdatePhase(Update);
			m_rSceneNode->EnableUpdatePhase(Prepare);
		}
		m_rSceneNode->SetDirty(0x40uLL);
	}

	OnActivate();
	OnUpdate();
}

bool CBuildingBlocks_BasePaintRenderer::CalculateClippingData(const CBuildingBlocks_BorderPolicy* pBorderPolicy)
{
	const Vec3 contentSize = m_rSceneNode->GetSize();
	CBuildingBlocks_SceneNode* pClipAncestor = nullptr;

	if (m_rSceneNode->m_parentNode != nullptr
		&& m_rSceneNode->m_parentNode->m_rDef->GetWidgetType() != eWT_CardTexture
		&& m_rSceneNode->m_parentNode->m_rDef->GetWidgetType() != eWT_Window)
	{
		for (CBuildingBlocks_SceneNode* pNode = m_rSceneNode->m_parentNode; pNode != nullptr; pNode = pNode->m_parentNode)
		{
			const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = pNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
			if (pOverflowPolicy != nullptr
				&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u)
			{
				pClipAncestor = pNode;
				break;
			}
			const EBuildingBlocks_WidgetType widgetType = pNode->m_rDef->GetWidgetType();
			if (widgetType == eWT_CardTexture || widgetType == eWT_Window)
			{
				pClipAncestor = pNode;
				break;
			}
		}
	}

	if (pClipAncestor == nullptr
		|| pClipAncestor->m_rDef->GetWidgetType() == eWT_CardTexture
		|| pClipAncestor->m_rDef->GetWidgetType() == eWT_Window)
	{
		const bool changed = (m_clippingData.clipRect.x != 0.0f)
			|| (m_clippingData.clipRect.y != 0.0f)
			|| (m_clippingData.clipRect.z != contentSize.x)
			|| (m_clippingData.clipRect.w != contentSize.y);

		m_clippingData.offset = ZERO;
		m_clippingData.clipOffset = ZERO;
		m_clippingData.tlClipped = false;
		m_clippingData.trClipped = false;
		m_clippingData.blClipped = false;
		m_clippingData.brClipped = false;
		m_clippingData.clipRect = Vec4(0.0f, 0.0f, contentSize.x, contentSize.y);
		return changed;
	}

	const Quat_tpl<float> nodeWorldRot = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::World);
	const Matrix33_tpl<float> nodeRotMat(nodeWorldRot);
	const Vec3 pivotOffset(
		m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotX) * contentSize.x,
		m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotY) * contentSize.y,
		m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotZ));

	const Vec3 corner0 = nodeRotMat * (Vec3(0.0f, 0.0f, 0.0f) - pivotOffset) + pivotOffset;
	const Vec3 corner1 = nodeRotMat * (Vec3(contentSize.x, 0.0f, 0.0f) - pivotOffset) + pivotOffset;
	const Vec3 corner2 = nodeRotMat * (Vec3(0.0f, contentSize.y, 0.0f) - pivotOffset) + pivotOffset;
	const Vec3 corner3 = nodeRotMat * (Vec3(contentSize.x, contentSize.y, 0.0f) - pivotOffset) + pivotOffset;

	const float boxMinX = std::min(std::min(corner0.x, corner1.x), std::min(corner2.x, corner3.x));
	const float boxMinY = std::min(std::min(corner0.y, corner1.y), std::min(corner2.y, corner3.y));
	const float boxMinZ = std::min(std::min(corner0.z, corner1.z), std::min(corner2.z, corner3.z));
	const float boxMaxX = std::max(std::max(corner0.x, corner1.x), std::max(corner2.x, corner3.x));
	const float boxMaxY = std::max(std::max(corner0.y, corner1.y), std::max(corner2.y, corner3.y));
	const float boxMaxZ = std::max(std::max(corner0.z, corner1.z), std::max(corner2.z, corner3.z));

	const Vec3 boxSize(boxMaxX - boxMinX, boxMaxY - boxMinY, boxMaxZ - boxMinZ);
	const Vec3 boxOffset(boxMinX, boxMinY, boxMinZ);
	const Matrix33_tpl<float> clipAncestorRot(pClipAncestor->m_cachedRotation);
	m_clippingData.offset = boxOffset + clipAncestorRot * boxOffset;
	m_clippingData.clipOffset = Vec3(
		(boxSize.x - contentSize.x) * 0.5f,
		(boxSize.y - contentSize.y) * 0.5f,
		(boxSize.z - contentSize.z) * 0.5f);

	Vec3 clippedTopLeft = m_rSceneNode->m_cachedTranslation + m_clippingData.offset;
	float clipMinX = 0.0f;
	float clipMinY = 0.0f;
	float clipMaxX = boxSize.x;
	float clipMaxY = boxSize.y;

	for (CBuildingBlocks_SceneNode* pAncestor = pClipAncestor; pAncestor != nullptr; pAncestor = pAncestor->m_parentNode)
	{
		const EBuildingBlocks_WidgetType ancestorType = pAncestor->m_rDef->GetWidgetType();
		if (ancestorType == eWT_CardTexture || ancestorType == eWT_Window)
		{
			break;
		}

		const CBuildingBlocks_OverflowPolicy* const pAncestorOverflow = pAncestor->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
		if (pAncestorOverflow != nullptr
			&& (static_cast<uint32>(pAncestorOverflow->GetOverflowBehavior()) - 2u) <= 1u)
		{
			const Matrix34_tpl<float> matAncestor = Matrix34_tpl<float>::Create(
				pAncestor->m_cachedScale,
				pAncestor->m_cachedRotation,
				pAncestor->m_cachedTranslation);
			const Matrix34_tpl<float> invMatAncestor = matAncestor.GetInverted();
			const Vec3 localPos = invMatAncestor.TransformPoint(clippedTopLeft);

			float ancestorMaxX = pAncestor->GetSize().x;
			float ancestorMaxY = pAncestor->GetSize().y;
			float borderLeft = 0.0f;
			float borderTop = 0.0f;
			if (const CBuildingBlocks_BorderPolicy* const pAncestorBorder = pAncestor->QueryPolicy<CBuildingBlocks_BorderPolicy>())
			{
				const SBuildingBlocks_CalculatedBorderData& rAncestorBorderData = pAncestorBorder->GetCalculatedBorderData();
				borderLeft = rAncestorBorderData.m_TW;
				borderTop = rAncestorBorderData.m_LW;
				ancestorMaxX -= rAncestorBorderData.m_RW;
				ancestorMaxY -= rAncestorBorderData.m_BW;
			}

			clipMinX = std::max(clipMinX, pAncestor->m_cachedTranslation.x);
			clipMinY = std::max(clipMinY, pAncestor->m_cachedTranslation.y);
			clipMaxX = std::min(clipMaxX, ancestorMaxX - localPos.x);
			clipMaxY = std::min(clipMaxY, ancestorMaxY - localPos.y);
			(void)borderLeft;
			(void)borderTop;
		}
	}

	Vec4 newClipRect(0.0f, 0.0f, contentSize.x, contentSize.y);
	if (clipMaxX > clipMinX && clipMaxY > clipMinY)
	{
		const Vec3 scaleRatio(
			m_rSceneNode->m_cachedScale.x / std::max(pClipAncestor->m_cachedScale.x, 1e-6f),
			m_rSceneNode->m_cachedScale.y / std::max(pClipAncestor->m_cachedScale.y, 1e-6f),
			m_rSceneNode->m_cachedScale.z / std::max(pClipAncestor->m_cachedScale.z, 1e-6f));
		const Vec3 clipDelta = nodeRotMat.GetInverted() * Vec3(
			(clippedTopLeft.x - clipMinX) / scaleRatio.x,
			(clippedTopLeft.y - clipMinY) / scaleRatio.y,
			clippedTopLeft.z);
		(void)clipDelta;
		newClipRect.x = std::max(0.0f, clipMinX);
		newClipRect.y = std::max(0.0f, clipMinY);
		newClipRect.z = std::min(contentSize.x, clipMaxX);
		newClipRect.w = std::min(contentSize.y, clipMaxY);
	}
	else
	{
		newClipRect = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
	}

	const bool changed = (newClipRect.x != m_clippingData.clipRect.x)
		|| (newClipRect.y != m_clippingData.clipRect.y)
		|| (newClipRect.z != m_clippingData.clipRect.z)
		|| (newClipRect.w != m_clippingData.clipRect.w);

	if (changed)
	{
		if (pBorderPolicy != nullptr)
		{
			pBorderPolicy->GetCalculatedBorderData();
		}
		m_clippingData.clipRect = newClipRect;
		m_clippingData.tlClipped = (newClipRect.x > 0.0f) || (newClipRect.y > 0.0f);
		m_clippingData.trClipped = (newClipRect.z < contentSize.x) || (newClipRect.y > 0.0f);
		m_clippingData.blClipped = (newClipRect.x > 0.0f) || (newClipRect.w < contentSize.y);
		m_clippingData.brClipped = (newClipRect.z < contentSize.x) || (newClipRect.w < contentSize.y);
		return true;
	}

	return false;
}

void CBuildingBlocks_BasePaintRenderer::SetObjectDirty()
{
	if (m_rSceneNode->IsVisible())
	{
		m_rSceneNode->EnableUpdatePhase(Update);
		m_rSceneNode->EnableUpdatePhase(Prepare);
	}
	m_rSceneNode->SetDirty(0x45uLL);
}

void CBuildingBlocks_BasePaintRenderer::OnUpdate()
{
	const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
	const SBuildingBlocks_CalculatedBorderData& rBorder = pBorderPolicy != nullptr
		? pBorderPolicy->GetCalculatedBorderData()
		: SBuildingBlocks_CalculatedBorderData::Zero;

	const bool redrawFillOrBorder = m_rSceneNode->IsDirty(0x3C0uLL)
		&& (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBackground)
			|| m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill)
			|| rBorder.m_TW > 0.0f
			|| rBorder.m_LW > 0.0f
			|| rBorder.m_RW > 0.0f
			|| rBorder.m_BW > 0.0f);

	const bool transformDirty = m_rSceneNode->IsDirty(4uLL);
	const bool alphaDirty = m_rSceneNode->IsDirty(1uLL);

	if (transformDirty)
	{
		SetTransformCommand(m_backgroundFillHandle);
	}

	if (alphaDirty)
	{
		AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
	}

	if (transformDirty || alphaDirty)
	{
		AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintSetVisibleCommand(ShouldRedraw()));
	}

	if (redrawFillOrBorder)
	{
		m_currentCurveCount = 0u;
		m_fillSegmentCount = 0u;
		AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintBeginDrawCommand());

		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBackground))
		{
			const ColorB linearColor = BuildingBlocks_GammaToLinear(
				m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColor));
			AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintSetFillColorCommand(linearColor));
			BuildOuterBorderPath(rBorder);
		}

		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill))
		{
			BuildSegmentDrawCommands(rBorder);
		}

		if (rBorder.m_TW > 0.0f || rBorder.m_RW > 0.0f || rBorder.m_BW > 0.0f || rBorder.m_LW > 0.0f)
		{
			BuildSegmentedBorder(rBorder);
		}

		if (m_fillSegmentCount != 0u)
		{
			AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintEndDrawCommand(m_clippingData));
		}
	}

	if (m_pSVGHandler != nullptr)
	{
		m_pSVGHandler->Update();
	}
}

void CBuildingBlocks_BasePaintRenderer::OnActivate()
{
	if (!m_objectOrderKey.IsValid())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_objectOrderKey.IsValid();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BasePaintRenderer.cpp:416;[BuildingBlocks] %s : Invalid object order key for '%s'",
			"CBuildingBlocks_BasePaintRenderer::OnActivate",
			m_rSceneNode->m_rDef->m_name.c_str());
	}

	const bool hasFillOrSegmented = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBackground)
		|| m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill);

	bool singleOpaqueFill = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBackground)
		&& !m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedFill);

	const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
	if (pBorderPolicy != nullptr)
	{
		const SBuildingBlocks_CalculatedBorderData& rBorder = pBorderPolicy->GetCalculatedBorderData();
		const Vec4 borderWidths = pBorderPolicy->GetBorderWidths();
		const bool hasNonZeroWidths = borderWidths.x != 0.0f || borderWidths.y != 0.0f || borderWidths.z != 0.0f || borderWidths.w != 0.0f;
		const bool hasRadii = rBorder.m_BlOuterRadiusX > 0.0f
			|| rBorder.m_BrOuterRadiusX > 0.0f
			|| rBorder.m_TlOuterRadiusX > 0.0f
			|| rBorder.m_TrOuterRadiusX > 0.0f
			|| rBorder.m_BlOuterRadiusY > 0.0f
			|| rBorder.m_BrOuterRadiusY > 0.0f
			|| rBorder.m_TlOuterRadiusY > 0.0f
			|| rBorder.m_TrOuterRadiusY > 0.0f;
		if (hasNonZeroWidths || hasRadii)
		{
			singleOpaqueFill = false;
		}
	}

	const bool handleValid = m_rPaintService->IsHandleValid(m_backgroundFillHandle);
	if (hasFillOrSegmented)
	{
		if (!handleValid)
		{
			CalculateClippingData(pBorderPolicy);
			CryStackStringT<char, 512> name(GetBaseObjectName().c_str());
			name.append("_Base");

			const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
			if (m_pPreviewScene == nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
			}

			const SPaintObjectCreationParams params(
				name.c_str(),
				&m_objectOrderKey,
				m_pPreviewScene,
				m_sortingLayerValue,
				sortViaPivot,
				!singleOpaqueFill,
				-1,
				0u);
			m_rPaintService->CreateFillObject(m_backgroundFillHandle, params);
			SetObjectDirty();
		}
	}
	else if (handleValid)
	{
		m_rPaintService->DestroyObject(m_backgroundFillHandle);
	}

	if (m_rSceneNode->QueryPolicy<CBuildingBlocks_SvgFillPolicy>() != nullptr)
	{
		OnActivateSVG();
	}
	else
	{
		m_pSVGHandler.reset();
	}
}

CryStringT<char> CBuildingBlocks_BasePaintRenderer::GetBaseObjectName() const
{
	CryStackStringT<char, 512> nameCopy;
	if (const char* const pAssetName = m_rSceneNode->Development_GetAssetName())
	{
		nameCopy.assign(pAssetName);
	}
	nameCopy.append("_");
	if (const char* const pNodeName = m_rSceneNode->m_rDef->m_name.c_str())
	{
		nameCopy.append(pNodeName);
	}
	return CryStringT<char>(nameCopy.c_str());
}

void CBuildingBlocks_BasePaintRenderer::OnActivateSVG()
{
	CryStackStringT<char, 512> filePath(m_rSceneNode->GetField(EBuildingBlocksStringField::SvgFilePath).c_str());
	if (filePath.empty())
	{
		return;
	}

	if (m_svgFilePath.compareNoCase(filePath.c_str()) != 0)
	{
		m_pSVGHandler.reset();
		m_svgFilePath = filePath.c_str();
		filePath.insert(0, "./");
		m_svgFileExists = gEnv->pCryPak->IsFileExist(filePath.c_str(), ICryPak::eFileLocation_Any);
		filePath.replace(".svg", ".slug");
		m_slugFileExists = gEnv->pCryPak->IsFileExist(filePath.c_str(), ICryPak::eFileLocation_Any);
	}

	const float strokeExtent = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeExtent);
	const bool hasStrokeExtent = m_svgFileExists && strokeExtent >= 0.0f && strokeExtent <= 1.0f;
	const bool dynamicRadial = m_svgFileExists && m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableNineSliceRect);

	if (!m_strokeExtendOnInit && hasStrokeExtent)
	{
		m_alwaysDynamic = true;
	}

	if (m_svgFileExists && (m_alwaysDynamic || !m_slugFileExists || hasStrokeExtent || dynamicRadial))
	{
		if (m_pSVGHandler == nullptr || m_pSVGHandler->GetType() == IRenderPaintSVG::STATIC)
		{
			if (m_pPreviewScene == nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
			}

			std::unique_ptr<SRenderPaintDynamicSVG> pDynamicSVG = std::make_unique<SRenderPaintDynamicSVG>(
				*this,
				*m_rSceneNode,
				*m_rPaintService,
				*m_pPreviewScene,
				m_objectOrderKey,
				m_sortingLayerValue,
				m_clippingData);
			pDynamicSVG->LoadFile();
			m_pSVGHandler = std::move(pDynamicSVG);
		}
	}
	else if (m_slugFileExists)
	{
		if (m_pSVGHandler == nullptr || m_pSVGHandler->GetType() != IRenderPaintSVG::STATIC)
		{
			if (m_pPreviewScene == nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
			}

			m_pSVGHandler = std::make_unique<SRenderPaintStaticSVG>(
				*this,
				*m_rSceneNode,
				*m_rPaintService,
				*m_pPreviewScene,
				m_objectOrderKey,
				m_sortingLayerValue,
				m_clippingData);
		}
	}
	else
	{
		const char* const pAssetName = m_rSceneNode->Development_GetAssetName();
		cigHandleDataAssertDynamicMessageImpl(
			pAssetName,
			static_cast<EDevTeam>(34),
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BasePaintRenderer.cpp:531;Neither SVG or SLUG file exists under path '%s'",
			filePath.c_str());
	}
}

void CBuildingBlocks_BasePaintRenderer::OnDeactivate()
{
	m_rPaintService->DestroyObject(m_backgroundFillHandle);
	m_pSVGHandler.reset();
	m_svgFilePath.clear();
}

void CBuildingBlocks_BasePaintRenderer::DebugGUI_OnDraw(IDebugGUI& rDebugGUI)
{
	rDebugGUI.Text("Object Ordering    : %d %d", m_objectOrderKey.m_layer, m_objectOrderKey.m_depth);
	rDebugGUI.Text("SubObject Ordering : %d %d", m_subObjectOrderKey.m_layer, m_subObjectOrderKey.m_depth);

	const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
	const bool contentClipped = pOverflowPolicy != nullptr
		&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;
	const bool anyCornerClipped = m_clippingData.tlClipped
		|| m_clippingData.trClipped
		|| m_clippingData.blClipped
		|| m_clippingData.brClipped;

	const ColorF contentColor = contentClipped
		? ColorF(1.0f, 1.0f, 1.0f, 1.0f)
		: ColorF(0.502f, 0.502f, 0.502f, 1.0f);
	rDebugGUI.TextColored(contentColor, "%c : ContentClipped", contentClipped ? '1' : '0');

	const ColorF cornerColor = anyCornerClipped
		? ColorF(1.0f, 1.0f, 1.0f, 1.0f)
		: ColorF(0.502f, 0.502f, 0.502f, 1.0f);
	rDebugGUI.TextColored(
		cornerColor,
		"TL (%c) TR (%c) BL (%c) BR (%c)",
		m_clippingData.tlClipped ? '1' : '0',
		m_clippingData.trClipped ? '1' : '0',
		m_clippingData.blClipped ? '1' : '0',
		m_clippingData.brClipped ? '1' : '0');

	rDebugGUI.TextColored(
		cornerColor,
		"{ %.2f, %.2f, %.2f, %.2f } : Clipping Rect",
		m_clippingData.clipRect.x,
		m_clippingData.clipRect.y,
		m_clippingData.clipRect.z,
		m_clippingData.clipRect.w);
}

void CBuildingBlocks_BasePaintRenderer::Register()
{
	const uint8 layer = m_rSceneNode->m_rDef->m_layer;
	CBuildingBlocks_SceneNode* const pParentNode = m_rSceneNode->m_parentNode;

	if (pParentNode != nullptr)
	{
		if (IBuildingBlocks_SceneOrderingProfile* const pParentProfile = pParentNode->GetSceneOrderingProfile(true))
		{
			m_objectOrderKey = pParentProfile->InsertObject(layer);
			if (m_rSceneNode->HasSubObjectOrdering())
			{
				m_subObjectOrderKey = pParentProfile->InsertObject(layer);
			}
		}
	}
	else if (IBuildingBlocks_SceneOrderingProfile* const pServiceProfile = m_rPaintService->GetSceneOrderingProfile())
	{
		m_objectOrderKey = pServiceProfile->InsertObject(layer);
		if (m_rSceneNode->HasSubObjectOrdering())
		{
			m_subObjectOrderKey = pServiceProfile->InsertObject(layer);
		}
	}

	std::vector<uint32, TempAllocator<uint32>> layerList;
	m_rSceneNode->CreateSubLayerList(layerList);

	m_sortingLayerValue = 506879.97f;
	for (CBuildingBlocks_SceneNode* pAncestor = m_rSceneNode->m_parentNode; pAncestor != nullptr; pAncestor = pAncestor->m_parentNode)
	{
		m_sortingLayerValue -= 0.45f;
	}

	for (const uint32 subLayer : layerList)
	{
		m_sortingLayerValue -= static_cast<float>(subLayer) * 460.8f;
	}

	m_sortingLayerValue -= static_cast<float>(layer) * 460.8f;
	m_sortingLayerValue -= static_cast<float>(m_objectOrderKey.m_depth) * 0.45f;
	if (m_subObjectOrderKey.IsValid())
	{
		m_sortingLayerValue -= static_cast<float>(m_subObjectOrderKey.m_depth) * 0.2025f;
	}
}

void CBuildingBlocks_BasePaintRenderer::Unregister()
{
	IBuildingBlocks_SceneOrderingProfile* pProfile = nullptr;
	if (m_rSceneNode->m_parentNode != nullptr)
	{
		pProfile = m_rSceneNode->m_parentNode->GetSceneOrderingProfile(true);
	}
	if (pProfile == nullptr)
	{
		pProfile = m_rPaintService->GetSceneOrderingProfile();
	}

	if (pProfile != nullptr)
	{
		pProfile->RemoveObject(m_objectOrderKey);
		pProfile->RemoveObject(m_subObjectOrderKey);
	}

	m_sortingLayerValue = -1.0f;
	m_objectOrderKey = SBuildingBlocks_SceneOrderingProfileKey(0xFFu, -1);
	m_subObjectOrderKey = SBuildingBlocks_SceneOrderingProfileKey(0xFFu, -1);
}

void CBuildingBlocks_BasePaintRenderer::SetTransformCommand(const TPaintObjectHandle& rHandle)
{
	const IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment();
	Matrix34_tpl<float> previewSceneTransform(IDENTITY);
	if (const IBuildingBlocksPreviewScene* const pTargetScene = pEnv->GetPreviewSceneService()->GetPreviewScene(m_rSceneNode->GetTargetPreviewSceneUID()))
	{
		const QuatTS_tpl<double> sceneTM = pTargetScene->GetSceneTransform();
		previewSceneTransform = Matrix34_tpl<float>(sceneTM);
	}

	const Matrix34_tpl<float> sceneNodeTransform = Matrix34_tpl<float>::Create(
		m_rSceneNode->m_cachedScale,
		m_rSceneNode->m_cachedRotation,
		m_rSceneNode->m_cachedTranslation);
	const Quat_tpl<float> nodeRotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::World);
	const Vec3_tpl<float> nodeCentre = m_rSceneNode->GetSize() * 0.5f;

	AddPaintCommand(
		rHandle,
		SBuildingBlocks_PaintSetTransformCommand(
			previewSceneTransform,
			sceneNodeTransform,
			nodeRotation,
			nodeCentre));
}

void CBuildingBlocks_BasePaintRenderer::SetAlphaCommand(const TPaintObjectHandle& rHandle)
{
	AddPaintCommand(rHandle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
}

void CBuildingBlocks_BasePaintRenderer::BuildSegmentDrawCommands(const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	const Vec3 size = m_rSceneNode->GetSize();
	const float pivotX = m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotX);
	const float pivotY = m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotY);

	const Vec2_tpl<float> boundsTopLeft(0.0f, 0.0f);
	const Vec2_tpl<float> boundsBottomRight(size.x, size.y);

	const float segmentAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentAngle);
	const float adjustedAngle = (segmentAngle >= 90.0f) ? (segmentAngle - 180.0f) : segmentAngle;
	const float angleRad = DEG2RAD(-adjustedAngle);
	const float sinA = std::sin(angleRad);
	const float cosA = std::cos(angleRad);

	Matrix33_tpl<float> rotationMat;
	rotationMat.m00 = cosA;
	rotationMat.m01 = -sinA;
	rotationMat.m02 = 0.0f;
	rotationMat.m10 = sinA;
	rotationMat.m11 = cosA;
	rotationMat.m12 = 0.0f;
	rotationMat.m20 = 0.0f;
	rotationMat.m21 = 0.0f;
	rotationMat.m22 = 1.0f;

	const float xOffset = m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentXOffset);
	const EBuildingBlocks_SizeBehavior::Enum sizeBehavior = m_rSceneNode->GetSegmentSizeBehaviorAsEnum();
	const float segmentWidth = (sizeBehavior == 1)
		? (m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentSize) * size.x)
		: m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentSize);

	const EBuildingBlocks_SizeBehavior::Enum spacingBehavior = m_rSceneNode->GetSegmentSpacingBehaviorAsEnum();
	const float segmentSpacing = (spacingBehavior == 1)
		? (m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentSpacingSize) * size.x)
		: m_rSceneNode->GetField(EBuildingBlocksNumberField::SegmentSpacingSize);

	if (segmentSpacing <= 0.0f || segmentWidth <= 0.0f)
	{
		return;
	}

	const float stepWidth = segmentSpacing + segmentWidth;
	if (stepWidth <= 0.0f)
	{
		return;
	}

	const float segmentHeight = std::max(size.x, size.y) * 4.0f;
	const float diagLen = std::sqrt(size.x * size.x + size.y * size.y);
	const float endX = std::ceil(diagLen / stepWidth) * stepWidth;
	const float startX = (std::ceil(size.x * pivotX) + xOffset) - segmentWidth * 0.5f;
	const float startY = std::ceil(size.y * pivotY);

	m_currentCurveCount = 0u;
	const ColorB linearSegmentColor = BuildingBlocks_GammaToLinear(
		m_rSceneNode->GetField(EBuildingBlocksColorField::SegmentColor));
	AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintSetFillColorCommand(linearSegmentColor));

	DrawBarSegments(
		startX + stepWidth * 0.5f,
		startX,
		endX,
		startY,
		segmentHeight,
		segmentWidth,
		rotationMat,
		boundsTopLeft,
		boundsBottomRight,
		segmentAngle,
		stepWidth,
		rBorder);

	DrawBarSegments(
		startX + stepWidth * 0.5f - stepWidth,
		startX,
		endX,
		startY,
		segmentHeight,
		segmentWidth,
		rotationMat,
		boundsTopLeft,
		boundsBottomRight,
		segmentAngle,
		-stepWidth,
		rBorder);
}

void CBuildingBlocks_BasePaintRenderer::DrawBarSegments(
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
	const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	while (currentX <= endX && currentX >= -endX)
	{
		const float halfH = segmentHeight * 0.5f;
		const float relLeft = currentX - startX;
		const float relRight = relLeft + segmentWidth;
		const float centerShiftX = segmentWidth * 0.5f + startX;

		Vec2_tpl<float> topLeftUnclamped(
			relLeft * rotationMat.m00 - halfH * rotationMat.m01 + centerShiftX,
			relLeft * rotationMat.m10 - halfH * rotationMat.m11 + currentY);
		Vec2_tpl<float> bottomLeftUnclamped(
			relLeft * rotationMat.m00 + halfH * rotationMat.m01 + centerShiftX,
			relLeft * rotationMat.m10 + halfH * rotationMat.m11 + currentY);
		Vec2_tpl<float> topRightUnclamped(
			relRight * rotationMat.m00 - halfH * rotationMat.m01 + centerShiftX,
			relRight * rotationMat.m10 - halfH * rotationMat.m11 + currentY);
		Vec2_tpl<float> bottomRightUnclamped(
			relRight * rotationMat.m00 + halfH * rotationMat.m01 + centerShiftX,
			relRight * rotationMat.m10 + halfH * rotationMat.m11 + currentY);

		Vec2_tpl<float> bottomLeftClipped;
		Vec2_tpl<float> topLeftClipped;
		Vec2_tpl<float> bottomRightClipped;
		Vec2_tpl<float> topRightClipped;

		const bool rightSideInBounds = Paint::CalculateLineClip(
			bottomRightClipped,
			topRightClipped,
			topRightUnclamped,
			bottomRightUnclamped,
			boundsTopLeft,
			boundsBottomRight);
		const bool leftSideInBounds = Paint::CalculateLineClip(
			topLeftClipped,
			bottomLeftClipped,
			topLeftUnclamped,
			bottomLeftUnclamped,
			boundsTopLeft,
			boundsBottomRight);

		if (leftSideInBounds || rightSideInBounds)
		{
			const float initialSpan = std::sqrt(
				std::fabs(topLeftUnclamped.x - topRightUnclamped.x) * std::fabs(topLeftUnclamped.x - topRightUnclamped.x)
				+ std::fabs(topLeftUnclamped.y - topRightUnclamped.y) * std::fabs(topLeftUnclamped.y - topRightUnclamped.y));

			Vec2_tpl<float> clampedTL(
				clamp_tpl(topLeftUnclamped.x, boundsTopLeft.x, boundsBottomRight.x),
				clamp_tpl(topLeftUnclamped.y, boundsTopLeft.y, boundsBottomRight.y));
			Vec2_tpl<float> clampedBL(
				clamp_tpl(bottomLeftUnclamped.x, boundsTopLeft.x, boundsBottomRight.x),
				clamp_tpl(bottomLeftUnclamped.y, boundsTopLeft.y, boundsBottomRight.y));
			Vec2_tpl<float> clampedTR(
				clamp_tpl(topRightUnclamped.x, boundsTopLeft.x, boundsBottomRight.x),
				clamp_tpl(topRightUnclamped.y, boundsTopLeft.y, boundsBottomRight.y));
			Vec2_tpl<float> clampedBR(
				clamp_tpl(bottomRightUnclamped.x, boundsTopLeft.x, boundsBottomRight.x),
				clamp_tpl(bottomRightUnclamped.y, boundsTopLeft.y, boundsBottomRight.y));

			bool topSide = true;
			bool bottomSide = true;
			if (ClampBarSegmentToRoundedCorners(
				rBorder,
				bottomLeftClipped,
				topLeftClipped,
				topRightClipped,
				bottomRightClipped,
				boundsBottomRight,
				topSide,
				bottomSide))
			{
				const float dx = std::fabs(clampedTL.x - clampedTR.x);
				const float dy = std::fabs(clampedTL.y - clampedTR.y);
				const bool fullSegmentOnly = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSegmentedBarFill);
				if (fullSegmentOnly && std::sqrt(dx * dx + dy * dy) < initialSpan && segmentAngle != 0.0f && segmentAngle != 180.0f)
				{
					break;
				}

				Vec3_tpl<float> radialMovePos(clampedBL.x, clampedBL.y, 0.0f);
				m_rSceneNode->LinearToRadial(radialMovePos, true, 0.0f);
				AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintMoveToCommand(radialMovePos.x, radialMovePos.y, true));
				++m_fillSegmentCount;
				m_currentPoint = radialMovePos;

				if (bottomSide && (clampedTL.x != clampedBL.x || clampedTL.y != clampedBL.y))
				{
					CreateBaseLineTo(clampedBL.x, clampedTL.y);
				}
				CreateBaseLineTo(clampedTL.x, clampedTL.y);
				CreateBaseLineTo(clampedTR.x, clampedTR.y);
				if (topSide && (clampedTR.x != clampedBR.x || clampedTR.y != clampedBR.y))
				{
					CreateBaseLineTo(clampedBR.x, clampedTR.y);
				}
				CreateBaseLineTo(clampedBR.x, clampedBR.y);
				CreateBaseLineTo(clampedBL.x, clampedBL.y);
			}
		}

		currentX += deltaX;
	}
}

bool CBuildingBlocks_BasePaintRenderer::ClampBarSegmentToRoundedCorners(
	const SBuildingBlocks_CalculatedBorderData& rBorder,
	Vec2_tpl<float>& bottomLeft,
	Vec2_tpl<float>& topLeft,
	Vec2_tpl<float>& topRight,
	Vec2_tpl<float>& bottomRight,
	const Vec2_tpl<float>& boundsBottomRight,
	bool& topSide,
	bool& bottomSide)
{
	std::array<Vec2_tpl<float>, 2> points = {
		Vec2_tpl<float>(NAN, NAN),
		Vec2_tpl<float>(NAN, NAN)
	};

	if (rBorder.m_TlOuterRadiusX > 0.0f || rBorder.m_TlOuterRadiusY > 0.0f)
	{
		if (topLeft.x < rBorder.m_TlOuterRadiusX && topLeft.y < rBorder.m_TlOuterRadiusY)
		{
			if (topLeft.x == topRight.x)
			{
				const float sinAngle = std::asin((topLeft.x - rBorder.m_TlOuterRadiusX) / rBorder.m_TlOuterRadiusX);
				topLeft.y = rBorder.m_TlOuterRadiusX - std::cos(sinAngle) * rBorder.m_TlOuterRadiusX;
				topSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_TlOuterRadiusX,
					Vec2_tpl<float>(rBorder.m_TlOuterRadiusX, rBorder.m_BlOuterRadiusY),
					topLeft,
					topRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[1].y > points[0].y) ? points[0] : points[1];
					if (topLeft.x > chosen.x)
					{
						topLeft = chosen;
					}
					topSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}

		if (bottomLeft.x < rBorder.m_TlOuterRadiusX && bottomLeft.y < rBorder.m_TlOuterRadiusY)
		{
			if (bottomLeft.x == bottomRight.x)
			{
				const float sinAngle = std::asin((bottomLeft.x - rBorder.m_TlOuterRadiusX) / rBorder.m_TlOuterRadiusX);
				bottomLeft.y = rBorder.m_TlOuterRadiusX - std::cos(sinAngle) * rBorder.m_TlOuterRadiusX;
				topSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_TlOuterRadiusX,
					Vec2_tpl<float>(rBorder.m_TlOuterRadiusX, rBorder.m_BlOuterRadiusY),
					bottomLeft,
					bottomRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[1].y > points[0].y) ? points[0] : points[1];
					if (bottomLeft.x > chosen.x)
					{
						bottomLeft = chosen;
					}
					topSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}
	}

	if (rBorder.m_BlOuterRadiusX > 0.0f || rBorder.m_BlOuterRadiusY > 0.0f)
	{
		if (topRight.x < rBorder.m_BlOuterRadiusX && topRight.y > boundsBottomRight.y - rBorder.m_BlOuterRadiusY)
		{
			if (topLeft.x == topRight.x)
			{
				const float sinAngle = std::asin((topRight.x - rBorder.m_BlOuterRadiusX) / rBorder.m_BlOuterRadiusX);
				topRight.y = boundsBottomRight.y - (rBorder.m_BlOuterRadiusX - std::cos(sinAngle) * rBorder.m_BlOuterRadiusX);
				bottomSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_BlOuterRadiusX,
					Vec2_tpl<float>(rBorder.m_BlOuterRadiusX, boundsBottomRight.y - rBorder.m_BlOuterRadiusY),
					topLeft,
					topRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[0].y > points[1].y) ? points[0] : points[1];
					topRight = chosen;
					bottomSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}

		if (bottomRight.x < rBorder.m_BlOuterRadiusX && bottomRight.y > boundsBottomRight.y - rBorder.m_BlOuterRadiusX)
		{
			if (bottomLeft.x == bottomRight.x)
			{
				const float sinAngle = std::asin((bottomRight.x - rBorder.m_BlOuterRadiusX) / rBorder.m_BlOuterRadiusX);
				bottomRight.y = boundsBottomRight.y - (rBorder.m_BlOuterRadiusX - std::cos(sinAngle) * rBorder.m_BlOuterRadiusX);
				bottomSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_BlOuterRadiusX,
					Vec2_tpl<float>(rBorder.m_BlOuterRadiusX, boundsBottomRight.y - rBorder.m_BlOuterRadiusY),
					bottomLeft,
					bottomRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[0].y > points[1].y) ? points[0] : points[1];
					bottomRight = chosen;
					bottomSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}
	}

	if (rBorder.m_TrOuterRadiusX > 0.0f || rBorder.m_TrOuterRadiusY > 0.0f)
	{
		if (topLeft.x > boundsBottomRight.x - rBorder.m_TrOuterRadiusX && topLeft.y < rBorder.m_TrOuterRadiusY)
		{
			if (topLeft.x == topRight.x)
			{
				const float sinAngle = std::asin((boundsBottomRight.x - topLeft.x - rBorder.m_TrOuterRadiusX) / rBorder.m_TrOuterRadiusX);
				topLeft.y = rBorder.m_TrOuterRadiusX - std::cos(sinAngle) * rBorder.m_TrOuterRadiusX;
				topSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_TrOuterRadiusX,
					Vec2_tpl<float>(boundsBottomRight.x - rBorder.m_TrOuterRadiusX, rBorder.m_TrOuterRadiusY),
					topLeft,
					topRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[1].y > points[0].y) ? points[0] : points[1];
					topLeft = chosen;
					topSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}

		if (bottomLeft.x > boundsBottomRight.x - rBorder.m_TrOuterRadiusX && bottomLeft.y < rBorder.m_TrOuterRadiusY)
		{
			if (bottomLeft.x == bottomRight.x)
			{
				const float sinAngle = std::asin((boundsBottomRight.x - bottomLeft.x - rBorder.m_TrOuterRadiusX) / rBorder.m_TrOuterRadiusX);
				bottomLeft.y = rBorder.m_TrOuterRadiusX - std::cos(sinAngle) * rBorder.m_TrOuterRadiusX;
				topSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_TrOuterRadiusX,
					Vec2_tpl<float>(boundsBottomRight.x - rBorder.m_TrOuterRadiusX, rBorder.m_TrOuterRadiusY),
					bottomLeft,
					bottomRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[1].y > points[0].y) ? points[0] : points[1];
					bottomLeft = chosen;
					topSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}
	}

	if (rBorder.m_BrOuterRadiusX > 0.0f || rBorder.m_BrOuterRadiusY > 0.0f)
	{
		if (topRight.x > boundsBottomRight.x - rBorder.m_BrOuterRadiusX && topRight.y > boundsBottomRight.y - rBorder.m_BrOuterRadiusY)
		{
			if (topLeft.x == topRight.x)
			{
				const float sinAngle = std::asin((boundsBottomRight.x - topRight.x - rBorder.m_BrOuterRadiusX) / rBorder.m_BrOuterRadiusX);
				topRight.y = boundsBottomRight.y - (rBorder.m_BrOuterRadiusX - std::cos(sinAngle) * rBorder.m_BrOuterRadiusX);
				bottomSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_BrOuterRadiusX,
					Vec2_tpl<float>(boundsBottomRight.x - rBorder.m_BrOuterRadiusX, boundsBottomRight.y - rBorder.m_BrOuterRadiusY),
					topLeft,
					topRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[0].y > points[1].y) ? points[0] : points[1];
					topRight = chosen;
					bottomSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}

		if (bottomRight.x > boundsBottomRight.x - rBorder.m_BrOuterRadiusX && bottomRight.y > boundsBottomRight.y - rBorder.m_BrOuterRadiusY)
		{
			if (bottomLeft.x == bottomRight.x)
			{
				const float sinAngle = std::asin((boundsBottomRight.x - bottomRight.x - rBorder.m_BrOuterRadiusX) / rBorder.m_BrOuterRadiusX);
				bottomRight.y = boundsBottomRight.y - (rBorder.m_BrOuterRadiusX - std::cos(sinAngle) * rBorder.m_BrOuterRadiusX);
				bottomSide = false;
			}
			else
			{
				const int count = CircleLineIntersection(
					rBorder.m_BrOuterRadiusX,
					Vec2_tpl<float>(boundsBottomRight.x - rBorder.m_BrOuterRadiusX, boundsBottomRight.y - rBorder.m_BrOuterRadiusY),
					bottomLeft,
					bottomRight,
					points);
				if (count > 1)
				{
					const Vec2_tpl<float>& chosen = (points[0].y > points[1].y) ? points[0] : points[1];
					bottomRight = chosen;
					bottomSide = false;
				}
				else if (count == 0)
				{
					return false;
				}
			}
		}
	}

	return true;
}

void CBuildingBlocks_BasePaintRenderer::BuildOuterBorderPath(const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	const float cos225 = 0.92387953f;
	const float cos45 = 0.70710678f;
	const float sin225 = 0.38268343f;
	const Vec3 size = m_rSceneNode->GetSize();

	m_currentCurveCount = 0u;
	CreateBaseMoveTo(rBorder.m_TlOuterRadiusX, 0.0f, true);

	if (size.x > rBorder.m_TlOuterRadiusX + rBorder.m_TrOuterRadiusX)
	{
		CreateBaseLineOrCurveTo(size.x - rBorder.m_TrOuterRadiusX, 0.0f);
	}

	if (rBorder.m_TrOuterRadiusX > 0.0f)
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer))
		{
			CreateBaseLineTo(size.x, rBorder.m_TrOuterRadiusY);
		}
		else
		{
			const float cornerX = size.x - rBorder.m_TrOuterRadiusX;
			const float ctrlXScale = rBorder.m_TrOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_TrOuterRadiusY / cos225;

			CreateBaseCurveTo(
				cornerX + ctrlXScale * sin225,
				rBorder.m_TrOuterRadiusY - ctrlYScale * cos225,
				cornerX + rBorder.m_TrOuterRadiusX * cos45,
				rBorder.m_TrOuterRadiusY - rBorder.m_TrOuterRadiusY * cos45);
			CreateBaseCurveTo(
				cornerX + ctrlXScale * cos225,
				rBorder.m_TrOuterRadiusY - ctrlYScale * sin225,
				size.x,
				rBorder.m_TrOuterRadiusY);
		}
	}

	if (size.y > rBorder.m_TrOuterRadiusY + rBorder.m_BrOuterRadiusY)
	{
		CreateBaseLineOrCurveTo(size.x, size.y - rBorder.m_BrOuterRadiusY);
	}

	if (rBorder.m_BrOuterRadiusX > 0.0f)
	{
		const float cornerX = size.x - rBorder.m_BrOuterRadiusX;
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer))
		{
			CreateBaseLineTo(cornerX, size.y);
		}
		else
		{
			const float cornerY = size.y - rBorder.m_BrOuterRadiusY;
			const float ctrlXScale = rBorder.m_BrOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_BrOuterRadiusY / cos225;

			CreateBaseCurveTo(
				cornerX + ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				cornerX + rBorder.m_BrOuterRadiusX * cos45,
				cornerY + rBorder.m_BrOuterRadiusY * cos45);
			CreateBaseCurveTo(
				cornerX + ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				cornerX,
				size.y);
		}
	}

	if (size.x > rBorder.m_BrOuterRadiusX + rBorder.m_BlOuterRadiusX)
	{
		CreateBaseLineOrCurveTo(rBorder.m_BlOuterRadiusX, size.y);
	}

	if (rBorder.m_BlOuterRadiusX > 0.0f)
	{
		const float cornerY = size.y - rBorder.m_BlOuterRadiusY;
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer))
		{
			CreateBaseLineTo(0.0f, cornerY);
		}
		else
		{
			const float ctrlXScale = rBorder.m_BlOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_BlOuterRadiusY / cos225;

			CreateBaseCurveTo(
				rBorder.m_BlOuterRadiusX - ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				rBorder.m_BlOuterRadiusX - rBorder.m_BlOuterRadiusX * cos45,
				cornerY + rBorder.m_BlOuterRadiusY * cos45);
			CreateBaseCurveTo(
				rBorder.m_BlOuterRadiusX - ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				0.0f,
				cornerY);
		}
	}

	if (size.y > rBorder.m_BlOuterRadiusY + rBorder.m_TlOuterRadiusY)
	{
		CreateBaseLineOrCurveTo(0.0f, rBorder.m_TlOuterRadiusY);
	}

	if (rBorder.m_TlOuterRadiusX > 0.0f)
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer))
		{
			CreateBaseLineTo(rBorder.m_TlOuterRadiusX, 0.0f);
		}
		else
		{
			const float ctrlXScale = rBorder.m_TlOuterRadiusX / cos225;
			const float ctrlYScale = rBorder.m_TlOuterRadiusY / cos225;

			CreateBaseCurveTo(
				rBorder.m_TlOuterRadiusX - ctrlXScale * cos225,
				rBorder.m_TlOuterRadiusY - ctrlYScale * sin225,
				rBorder.m_TlOuterRadiusX - rBorder.m_TlOuterRadiusX * cos45,
				rBorder.m_TlOuterRadiusY - rBorder.m_TlOuterRadiusY * cos45);
			CreateBaseCurveTo(
				rBorder.m_TlOuterRadiusX - ctrlXScale * sin225,
				rBorder.m_TlOuterRadiusY - ctrlYScale * cos225,
				rBorder.m_TlOuterRadiusX,
				0.0f);
		}
	}

	CreateBaseLineTo(rBorder.m_TlOuterRadiusX, 0.0f);
}

void CBuildingBlocks_BasePaintRenderer::BuildInnerBorderPath(const SBuildingBlocks_CalculatedBorderData& rBorder)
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

	const bool tlChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer) && tlInnerRX > 0.0f && tlInnerRY > 0.0f;
	const bool trChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer) && trInnerRX > 0.0f && trInnerRY > 0.0f;
	const bool brChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer) && brInnerRX > 0.0f && brInnerRY > 0.0f;
	const bool blChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer) && blInnerRX > 0.0f && blInnerRY > 0.0f;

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

	const uint32 initialCurveCount = m_currentCurveCount;
	const float startX = std::max(rBorder.m_LW, rBorder.m_TlOuterRadiusX) + topChamferOffsetL;
	const float startY = innerTop;
	CreateBaseMoveTo(startX, startY, false);

	if (size.x > rBorder.m_TlOuterRadiusX + rBorder.m_TrOuterRadiusX + topChamferOffsetL + topChamferOffsetR)
	{
		CreateBaseLineOrCurveTo(innerRight - trInnerRX - topChamferOffsetR, innerTop);
	}

	if (trInnerRX > 0.0f && trInnerRY > 0.0f)
	{
		const float cornerX = innerRight - trInnerRX;
		const float cornerY = innerTop + trInnerRY;
		if (trChamfer)
		{
			CreateBaseLineTo(innerRight, cornerY + rightChamferOffsetT);
		}
		else
		{
			const float ctrlXScale = trInnerRX / cos225;
			const float ctrlYScale = trInnerRY / cos225;

			CreateBaseCurveTo(
				cornerX + ctrlXScale * sin225,
				cornerY - ctrlYScale * cos225,
				cornerX + trInnerRX * cos45,
				cornerY - trInnerRY * cos45);
			CreateBaseCurveTo(
				cornerX + ctrlXScale * cos225,
				cornerY - ctrlYScale * sin225,
				innerRight,
				cornerY);
		}
	}
	else
	{
		CreateBaseLineTo(innerRight, innerTop);
	}

	if (size.y > rBorder.m_TrOuterRadiusY + rBorder.m_BrOuterRadiusY + rightChamferOffsetT + rightChamferOffsetB)
	{
		CreateBaseLineOrCurveTo(innerRight, innerBottom - brInnerRY - rightChamferOffsetB);
	}

	if (brInnerRX > 0.0f && brInnerRY > 0.0f)
	{
		const float cornerX = innerRight - brInnerRX;
		const float cornerY = innerBottom - brInnerRY;
		if (brChamfer)
		{
			CreateBaseLineTo(cornerX - bottomChamferOffsetR, innerBottom);
		}
		else
		{
			const float ctrlXScale = brInnerRX / cos225;
			const float ctrlYScale = brInnerRY / cos225;

			CreateBaseCurveTo(
				cornerX + ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				cornerX + brInnerRX * cos45,
				cornerY + brInnerRY * cos45);
			CreateBaseCurveTo(
				cornerX + ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				cornerX,
				innerBottom);
		}
	}
	else
	{
		CreateBaseLineTo(innerRight, innerBottom);
	}

	if (size.x > rBorder.m_BrOuterRadiusX + rBorder.m_BlOuterRadiusX + bottomChamferOffsetR + bottomChamferOffsetL)
	{
		CreateBaseLineOrCurveTo(innerLeft + blInnerRX + bottomChamferOffsetL, innerBottom);
	}

	if (blInnerRX > 0.0f && blInnerRY > 0.0f)
	{
		const float cornerX = innerLeft + blInnerRX;
		const float cornerY = innerBottom - blInnerRY;
		if (blChamfer)
		{
			CreateBaseLineTo(innerLeft, cornerY - leftChamferOffsetB);
		}
		else
		{
			const float ctrlXScale = blInnerRX / cos225;
			const float ctrlYScale = blInnerRY / cos225;

			CreateBaseCurveTo(
				cornerX - ctrlXScale * sin225,
				cornerY + ctrlYScale * cos225,
				cornerX - blInnerRX * cos45,
				cornerY + blInnerRY * cos45);
			CreateBaseCurveTo(
				cornerX - ctrlXScale * cos225,
				cornerY + ctrlYScale * sin225,
				innerLeft,
				cornerY);
		}
	}
	else
	{
		CreateBaseLineTo(innerLeft, innerBottom);
	}

	if (size.y > rBorder.m_BlOuterRadiusY + rBorder.m_TlOuterRadiusY + leftChamferOffsetB + leftChamferOffsetT)
	{
		CreateBaseLineOrCurveTo(innerLeft, innerTop + tlInnerRY + leftChamferOffsetT);
	}

	if (tlInnerRX > 0.0f && tlInnerRY > 0.0f)
	{
		const float cornerX = innerLeft + tlInnerRX;
		const float cornerY = innerTop + tlInnerRY;
		if (tlChamfer)
		{
			CreateBaseLineTo(startX, startY);
		}
		else
		{
			const float ctrlXScale = tlInnerRX / cos225;
			const float ctrlYScale = tlInnerRY / cos225;

			CreateBaseCurveTo(
				cornerX - ctrlXScale * cos225,
				cornerY - ctrlYScale * sin225,
				cornerX - tlInnerRX * cos45,
				cornerY - tlInnerRY * cos45);
			CreateBaseCurveTo(
				cornerX - ctrlXScale * sin225,
				cornerY - ctrlYScale * cos225,
				startX,
				startY);
		}
	}
	else
	{
		CreateBaseLineTo(startX, startY);
	}

	AddPaintCommand(
		m_backgroundFillHandle,
		SBuildingBlocks_PaintReverseShapeSegmentCommand(m_fillSegmentCount - 1u, initialCurveCount));
}

void CBuildingBlocks_BasePaintRenderer::BuildSegmentedBorder(const SBuildingBlocks_CalculatedBorderData& rBorder)
{
	const Vec3 size = m_rSceneNode->GetSize();
	m_currentCurveCount = 0u;

	if (rBorder.m_TW > 0.0f)
	{
		Matrix33_tpl<float> topTrans(IDENTITY);
		const bool lRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer);
		const bool rRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer);
		const ColorB topColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorTop);

		BuildSegmentedBorderSide(
			topColor,
			topTrans,
			rBorder.m_TW,
			rBorder.m_TlOuterRadiusX,
			rBorder.m_TlOuterRadiusY,
			lRChamfer,
			rBorder.m_TrOuterRadiusX,
			rBorder.m_TrOuterRadiusY,
			rRChamfer,
			rBorder.m_LW,
			rBorder.m_RW,
			size.x);
	}

	if (rBorder.m_RW > 0.0f)
	{
		const float angle = gf_PI * 0.5f;
		Matrix33_tpl<float> rightTrans;
		rightTrans.m00 = std::cos(angle);
		rightTrans.m01 = -std::sin(angle);
		rightTrans.m02 = size.x;
		rightTrans.m10 = std::sin(angle);
		rightTrans.m11 = std::cos(angle);
		rightTrans.m12 = 0.0f;
		rightTrans.m20 = 0.0f;
		rightTrans.m21 = 0.0f;
		rightTrans.m22 = 1.0f;

		const bool lRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopRightBorderChamfer);
		const bool rRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer);
		const ColorB rightColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorRight);

		BuildSegmentedBorderSide(
			rightColor,
			rightTrans,
			rBorder.m_RW,
			rBorder.m_TrOuterRadiusY,
			rBorder.m_TrOuterRadiusX,
			lRChamfer,
			rBorder.m_BrOuterRadiusY,
			rBorder.m_BrOuterRadiusX,
			rRChamfer,
			rBorder.m_TW,
			rBorder.m_BW,
			size.y);
	}

	if (rBorder.m_BW > 0.0f)
	{
		const float angle = gf_PI;
		Matrix33_tpl<float> bottomTrans;
		bottomTrans.m00 = std::cos(angle);
		bottomTrans.m01 = -std::sin(angle);
		bottomTrans.m02 = size.x;
		bottomTrans.m10 = std::sin(angle);
		bottomTrans.m11 = std::cos(angle);
		bottomTrans.m12 = size.y;
		bottomTrans.m20 = 0.0f;
		bottomTrans.m21 = 0.0f;
		bottomTrans.m22 = 1.0f;

		const bool lRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer);
		const bool rRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer);
		const ColorB bottomColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorBottom);

		BuildSegmentedBorderSide(
			bottomColor,
			bottomTrans,
			rBorder.m_BW,
			rBorder.m_BrOuterRadiusX,
			rBorder.m_BrOuterRadiusY,
			lRChamfer,
			rBorder.m_BlOuterRadiusX,
			rBorder.m_BlOuterRadiusY,
			rRChamfer,
			rBorder.m_RW,
			rBorder.m_LW,
			size.x);
	}

	if (rBorder.m_LW > 0.0f)
	{
		const float angle = gf_PI * 1.5f;
		Matrix33_tpl<float> leftTrans;
		leftTrans.m00 = std::cos(angle);
		leftTrans.m01 = -std::sin(angle);
		leftTrans.m02 = 0.0f;
		leftTrans.m10 = std::sin(angle);
		leftTrans.m11 = std::cos(angle);
		leftTrans.m12 = size.y;
		leftTrans.m20 = 0.0f;
		leftTrans.m21 = 0.0f;
		leftTrans.m22 = 1.0f;

		const bool lRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer);
		const bool rRChamfer = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer);
		const ColorB leftColor = m_rSceneNode->GetField(EBuildingBlocksColorField::BorderColorLeft);

		BuildSegmentedBorderSide(
			leftColor,
			leftTrans,
			rBorder.m_LW,
			rBorder.m_BlOuterRadiusY,
			rBorder.m_BlOuterRadiusX,
			lRChamfer,
			rBorder.m_TlOuterRadiusY,
			rBorder.m_TlOuterRadiusX,
			rRChamfer,
			rBorder.m_BW,
			rBorder.m_TW,
			size.y);
	}
}

void CBuildingBlocks_BasePaintRenderer::BuildSegmentedBorderSide(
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
	float w)
{
	if (tW <= 0.0f)
	{
		return;
	}

	const float lInnerRX = std::max(0.0f, std::min(lRX - 1.0f, lRX - lW));
	const float lInnerRY = std::max(0.0f, std::min(lRY - 1.0f, lRY - tW));
	const float rInnerRX = std::max(0.0f, std::min(rRX - 1.0f, rRX - rW));
	const float rInnerRY = std::max(0.0f, std::min(rRY - 1.0f, rRY - tW));
	const float chamferFactor = (lRX + rRX + tW * 0.38268343f * 2.0f) < w ? 0.38268343f : 0.0f;

	AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintSetFillColorCommand(BuildingBlocks_GammaToLinear(fillColor)));

	const float lEndX = lRX;
	const float rStartX = w - rRX;
	const Vec3_tpl<float> outerTopLeft = xformVec * Vec3_tpl<float>(lRX, 0.0f, 1.0f);
	CreateBaseMoveTo(outerTopLeft.x, outerTopLeft.y, true);

	if (rStartX > lEndX)
	{
		const Vec3_tpl<float> outerTopRight = xformVec * Vec3_tpl<float>(rStartX, 0.0f, 1.0f);
		CreateBaseLineOrCurveTo(outerTopRight.x, outerTopRight.y);
	}

	float rStartAngle = 90.0f;
	float rSweepDeg = 45.0f;
	if (rRX > 0.0f && rRY > 0.0f)
	{
		if (rW >= tW)
		{
			rSweepDeg = 45.0f;
		}
		else
		{
			const float frac = tW / std::max(rW, 0.0001f);
			rSweepDeg = std::min(90.0f, 45.0f * (rW > 0.0f ? (2.0f - (tW / rW)) : 1.0f));
			(void)frac;
		}
		if (rW > 0.0f && tW > rW)
		{
			rSweepDeg = 45.0f * (rW / tW);
		}
		else if (rW > 0.0f)
		{
			rSweepDeg = (1.0f - tW / rW) * 45.0f + 45.0f;
		}
		rStartAngle = 90.0f - rSweepDeg;
	}

	if (rInnerRX > 0.0f && rInnerRY > 0.0f)
	{
		if (rRChamfer)
		{
			const Vec3_tpl<float> chamferEnd = xformVec * Vec3_tpl<float>(rStartX + rRX * 0.5f, rRY * 0.5f, 1.0f);
			CreateBaseLineTo(chamferEnd.x, chamferEnd.y);
		}
		else
		{
			const float maxStep = 45.0f;
			float angle = 0.0f;
			while (angle < rStartAngle)
			{
				const float step = std::min(maxStep, rStartAngle - angle);
				const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
				const float midRad = DEG2RAD(90.0f - (angle + step * 0.5f));
				const float endRad = DEG2RAD(90.0f - (angle + step));

				const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(
					rStartX + std::cos(midRad) * rRX * invCos,
					rRY - std::sin(midRad) * rRY * invCos,
					1.0f);
				const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(
					rStartX + std::cos(endRad) * rRX,
					rRY - std::sin(endRad) * rRY,
					1.0f);
				CreateBaseCurveTo(cp.x, cp.y, anchor.x, anchor.y);
				angle += step;
			}
		}

		if (rInnerRX > 0.0f && rInnerRY > 0.0f)
		{
			const float endAngle = DEG2RAD(rStartAngle);
			const float innerAngleX = rStartX + std::cos(endAngle) * rInnerRX;
			const float innerAngleY = rRY - std::sin(endAngle) * rInnerRY;
			if (!rRChamfer)
			{
				const Vec3_tpl<float> innerJoin = xformVec * Vec3_tpl<float>(innerAngleX, innerAngleY, 1.0f);
				CreateBaseLineTo(innerJoin.x, innerJoin.y);

				float angle = rStartAngle;
				while (angle < 90.0f)
				{
					const float step = std::min(45.0f, 90.0f - angle);
					const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
					const float midRad = DEG2RAD(angle + step * 0.5f);
					const float nextRad = DEG2RAD(angle + step);

					const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(
						rStartX + std::cos(midRad) * rInnerRX * invCos,
						rRY - std::sin(midRad) * rInnerRY * invCos,
						1.0f);
					const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(
						rStartX + std::cos(nextRad) * rInnerRX,
						rRY - std::sin(nextRad) * rInnerRY,
						1.0f);
					CreateBaseCurveTo(cp.x, cp.y, anchor.x, anchor.y);
					angle += step;
				}
			}
			else
			{
				const Vec3_tpl<float> innerPt = xformVec * Vec3_tpl<float>(rStartX, tW, 1.0f);
				CreateBaseLineTo(innerPt.x, innerPt.y);
			}
		}
	}
	else
	{
		if (rRChamfer)
		{
			const Vec3_tpl<float> miterOuter = xformVec * Vec3_tpl<float>(w - rW * 0.5f, tW * 0.5f, 1.0f);
			CreateBaseLineTo(miterOuter.x, miterOuter.y);
		}
		else
		{
			const Vec3_tpl<float> outerCorner = xformVec * Vec3_tpl<float>(w, 0.0f, 1.0f);
			CreateBaseLineTo(outerCorner.x, outerCorner.y);
		}
		const Vec3_tpl<float> innerRight = xformVec * Vec3_tpl<float>(w - rW, tW, 1.0f);
		CreateBaseLineTo(innerRight.x, innerRight.y);
	}

	const float innerStartX = (lRX > 0.0f) ? (lRX + lW * chamferFactor) : lW;
	const float innerEndX = std::max(lRX, rW);
	if (w - rStartX > innerStartX || lInnerRY > 0.0f || rInnerRY > 0.0f)
	{
		const Vec3_tpl<float> innerLeft = xformVec * Vec3_tpl<float>(innerStartX, tW, 1.0f);
		CreateBaseLineOrCurveTo(innerLeft.x, innerLeft.y);
	}
	(void)innerEndX;

	if (lRX > 0.0f && lRY > 0.0f)
	{
		float lSweepDeg = 45.0f;
		if (lW > 0.0f && tW > lW)
		{
			lSweepDeg = 45.0f * (lW / tW);
		}
		else if (lW > 0.0f)
		{
			lSweepDeg = (1.0f - tW / lW) * 45.0f + 45.0f;
		}
		const float lEndAngle = 90.0f - lSweepDeg;

		if (lInnerRX > 0.0f && lInnerRY > 0.0f)
		{
			if (!lRChamfer)
			{
				float angle = 0.0f;
				while (angle < lEndAngle)
				{
					const float step = std::min(45.0f, lEndAngle - angle);
					const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
					const float midRad = DEG2RAD(90.0f - (angle + step * 0.5f));
					const float nextRad = DEG2RAD(90.0f - (angle + step));

					const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(
						lRX - std::cos(midRad) * lInnerRX * invCos,
						lRY - std::sin(midRad) * lInnerRY * invCos,
						1.0f);
					const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(
						lRX - std::cos(nextRad) * lInnerRX,
						lRY - std::sin(nextRad) * lInnerRY,
						1.0f);
					CreateBaseCurveTo(cp.x, cp.y, anchor.x, anchor.y);
					angle += step;
				}
			}

			const float rad = DEG2RAD(lEndAngle);
			const Vec3_tpl<float> outerLeftJoin = xformVec * Vec3_tpl<float>(
				lRX - std::cos(rad) * lRX,
				lRY - std::sin(rad) * lRY,
				1.0f);
			CreateBaseLineTo(outerLeftJoin.x, outerLeftJoin.y);

			if (!lRChamfer)
			{
				float angle = lEndAngle;
				while (angle < 90.0f)
				{
					const float step = std::min(45.0f, 90.0f - angle);
					const float invCos = 1.0f / std::cos(DEG2RAD(step * 0.5f));
					const float midRad = DEG2RAD(angle + step * 0.5f);
					const float nextRad = DEG2RAD(angle + step);

					const Vec3_tpl<float> cp = xformVec * Vec3_tpl<float>(
						lRX - std::cos(midRad) * lRX * invCos,
						lRY - std::sin(midRad) * lRY * invCos,
						1.0f);
					const Vec3_tpl<float> anchor = xformVec * Vec3_tpl<float>(
						lRX - std::cos(nextRad) * lRX,
						lRY - std::sin(nextRad) * lRY,
						1.0f);
					CreateBaseCurveTo(cp.x, cp.y, anchor.x, anchor.y);
					angle += step;
				}
			}
			else
			{
				CreateBaseLineTo(outerTopLeft.x, outerTopLeft.y);
			}
		}
		else
		{
			if (lRChamfer)
			{
				const Vec3_tpl<float> chamferMid = xformVec * Vec3_tpl<float>(lW * 0.5f, tW * 0.5f, 1.0f);
				CreateBaseLineTo(chamferMid.x, chamferMid.y);
			}
			CreateBaseLineTo(outerTopLeft.x, outerTopLeft.y);
		}
	}
	else
	{
		if (lRChamfer)
		{
			const Vec3_tpl<float> miterInner = xformVec * Vec3_tpl<float>(lW * 0.5f, tW * 0.5f, 1.0f);
			CreateBaseLineTo(miterInner.x, miterInner.y);
		}
		const Vec3_tpl<float> closePt = xformVec * Vec3_tpl<float>(lRX, 0.0f, 1.0f);
		CreateBaseLineTo(closePt.x, closePt.y);
	}
}

void CBuildingBlocks_BasePaintRenderer::CreateBaseMoveTo(float x, float y, bool newSegment)
{
	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintMoveToCommand(pt.x, pt.y, newSegment));
	if (newSegment)
	{
		++m_fillSegmentCount;
	}
	m_currentPoint = pt;
}

void CBuildingBlocks_BasePaintRenderer::CreateBaseLineTo(float x, float y)
{
	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintLineToCommand(pt.x, pt.y));
	++m_currentCurveCount;
	m_currentPoint = pt;
}

void CBuildingBlocks_BasePaintRenderer::CreateBaseCurveTo(float cpX, float cpY, float x, float y)
{
	Vec3_tpl<float> cp(cpX, cpY, 0.0f);
	Vec3_tpl<float> pt(x, y, 0.0f);
	m_rSceneNode->LinearToRadial(cp, true, 0.0f);
	m_rSceneNode->LinearToRadial(pt, true, 0.0f);
	AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintCurveToCommand(cp.x, cp.y, pt.x, pt.y));
	++m_currentCurveCount;
	m_currentPoint = pt;
}

void CBuildingBlocks_BasePaintRenderer::CreateBaseLineOrCurveTo(float x, float y)
{
	if (!m_rSceneNode->GetField(EBuildingBlocksBooleanField::InheritRadialRotation)
		|| !m_rSceneNode->GetField(EBuildingBlocksBooleanField::InheritRadialShapeWarp))
	{
		CreateBaseLineTo(x, y);
		return;
	}

	const Vec3 size = m_rSceneNode->GetSize();
	const Vec3 calculatedSize = m_rSceneNode->m_calculatedSize;
	const Vec3 postTransformOffset = m_rSceneNode->m_postTransformSizeOffset;
	const Vec3 calculatedOffset = m_rSceneNode->m_calculatedOffset;

	const float appliedRatio = m_rSceneNode->m_appliedRadialTransformRatio;
	const float radialTransform = m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);

	float slantFactor = 0.0f;
	float baseCenterX = 0.0f;
	float baseCenterY = 0.0f;
	float effectiveRadius = 0.0f;
	float outerAngle = 0.0f;
	bool useParentCenter = false;

	if (radialTransform != 0.0f)
	{
		const float widthRatio = x / std::max(size.x, 1e-6f);
		if (radialTransform < 0.0f)
		{
			outerAngle = appliedRatio - (x - postTransformOffset.x * widthRatio);
			baseCenterX = appliedRatio;
		}
		else
		{
			outerAngle = (x - postTransformOffset.x * widthRatio) + appliedRatio;
			baseCenterX = ((1.0f - widthRatio) * postTransformOffset.x + x) - outerAngle;
		}
		slantFactor = std::fabs(radialTransform) * (-gf_PI);
		baseCenterY = size.y * 0.5f;
		effectiveRadius = appliedRatio;
	}
	else if (const CBuildingBlocks_SceneNode* const pParent = m_rSceneNode->m_parentNode)
	{
		const float parentRadial = pParent->m_appliedRadialTransform;
		const float parentRatio = pParent->m_appliedRadialTransformRatio;
		const float appliedRadial = m_rSceneNode->m_appliedRadialTransform;
		slantFactor = appliedRadial;
		effectiveRadius = parentRatio;
		if (parentRadial == 0.0f)
		{
			outerAngle = (parentRatio - calculatedOffset.x) - x;
			const float sweep = outerAngle + x;
			const float negAngle = -gf_PI - appliedRadial;
			baseCenterX = -sweep * std::cos(negAngle);
			baseCenterY = -sweep * std::sin(negAngle);
		}
		else
		{
			outerAngle = (parentRatio + calculatedOffset.x) + x;
			const float sweep = outerAngle - x;
			baseCenterX = -sweep * std::cos(appliedRadial);
			baseCenterY = -sweep * std::sin(appliedRadial);
		}
		useParentCenter = true;
	}

	if (radialTransform == 0.0f && m_rSceneNode->m_parentNode == nullptr)
	{
		CreateBaseLineTo(x, y);
		return;
	}

	const float radiusAbs = std::fabs(outerAngle) > 1e-6f ? outerAngle : 1.0f;
	const float totalAngle = slantFactor * 2.0f;
	float startAngle = slantFactor - (m_currentPoint.y / size.y) * totalAngle;
	float endAngle = slantFactor - (y / size.y) * totalAngle;

	if (CBuildingBlocks_SceneNode* const pParent = m_rSceneNode->m_parentNode)
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::MaintainGapLength))
		{
			float gapRadius = std::fabs(effectiveRadius) > 1e-6f ? effectiveRadius : 1.0f;
			const float deltaGap = gapRadius - (pParent->GetSize().x - pParent->m_postTransformSizeOffset.x);
			const float denom = std::fabs(deltaGap) > 1e-6f ? deltaGap : 1.0f;
			const float gapAdjustLeft = std::max(0.0f, calculatedSize.x / denom - calculatedSize.x / radiusAbs);
			const float gapAdjustRight = std::max(0.0f, calculatedSize.z / denom - calculatedSize.z / radiusAbs);
			(void)gapAdjustLeft;
			if (m_currentPoint.x < size.x * 0.5f)
			{
				startAngle = (slantFactor - totalAngle) - (size.y - m_currentPoint.x) / radiusAbs + gapAdjustRight;
			}
			if (y < size.x * 0.5f)
			{
				endAngle = (slantFactor - totalAngle) - (size.y - y) / radiusAbs + gapAdjustRight;
			}
		}
	}

	const float arcSpan = std::fabs(endAngle - startAngle);
	float accumulated = 0.0f;
	while (accumulated < arcSpan)
	{
		const float step = std::min(gf_PI * 0.25f, arcSpan - accumulated);
		accumulated += step;
		const float invCos = 1.0f / std::cos(step * 0.5f);
		const float ctrlRadius = radiusAbs * invCos;

		const float nextAngle = useParentCenter ? (startAngle - step) : (startAngle + step);
		const float midAngle = nextAngle - step * 0.5f;
		const float evalMid = useParentCenter ? (-gf_PI - midAngle) : midAngle;
		const float evalEnd = useParentCenter ? (-gf_PI - nextAngle) : nextAngle;

		const float cpX = std::cos(evalMid) * ctrlRadius + baseCenterX;
		const float cpY = std::sin(evalMid) * ctrlRadius + baseCenterY;
		const float ax = std::cos(evalEnd) * radiusAbs + baseCenterX;
		const float ay = std::sin(evalEnd) * radiusAbs + baseCenterY;

		AddPaintCommand(m_backgroundFillHandle, SBuildingBlocks_PaintCurveToCommand(cpX, cpY, ax, ay));
		++m_currentCurveCount;
		startAngle = nextAngle;
	}

	m_currentPoint.x = x;
	m_currentPoint.y = y;
}

float CBuildingBlocks_BasePaintRenderer::GetStrokeAlignmentOffset() const
{
	const int alignment = static_cast<int>(m_rSceneNode->GetStrokeAlignmentAsEnum());
	if (alignment == 1)
	{
		return -m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth) * 0.5f;
	}
	if (alignment == 2)
	{
		return m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth) * 0.5f;
	}
	return 0.0f;
}
