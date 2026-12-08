#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_SlicePrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SliceSceneNode.h"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryTag.h>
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
	constexpr float s_kSliceRTTPadding = -1.0f;
	static float s_kSliceRTTSizing = 0.0f;
}

CBuildingBlocks_SlicePrimitiveRenderer::CBuildingBlocks_SlicePrimitiveRenderer(
	CBuildingBlocks_SliceSceneNode& rSliceNode,
	IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
	: CBuildingBlocks_BasePrimitiveRenderer(
		rSliceNode,
		rPrimitiveService,
		!rSliceNode.GetField(static_cast<EBuildingBlocksBooleanField::Enum>(59)))
	, m_rSliceNode(&rSliceNode)
	, m_pPrim(nullptr)
	, m_pPickableObject(nullptr)
	, m_addedToService(false)
{
}

void CBuildingBlocks_SlicePrimitiveRenderer::Update()
{
	const uint64 dirtyFlags = m_rSceneNode->GetDirtyFlags();
	if ((dirtyFlags & 0x80000ull) != 0)
	{
		m_pPrim->SetFlag(0x10u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(58)));
		m_pPrim->SetFlag(0x20u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(57)));
		m_pPrim->m_fConstantScale = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(100));
	}

	if ((dirtyFlags & 0x115ull) != 0)
	{
		if (!IsPrimVisible())
		{
			RemovePrimFromService();
			return;
		}

		if (!m_addedToService && m_pPrim != nullptr)
		{
			m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrim);
			m_addedToService = true;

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
					createParams.m_rPrim = m_pPrim;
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

		UpdatePrimitiveEffect();

		Vec2 readPos(0.0f, 0.0f);
		Vec2 readSize(0.0f, 0.0f);
		Vec3 hostSize = m_rSceneNode->GetSize();

		const CSlicerBase* const pSlicer = m_rSliceNode->GetSlicer();
		if (pSlicer == nullptr || !pSlicer->GetSlicerQuad(readPos, readSize) || readSize.x < 1.0f || readSize.y < 1.0f)
		{
			m_pPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_InvalidSlice), true);
			return;
		}

		m_pPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_InvalidSlice), false);
		m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(39)));

		if (m_pPrim != nullptr)
		{
			Vec3 translation = m_rSceneNode->GetCalculatedPosition();
			IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetEnvironment();
			if (pEnv != nullptr && pEnv->GetRTTOwner() != nullptr)
			{
				readPos.x += s_kSliceRTTPadding;
				readPos.y += s_kSliceRTTPadding;
				readSize.x += s_kSliceRTTSizing;
				readSize.y += s_kSliceRTTSizing;

				const float maxTexWidth = pEnv->GetHostAspectRatio() * 1080.0f * 0.999f;
				const float invMaxWidth = maxTexWidth > 0.0f ? (1.0f / maxTexWidth) : 1.0f;
				if (readSize.x + readPos.x > maxTexWidth)
				{
					const float clampedWidth = maxTexWidth - readPos.x;
					hostSize.x = (clampedWidth * hostSize.x) / readSize.x;
					readSize.x = clampedWidth;
				}

				constexpr float kMaxTexHeight = 1078.92f;
				if (readSize.y + readPos.y > kMaxTexHeight)
				{
					const float clampedHeight = kMaxTexHeight - readPos.y;
					hostSize.y = (clampedHeight * hostSize.y) / readSize.y;
					readSize.y = clampedHeight;
				}

				if (readPos.x < 0.0f)
				{
					const float shift = (hostSize.x * readPos.x) / readSize.x;
					readSize.x += readPos.x;
					translation.x -= shift;
					hostSize.x += shift;
					readPos.x = 0.0f;
				}

				if (readPos.y < 0.0f)
				{
					const float shift = (hostSize.y * readPos.y) / readSize.y;
					readSize.y += readPos.y;
					translation.y -= shift;
					hostSize.y += shift;
					readPos.y = 0.0f;
				}

				constexpr float kInvTexHeight = 1.0f / 1078.92f;
				m_pPrim->m_vUvStart.x = readPos.x * invMaxWidth;
				m_pPrim->m_vUvStart.y = readPos.y * kInvTexHeight;
				m_pPrim->m_vUvSize.x = readSize.x * invMaxWidth;
				m_pPrim->m_vUvSize.y = readSize.y * kInvTexHeight;
			}

			if (hostSize.x > 0.0f && hostSize.y > 0.0f)
			{
				const Vec3 scale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
				const Quat rotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local);
				const Matrix34 matNode(scale, rotation, translation);
				const QuatTS_tpl<double>& sceneTransform = GetPreviewScene().GetTransform();
				const Matrix34 matPreview(sceneTransform);
				const Matrix34 matScene = matPreview * matNode;

				if (m_rSceneNode->m_appliedRadialTransform == 0.0f
					&& m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(114)) == 0.0f)
				{
					SetupSimpleQuadTransform(*m_pPrim, matScene, hostSize, 0.0f, 1.0f);
				}
				else
				{
					const EBuildingBlocks_CurvatureAxis::Enum curvatureAxis = m_rSceneNode->GetRootCurvatureAxisAsEnum();
					const CBuildingBlocks_SceneNode* pRadialSource = m_rSceneNode;
					if (pRadialSource->GetField(static_cast<EBuildingBlocksNumberField::Enum>(114)) == 0.0f)
					{
						while (pRadialSource->m_parentNode != nullptr)
						{
							pRadialSource = pRadialSource->m_parentNode;
							if (pRadialSource->GetField(static_cast<EBuildingBlocksNumberField::Enum>(114)) != 0.0f)
							{
								break;
							}
						}
					}
					const int64 radialSubdivisions = pRadialSource->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(34));
					const float clampedRatio = std::min(std::max(m_rSceneNode->m_appliedRadialTransformRatio, 0.0f), 1.0f);
					const float slantFactor = m_rSceneNode->GetRootConicSlantFactor();
					const float segmentCountF = std::max(
						2.0f,
						std::ceil(static_cast<float>(static_cast<uint8>(radialSubdivisions)) * clampedRatio) + 1.0f);
					const size_t segments = static_cast<size_t>(segmentCountF);
					SetupCurvedQuadTransform(*m_pPrim, matScene, hostSize, curvatureAxis, segments, slantFactor, 0.0f, 1.0f);
				}

				m_pPrim->SetFlag(0x4u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(55)));
				m_pPrim->SetFlag(0x8u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(56)));
				m_pPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_ClippedHost), false);
				m_pPrim->SetColor(MakeColorF1());
			}
			else
			{
				m_pPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_ClippedHost), true);
			}
		}
	}

	if ((dirtyFlags & 0x40000ull) != 0)
	{
		m_rPrimitiveService->SetSlotInterference(
			m_slot,
			m_rSceneNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect));
	}
}

