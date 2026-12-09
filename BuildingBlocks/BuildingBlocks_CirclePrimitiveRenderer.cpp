#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CirclePrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_CircleSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryTag.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>
#include <algorithm>
#include <cmath>

namespace
{
	ColorB ComputeLinearScaledColor(const ColorB& color, float nodeAlpha)
	{
		ColorF linearColor = BuildingBlocks_GammaToLinear(ColorF(color));
		linearColor.a *= nodeAlpha;
		if (linearColor.a > 0.0f && linearColor.a < (1.0f / 255.0f))
		{
			linearColor.a = 1.0f / 255.0f;
		}
		return ColorB(linearColor);
	}
}

CBuildingBlocks_CirclePrimitiveRenderer::CBuildingBlocks_CirclePrimitiveRenderer(
	CBuildingBlocks_CircleSceneNode& rCircleNode,
	IEntityComponentUIPrimitiveRenderNode& rPrimitiveService,
	bool usingRadialUVs)
	: CBuildingBlocks_BasePrimitiveRenderer(
		rCircleNode,
		rPrimitiveService,
		!rCircleNode.GetField(EBuildingBlocksBooleanField::PrimitiveIsGrouped))
	, m_usingRadialUVs(usingRadialUVs)
	, m_pPickableObject(nullptr)
	, m_pStrokePrim(nullptr)
	, m_pFillPrim(nullptr)
	, m_addedStrokeToService(false)
	, m_addedFillToService(false)
{
}

CBuildingBlocks_CirclePrimitiveRenderer::~CBuildingBlocks_CirclePrimitiveRenderer()
{
	RemovePickable();
	if (m_pStrokePrim != nullptr)
	{
		if (m_addedStrokeToService && m_rPrimitiveService != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pStrokePrim);
			m_addedStrokeToService = false;
		}
		delete m_pStrokePrim;
		m_pStrokePrim = nullptr;
	}
	if (m_pFillPrim != nullptr)
	{
		if (m_addedFillToService && m_rPrimitiveService != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pFillPrim);
			m_addedFillToService = false;
		}
		delete m_pFillPrim;
		m_pFillPrim = nullptr;
	}
}

void CBuildingBlocks_CirclePrimitiveRenderer::OnActivate()
{
	CRY_ASSERT_MESSAGE(m_pStrokePrim == nullptr, "[BuildingBlocks] : %s Already created Stroke Primitive", "CBuildingBlocks_CirclePrimitiveRenderer::OnActivate");
	CRY_ASSERT_MESSAGE(m_pFillPrim == nullptr, "[BuildingBlocks] : %s Already created Fill Primitive", "CBuildingBlocks_CirclePrimitiveRenderer::OnActivate");

	const bool includeInGrounding = m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects);
	const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();

	CRY_ASSERT_MESSAGE(m_pPreviewScene, "[BuildingBlocks] : Accessing scene before assigned");

	const CryStringT<char>& materialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::PrimitiveMaterialPath);
	const char* const resolvedMaterial = materialPath.empty()
		? m_rPrimitiveService->GetDefaultMaterialName()
		: materialPath.c_str();

	m_slot = m_rPrimitiveService->AddSlot(
		resolvedMaterial,
		m_rSceneNode->m_rDef->m_layer,
		m_pPreviewScene,
		m_useUniqueSlot,
		static_cast<RuntimeImageSource::Enum>(0),
		0u,
		sortViaPivot,
		true);

	m_pStrokePrim = new SPrimitiveRing();
	if (m_pStrokePrim != nullptr)
	{
		m_pStrokePrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
		m_pStrokePrim->SetFlag(4u, includeInGrounding);
	}

	m_pFillPrim = new SPrimitiveRing();
	if (m_pFillPrim != nullptr)
	{
		m_pFillPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
		m_pFillPrim->SetFlag(4u, includeInGrounding);
	}
}

void CBuildingBlocks_CirclePrimitiveRenderer::OnDeactivate()
{
	m_rPrimitiveService->RemoveSlot(m_slot);

	if (m_pStrokePrim != nullptr)
	{
		if (m_addedStrokeToService)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pStrokePrim);
			m_addedStrokeToService = false;
		}
		delete m_pStrokePrim;
		m_pStrokePrim = nullptr;
	}

	if (m_pFillPrim != nullptr)
	{
		if (m_addedFillToService)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pFillPrim);
			m_addedFillToService = false;
		}
		delete m_pFillPrim;
		m_pFillPrim = nullptr;
	}

	RemovePickable();
}

