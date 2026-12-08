#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CirclePrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_CircleSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Containers/CryTag.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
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
	CBuildingBlocks_BasePrimitiveRenderer::OnActivate();

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoFill))
	{
		if (m_pFillPrim == nullptr)
		{
			m_pFillPrim = new SPrimitiveRing();
		}
		if (m_pFillPrim != nullptr && IsPrimVisible())
		{
			AddPrimToService(m_pFillPrim, m_addedFillToService);
		}
	}

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoStroke))
	{
		if (m_pStrokePrim == nullptr)
		{
			m_pStrokePrim = new SPrimitiveRing();
		}
		if (m_pStrokePrim != nullptr && IsPrimVisible())
		{
			AddPrimToService(m_pStrokePrim, m_addedStrokeToService);
		}
	}
}

void CBuildingBlocks_CirclePrimitiveRenderer::OnDeactivate()
{
	RemovePickable();

	if (m_addedFillToService && m_pFillPrim != nullptr && m_rPrimitiveService != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pFillPrim);
		m_addedFillToService = false;
	}
	delete m_pFillPrim;
	m_pFillPrim = nullptr;

	if (m_addedStrokeToService && m_pStrokePrim != nullptr && m_rPrimitiveService != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pStrokePrim);
		m_addedStrokeToService = false;
	}
	delete m_pStrokePrim;
	m_pStrokePrim = nullptr;

	CBuildingBlocks_BasePrimitiveRenderer::OnDeactivate();
}

void CBuildingBlocks_CirclePrimitiveRenderer::OnUpdate()
{
	if ((m_rSceneNode->GetDirtyFlags() & 0x195uLL) == 0)
	{
		return;
	}

	const bool visible = IsPrimVisible();
	const bool doFill = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoFill);
	const bool doStroke = m_rSceneNode->GetField(EBuildingBlocksBooleanField::DoStroke);

	if (!visible || (!doFill && !doStroke))
	{
		if (m_addedFillToService && m_pFillPrim != nullptr && m_rPrimitiveService != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pFillPrim);
			m_addedFillToService = false;
		}
		if (m_addedStrokeToService && m_pStrokePrim != nullptr && m_rPrimitiveService != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pStrokePrim);
			m_addedStrokeToService = false;
		}
		RemovePickable();
		return;
	}

	const Vec3 contentSize = m_rSceneNode->GetContentSize();
	const Vec3 contentBoxOffset = m_rSceneNode->GetContentBoxOffset();
	const Vec3 localScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
	const Quat localRotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local);
	const Vec3 localPos = m_rSceneNode->GetCalculatedPosition() + contentBoxOffset + Vec3(contentSize.x * 0.5f, contentSize.y * 0.5f, 0.0f);
	const Matrix34 localMat(localScale, localRotation, localPos);
	const Matrix34 previewMat(GetPreviewScene().GetTransform());
	const Matrix34 worldMat = previewMat * localMat;

	const float radius = std::min(contentSize.x, contentSize.y) * 0.5f;
	const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const EBuildingBlocks_StrokeAlignment::Enum strokeAlignment = m_rSceneNode->GetStrokeAlignmentAsEnum();

	const uint32 segments = static_cast<uint32>(std::max<int64>(4, m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(52))));
	const float startAngleDeg = m_rSceneNode->GetField(EBuildingBlocksNumberField::StartAngle);
	const float minProgressClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MinProgressClamp);
	const float maxProgressClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::MaxProgressClamp);
	const float progressValue = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(113));
	const float progress = clamp_tpl(minProgressClamp + progressValue * (maxProgressClamp - minProgressClamp), 0.0f, 1.0f);

	const float startAngleRad = DEG2RAD(startAngleDeg);
	const float endAngleRad = startAngleRad + progress * gf_PI2;
	const float nodeAlpha = m_rSceneNode->GetAlpha();
	const bool includeInGrounding = m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects);

	if (doFill)
	{
		if (m_pFillPrim == nullptr)
		{
			m_pFillPrim = new SPrimitiveRing();
		}
		if (m_pFillPrim != nullptr)
		{
			AddPrimToService(m_pFillPrim, m_addedFillToService);
			m_pFillPrim->SetSizeAndOrientation(worldMat, radius * 2.0f, radius * 2.0f);
			m_pFillPrim->m_uSegments = segments;
			m_pFillPrim->m_fInnerRadius = 0.0f;
			m_pFillPrim->m_fOuterRadius = radius;
			m_pFillPrim->m_fStartAngle = startAngleRad;
			m_pFillPrim->m_fEndAngle = endAngleRad;
			m_pFillPrim->SetColor(ComputeLinearScaledColor(m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor), nodeAlpha));
			m_pFillPrim->SetFlag(0x2u, m_usingRadialUVs);
			m_pFillPrim->SetFlag(0x4u, includeInGrounding);
		}
	}
	else if (m_addedFillToService && m_pFillPrim != nullptr && m_rPrimitiveService != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pFillPrim);
		m_addedFillToService = false;
	}

	if (doStroke)
	{
		if (m_pStrokePrim == nullptr)
		{
			m_pStrokePrim = new SPrimitiveRing();
		}
		if (m_pStrokePrim != nullptr)
		{
			AddPrimToService(m_pStrokePrim, m_addedStrokeToService);

			float innerRadius = radius;
			float outerRadius = radius;
			if (strokeAlignment == EBuildingBlocks_StrokeAlignment::Inside)
			{
				innerRadius = std::max(0.0f, radius - strokeWidth);
				outerRadius = radius;
			}
			else if (strokeAlignment == EBuildingBlocks_StrokeAlignment::Outside)
			{
				innerRadius = radius;
				outerRadius = radius + strokeWidth;
			}
			else
			{
				const float halfStroke = strokeWidth * 0.5f;
				innerRadius = std::max(0.0f, radius - halfStroke);
				outerRadius = radius + halfStroke;
			}

			m_pStrokePrim->SetSizeAndOrientation(worldMat, outerRadius * 2.0f, outerRadius * 2.0f);
			m_pStrokePrim->m_uSegments = segments;
			m_pStrokePrim->m_fInnerRadius = innerRadius;
			m_pStrokePrim->m_fOuterRadius = outerRadius;
			m_pStrokePrim->m_fStartAngle = startAngleRad;
			m_pStrokePrim->m_fEndAngle = endAngleRad;
			m_pStrokePrim->SetColor(ComputeLinearScaledColor(m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor), nodeAlpha));
			m_pStrokePrim->SetFlag(0x2u, m_usingRadialUVs);
			m_pStrokePrim->SetFlag(0x4u, includeInGrounding);
		}
	}
	else if (m_addedStrokeToService && m_pStrokePrim != nullptr && m_rPrimitiveService != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pStrokePrim);
		m_addedStrokeToService = false;
	}

	OnRefreshUVs();
	UpdatePrimitiveEffect();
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