void CBuildingBlocks_SlicePrimitiveRenderer::OnActivate()
{
	if (m_pPrim != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pPrim == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SlicePrimitiveRenderer.cpp:155;[BuildingBlocks] : %s Already created primitive",
			"CBuildingBlocks_SlicePrimitiveRenderer::OnActivate");
	}

	m_pPrim = new SPrimitiveSegmentedQuad();
	if (m_pPrim != nullptr)
	{
		m_pPrim->m_vUvStart = Vec2(0.0f, 0.0f);
		m_pPrim->m_vUvSize = Vec2(1.0f, 1.0f);
		m_pPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
		m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(39)));
	}

	m_slot = m_rPrimitiveService->AddSlot(
		m_rSliceNode->m_rSliceDef->m_materialName.c_str(),
		m_rSceneNode->m_rDef->m_layer,
		GetPreviewScene(),
		m_useUniqueSlot,
		RuntimeImageSource::UserInterface,
		0u,
		m_rSceneNode->DoesSortViaPivot(),
		true);
}

void CBuildingBlocks_SlicePrimitiveRenderer::OnDeactivate()
{
	RemovePrimFromService();
	delete m_pPrim;
	m_pPrim = nullptr;
	delete m_pPickableObject;
	m_pPickableObject = nullptr;
	m_rPrimitiveService->RemoveSlot(m_slot);
}

void CBuildingBlocks_SlicePrimitiveRenderer::RemovePrimFromService()
{
	if (m_addedToService && m_pPrim != nullptr)
	{
		if (m_pPickableObject != nullptr)
		{
			if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
			{
				pNodePickable->SetParent(nullptr);
			}
			m_rPrimitiveService->RemovePickable(m_slot, *m_pPickableObject);
			delete m_pPickableObject;
			m_pPickableObject = nullptr;
		}
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrim);
		m_addedToService = false;
	}
}