void CBuildingBlocks_CirclePrimitiveRenderer::OnUpdate()
{
	if ((m_rSceneNode->GetDirtyFlags() & 0x195uLL) == 0)
	{
		return;
	}

	const bool visible = IsPrimVisible();
	if (visible && m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoStroke))
	{
		AddPrimToService(m_pStrokePrim, m_addedStrokeToService);
	}
	else if (m_pStrokePrim != nullptr && m_addedStrokeToService)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pStrokePrim);
		m_addedStrokeToService = false;
	}

	if (visible && m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoFill))
	{
		AddPrimToService(m_pFillPrim, m_addedFillToService);
	}
	else if (m_pFillPrim != nullptr && m_addedFillToService)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pFillPrim);
		m_addedFillToService = false;
	}

	if (m_pStrokePrim == nullptr && m_pFillPrim == nullptr)
	{
		RemovePickable();
		return;
	}

	const Matrix34 localMat = Matrix34::Create(
		m_rSceneNode->m_cachedScale,
		m_rSceneNode->m_cachedRotation,
		m_rSceneNode->m_cachedTranslation);
	CRY_ASSERT_MESSAGE(m_pPreviewScene, "[BuildingBlocks] : Accessing scene before assigned");

	const Matrix34 worldMat = Matrix34(m_pPreviewScene->GetSceneTransform()) * localMat;
	const Vec3 size = m_rSceneNode->GetSize();
	const float maxDim = std::max(size.x, size.y);
	const float normalizedStrokeWidth = (maxDim > FLT_EPSILON)
		? (m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth) / maxDim)
		: 0.0f;

	const float nodeAlpha = m_rSceneNode->GetAlpha();
	const Matrix33 orientationMat(worldMat);
	const Vec3 center = worldMat.TransformPoint(size * 0.5f);
	const EBuildingBlocks_StrokeAlignment::Enum strokeAlignment = m_rSceneNode->GetStrokeAlignmentAsEnum();
	const float startAngleRad = DEG2RAD(m_rSceneNode->GetField(EBuildingBlocksNumberField::StartAngle));
	const float progressValue = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(113));
	const float endAngleRad = startAngleRad + progressValue * gf_PI2;
	const Vec2 uvStart(
		m_rSceneNode->GetField(EBuildingBlocksNumberField::UStart),
		m_rSceneNode->GetField(EBuildingBlocksNumberField::VStart));
	const Vec2 uvSize = m_rSceneNode->GetUVSize();
	const bool includeInGrounding = m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects);

	if (m_addedStrokeToService)
	{
		CRY_ASSERT_MESSAGE(m_pStrokePrim, "[BuildingBlocks] : %s Stroke Primitive doesn't exist!", "CBuildingBlocks_CirclePrimitiveRenderer::OnUpdate");

		m_pStrokePrim->SetSizeAndOrientation(size, orientationMat);
		m_pStrokePrim->m_uSegments = static_cast<uint32>(std::max<int64>(4, m_rSceneNode->GetField(EBuildingBlocksIntegerField::RadialPolyResolution)));
		m_pStrokePrim->m_fInnerRadius = 1.0f;
		if (strokeAlignment == EBuildingBlocks_StrokeAlignment::Center)
		{
			m_pStrokePrim->m_fInnerRadius -= normalizedStrokeWidth * 0.5f;
		}
		else if (strokeAlignment == EBuildingBlocks_StrokeAlignment::Inside)
		{
			m_pStrokePrim->m_fInnerRadius -= normalizedStrokeWidth;
		}
		m_pStrokePrim->m_fOuterRadius = m_pStrokePrim->m_fInnerRadius + normalizedStrokeWidth;
		m_pStrokePrim->m_vCenter = center;
		m_pStrokePrim->m_fStartAngle = startAngleRad;
		m_pStrokePrim->m_fEndAngle = endAngleRad;
		m_pStrokePrim->SetColor(ComputeLinearScaledColor(m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor), nodeAlpha));
		m_pStrokePrim->m_vUvStart = uvStart;
		m_pStrokePrim->m_vUvSize = uvSize;
		m_pStrokePrim->SetFlag(2u, m_usingRadialUVs);
		m_pStrokePrim->SetFlag(4u, includeInGrounding);
	}

	if (m_addedFillToService)
	{
		CRY_ASSERT_MESSAGE(m_pFillPrim, "[BuildingBlocks] : %s Fill Primitive doesn't exist!", "CBuildingBlocks_CirclePrimitiveRenderer::OnUpdate");

		m_pFillPrim->SetSizeAndOrientation(size, orientationMat);
		m_pFillPrim->m_uSegments = static_cast<uint32>(std::max<int64>(4, m_rSceneNode->GetField(EBuildingBlocksIntegerField::RadialPolyResolution)));
		const bool fillStroke = m_rSceneNode->GetField(EBuildingBlocksBooleanField::FillStroke);
		m_pFillPrim->m_fOuterRadius = 1.0f;
		if (strokeAlignment == EBuildingBlocks_StrokeAlignment::Center)
		{
			m_pFillPrim->m_fOuterRadius -= normalizedStrokeWidth * 0.5f;
		}
		else if (strokeAlignment == EBuildingBlocks_StrokeAlignment::Inside)
		{
			m_pFillPrim->m_fOuterRadius -= normalizedStrokeWidth;
		}
		if (fillStroke)
		{
			const float fillStrokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::FillStrokeWidth);
			m_pFillPrim->m_fInnerRadius = (maxDim > FLT_EPSILON)
				? (m_pFillPrim->m_fOuterRadius - (fillStrokeWidth / maxDim))
				: m_pFillPrim->m_fOuterRadius;
		}
		else
		{
			m_pFillPrim->m_fInnerRadius = 0.0f;
		}
		m_pFillPrim->m_vCenter = center;
		m_pFillPrim->m_fStartAngle = startAngleRad;
		m_pFillPrim->m_fEndAngle = endAngleRad;
		m_pFillPrim->SetColor(ComputeLinearScaledColor(m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor), nodeAlpha));
		m_pFillPrim->m_vUvStart = uvStart;
		m_pFillPrim->m_vUvSize = uvSize;
		m_pFillPrim->SetFlag(2u, m_usingRadialUVs);
		m_pFillPrim->SetFlag(4u, includeInGrounding);
	}
}

void CBuildingBlocks_CirclePrimitiveRenderer::OnRefreshUVs()
{
	Vec2 uvStart(0.0f, 0.0f);
	Vec2 uvSize(1.0f, 1.0f);
	GetUVCoords(uvStart, uvSize);

	if (m_pFillPrim != nullptr)
	{
		m_pFillPrim->m_vUvStart = uvStart;
		m_pFillPrim->m_vUvSize = uvSize;
	}
	if (m_pStrokePrim != nullptr)
	{
		m_pStrokePrim->m_vUvStart = uvStart;
		m_pStrokePrim->m_vUvSize = uvSize;
	}
}

void CBuildingBlocks_CirclePrimitiveRenderer::RemovePickable()
{
	if (m_pPickableObject != nullptr)
	{
		if (m_rPrimitiveService != nullptr)
		{
			m_rPrimitiveService->RemovePickable(m_slot, *m_pPickableObject);
		}
		if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
		{
			pNodePickable->SetParent(nullptr);
		}
		delete m_pPickableObject;
		m_pPickableObject = nullptr;
	}
}

void CBuildingBlocks_CirclePrimitiveRenderer::AddPrimToService(SPrimitiveRing* pPrim, bool& rAddedToService)
{
	if (rAddedToService || pPrim == nullptr || m_rPrimitiveService == nullptr)
	{
		return;
	}

	pPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
	m_rPrimitiveService->AddPrimitive(m_slot, *pPrim);
	rAddedToService = true;

	if (m_pPickableObject == nullptr)
	{
		if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
		{
			if (IPrimitiveRenderNode* const pRenderNode = m_rPrimitiveService->GetRenderNode(m_slot))
			{
				SPickableCreate_RenderPrimitive createParams;
				createParams.m_solidType = static_cast<EPickableSolidType>(3);
				createParams.m_collisionType = m_rSceneNode->m_rDef->m_interactions.m_blocksCursor
					? EPickableCollision::Opaque
					: EPickableCollision::Transparent;
				createParams.m_rRenderNode = pRenderNode;
				createParams.m_rPrim = pPrim;
				createParams.m_tag = STag();
				m_pPickableObject = new CPickableObjectRenderPrimitive(createParams);
				if (m_pPickableObject != nullptr)
				{
					m_rPrimitiveService->AddPickable(m_slot, *m_pPickableObject);
					pNodePickable->SetParent(m_pPickableObject);
				}
			}
		}
	}
}
