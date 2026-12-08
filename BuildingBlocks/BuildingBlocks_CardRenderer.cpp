#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CardRenderer.h"

#include "BuildingBlocks/BuildingBlocks_CardManager.h"
#include "BuildingBlocks/BuildingBlocks_CardSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Containers/CryTag.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryCore/Math/Cry_Matrix33.h>
#include <CryCore/Math/Cry_Matrix34.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryMath/Cry_Color.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderNode.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <cmath>

void CBuildingBlocks_CardRTTOwner::AddRenderNode(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial,
	bool isLight)
{
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	IRenderToTextureObject::SOverrideParams overrideParams;
	overrideParams.visualOverride.nSilhouettePriority = 0;
	overrideParams.visualOverride.bUseMaterialOverride = true;
	overrideParams.pMaterial = overrideMaterial;
	m_pRTTObject->MT_AddToIncludeList(&rRenderNode, &overrideParams);
	rRenderNode.SetRndFlags(rRenderNode.GetRndFlags() | 0x110u);

	if (isLight)
	{
		CBuildingBlocks_RenderToTextureOwnerBase::AddLight(m_pRTTObject);
	}
}

void CBuildingBlocks_CardRTTOwner::RemoveRenderNode(IRenderNode& rRenderNode, bool isLight)
{
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	m_pRTTObject->MT_RemoveFromIncludeList(&rRenderNode, nullptr);

	if (isLight)
	{
		CBuildingBlocks_RenderToTextureOwnerBase::RemoveLight(m_pRTTObject);
	}
}

void CBuildingBlocks_CardRTTOwner::UpdateMaterial(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial)
{
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	IRenderToTextureObject::SOverrideParams overrideParams;
	overrideParams.visualOverride.nSilhouettePriority = 0;
	overrideParams.visualOverride.bUseMaterialOverride = true;
	overrideParams.pMaterial = overrideMaterial;
	m_pRTTObject->MT_AddToIncludeList(&rRenderNode, &overrideParams);
}

float CBuildingBlocks_CardRTTOwner::GetRenderAspectRatio() const
{
	return 16.0f / 9.0f;
}

void CBuildingBlocks_CardRTTOwner::SetCamera(bool enable, float fov)
{
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	if (!enable)
	{
		m_pRTTObject->MT_UpdateCamera(nullptr);
		return;
	}

	const float halfFov = fov * 0.5f;
	const float distance = 1.0f / (std::tanf(halfFov) * 2.0f);
	const Matrix33_tpl<double> rotX = Matrix33_tpl<double>::CreateRotationX(static_cast<double>(gf_PI) * 0.5);
	const Matrix34_tpl<double> cameraMatrix(rotX, Vec3_tpl<double>(0.0, 0.0, static_cast<double>(-distance)));

	m_rttCamera.SetMatrixNoUpdate(cameraMatrix, gEnv->nMainFrameID);
	m_rttCamera.UpdateFrustum();
	m_rttCamera.SetFrustum(1920, 1080, fov, 0.02f, distance + 65536.0f, 1.0f);
	m_pRTTObject->MT_UpdateCamera(&m_rttCamera);
}

CBuildingBlocks_CardRenderer::CBuildingBlocks_CardRenderer(
	CBuildingBlocks_CardSceneNode& rCardNode,
	IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
	: CBuildingBlocks_BasePrimitiveRenderer(rCardNode, rPrimitiveService, true)
	, m_rCardNode(&rCardNode)
	, m_pRTTOwner(std::make_unique<CBuildingBlocks_CardRTTOwner>())
	, m_pPickableObject(nullptr)
	, m_pPrim(nullptr)
	, m_addedToService(false)
{
}

CBuildingBlocks_CardRenderer::~CBuildingBlocks_CardRenderer()
{
	RemovePrimsFromService();

	if (m_pRTTOwner != nullptr)
	{
		m_pRTTOwner->m_pRTTObject = nullptr;
	}
}

void CBuildingBlocks_CardRenderer::OnActivate()
{
	const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
	const char* const materialName = m_rPrimitiveService->GetDefaultMaterialName();
	m_slot = m_rPrimitiveService->AddSlot(materialName, sortViaPivot, false, true);

	m_pPrim = new SPrimitiveSegmentedQuad();
	if (m_pPrim != nullptr)
	{
		m_pPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
		m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
	}

	OnNodeRegistered();
	OnUpdate();
	OnRefreshUVs();
}

void CBuildingBlocks_CardRenderer::OnDeactivate()
{
	OnNodeUnregistered();
	RemovePrimsFromService();

	if (m_pPrim != nullptr)
	{
		delete m_pPrim;
		m_pPrim = nullptr;
	}

	m_rPrimitiveService->RemoveSlot(m_slot);
}

void CBuildingBlocks_CardRenderer::OnNodeRegistered()
{
	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rCardNode->GetEffectiveEnvironment();
	if (pEnvironment != nullptr && m_pRTTOwner != nullptr)
	{
		const SBuildingBlocks_PreviewSceneCardDef* const pCardSceneDef = SBuildingBlocks_PreviewSceneCardDef::GetInstance();
		const SBuildingBlocksPreviewSceneID previewSceneId(pCardSceneDef, m_pRTTOwner.get());
		pEnvironment->GetPreviewSceneService()->CreatePreviewScene(previewSceneId);

		bool enableRTTCamera = false;
		for (const CBuildingBlocks_SceneNode* pChild = m_rSceneNode->m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			const CBuildingBlocks_SceneNode* pTarget = pChild;
			if (pChild->GetWidgetType() == EBuildingBlocks_WidgetType::eWT_CardTexture)
			{
				pTarget = pChild->m_childNode;
			}
			if (pTarget != nullptr && pTarget->GetRendererType() == static_cast<EBuildingBlocks_RendererType::Enum>(3))
			{
				enableRTTCamera = true;
				break;
			}
		}

		m_rCardNode->m_useRTTCamera = enableRTTCamera;
		if (enableRTTCamera)
		{
			const float defaultFovRad = 5.0f * (gf_PI / 180.0f);
			m_pRTTOwner->SetCamera(true, defaultFovRad);
			if (IBuildingBlocksPreviewScene* const pScene = pEnvironment->GetPreviewSceneService()->FindPreviewScene(previewSceneId))
			{
				const float aspectRatio = m_pRTTOwner->GetRenderAspectRatio();
				const float paintScale = pCardSceneDef->m_paintScale;
				const QuatTS_tpl<double> sceneTransform(
					Quat_tpl<double>::CreateIdentity(),
					Vec3_tpl<double>(
						static_cast<double>(aspectRatio * -0.5f * paintScale),
						static_cast<double>(-0.5f * paintScale),
						0.0),
					static_cast<double>(paintScale) / 1080.0);
				pScene->SetBaseTransform(sceneTransform);
			}
		}
		else if (m_pRTTOwner->m_pRTTObject != nullptr)
		{
			m_pRTTOwner->m_pRTTObject->MT_UpdateCamera(nullptr);
		}
	}

	SyncGhostPrimCount();

	if (m_pPrim != nullptr && !m_addedToService)
	{
		m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrim);
		for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
		{
			if (pGhostPrim != nullptr)
			{
				m_rPrimitiveService->AddPrimitive(m_slot, *pGhostPrim);
			}
		}
		m_addedToService = true;

		if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
		{
			if (const IPrimitiveRenderNode* const pRenderNode = m_rPrimitiveService->GetRenderNode(m_slot))
			{
				SPickableCreate_RenderPrimitive createParams;
				createParams.m_solidType = EPickableSolidType::Primitive;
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
}

void CBuildingBlocks_CardRenderer::OnNodeUnregistered()
{
	RemovePrimsFromService();

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rCardNode->GetEffectiveEnvironment();
	if (pEnvironment != nullptr && m_pRTTOwner != nullptr)
	{
		const SBuildingBlocksPreviewSceneID previewSceneId(SBuildingBlocks_PreviewSceneCardDef::GetInstance(), m_pRTTOwner.get());
		pEnvironment->GetPreviewSceneService()->DestroyPreviewScene(previewSceneId);
	}
}

void CBuildingBlocks_CardRenderer::SyncGhostPrimCount()
{
	const int desiredCount = m_rCardNode->m_localGhostPrimCount > 0 ? m_rCardNode->m_localGhostPrimCount : 0;
	const size_t targetSize = static_cast<size_t>(desiredCount);

	while (m_ghostPrims.size() > targetSize)
	{
		SPrimitiveSegmentedQuad* const pBack = m_ghostPrims.back();
		m_ghostPrims.pop_back();
		if (pBack != nullptr)
		{
			if (m_addedToService)
			{
				m_rPrimitiveService->RemovePrimitive(m_slot, *pBack);
			}
			delete pBack;
		}
	}

	while (m_ghostPrims.size() < targetSize)
	{
		SPrimitiveSegmentedQuad* const pGhostPrim = new SPrimitiveSegmentedQuad();
		if (pGhostPrim != nullptr)
		{
			const char* const baseName = (m_rSceneNode != nullptr && m_rSceneNode->m_rDef != nullptr)
				? m_rSceneNode->m_rDef->m_name.c_str()
				: "unknown";
			CryStackStringT<char, 512> ghostName;
			ghostName.Format("%s %s", baseName, "(Ghost)");
			pGhostPrim->m_name = ghostName.c_str();
			pGhostPrim->SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
			if (m_addedToService)
			{
				m_rPrimitiveService->AddPrimitive(m_slot, *pGhostPrim);
			}
		}
		m_ghostPrims.push_back(pGhostPrim);
	}
}

void CBuildingBlocks_CardRenderer::PrepareUpdate()
{
	CBuildingBlocks_BasePrimitiveRenderer::PrepareUpdate();
	SyncGhostPrimCount();

	if (m_pRTTOwner != nullptr && m_rCardNode->m_useRTTCamera)
	{
		const float fovRad = (m_rCardNode->GetField(EBuildingBlocksNumberField::WindowCameraFOV) * gf_PI) / 180.0f;
		if (fovRad > 0.0f)
		{
			m_pRTTOwner->SetCamera(true, fovRad);
		}
	}
}

void CBuildingBlocks_CardRenderer::Update()
{
	CBuildingBlocks_BasePrimitiveRenderer::Update();
	OnUpdate();
	OnRefreshUVs();
}

void CBuildingBlocks_CardRenderer::OnUpdate()
{
	const bool visible = IsPrimVisible();
	if (m_pPrim == nullptr)
	{
		return;
	}

	m_pPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_Hidden), !visible);
	if (!visible)
	{
		for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
		{
			if (pGhostPrim != nullptr)
			{
				pGhostPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_Hidden), true);
			}
		}
		return;
	}

	UpdateQuad(*m_pPrim);

	const SPrimitiveColorN<4> baseColors = MakeColorF4();
	const Vec3_tpl<float> nodeSize = m_rCardNode->GetSize();
	const QuatTS_tpl<float> baseTransform = m_rCardNode->GetRenderTransform();

	for (size_t i = 0; i < m_ghostPrims.size(); ++i)
	{
		SPrimitiveSegmentedQuad* const pGhostPrim = m_ghostPrims[i];
		if (pGhostPrim == nullptr)
		{
			continue;
		}

		pGhostPrim->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_Hidden), false);

		const float stepIndex = static_cast<float>(i + 1);
		const float alphaMul = std::max(
			m_rCardNode->m_localGhostPrimAlphaClamp,
			std::powf(m_rCardNode->m_localGhostPrimAlphaFactor, stepIndex));
		const float scaleMul = std::powf(m_rCardNode->m_localGhostPrimScaleFactor, stepIndex);
		const float rearOffset = m_rCardNode->m_localGhostPrimRearOffset * stepIndex;

		UpdateQuad(*pGhostPrim);
		QuatTS_tpl<float> ghostTransform = baseTransform;
		ghostTransform.t += ghostTransform.q.GetColumn1() * (-rearOffset);
		ghostTransform.s *= scaleMul;
		pGhostPrim->m_transform = ghostTransform;
		pGhostPrim->m_vSize = nodeSize;

		for (int c = 0; c < 4; ++c)
		{
			pGhostPrim->m_col[c] = baseColors[c];
			pGhostPrim->m_col[c].a *= alphaMul;
		}
	}
}

void CBuildingBlocks_CardRenderer::OnRefreshUVs()
{
	if (m_pPrim == nullptr)
	{
		return;
	}

	Vec2_tpl<float> uvStart(0.0f, 0.0f);
	Vec2_tpl<float> uvSize(1.0f, 1.0f);
	if (const CBuildingBlocks_CardTextureElementSceneNode* const pTextureElement = m_rCardNode->GetTextureElement())
	{
		const Vec2_tpl<float> texPos = pTextureElement->GetPosition();
		const Vec2_tpl<float> texSize = pTextureElement->GetSize2D();
		uvStart = texPos;
		uvSize = texSize;
	}

	if (m_rCardNode->m_localFlipHorizontal)
	{
		uvStart.x += uvSize.x;
		uvSize.x = -uvSize.x;
	}
	if (m_rCardNode->m_localFlipVertical)
	{
		uvStart.y += uvSize.y;
		uvSize.y = -uvSize.y;
	}

	m_pPrim->m_vUvStart = uvStart;
	m_pPrim->m_vUvSize = uvSize;

	for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
	{
		if (pGhostPrim != nullptr)
		{
			pGhostPrim->m_vUvStart = uvStart;
			pGhostPrim->m_vUvSize = uvSize;
		}
	}
}

void CBuildingBlocks_CardRenderer::DebugGUI_OnDraw(IDebugGUI& rDebugGUI)
{
	CBuildingBlocks_BasePrimitiveRenderer::DebugGUI_OnDraw(rDebugGUI);
	RenderDebugHelpers(rDebugGUI);
}

void CBuildingBlocks_CardRenderer::RenderDebugHelpers(IDebugGUI& rDebugGUI)
{
	(void)rDebugGUI;

	if (m_rCardNode == nullptr)
	{
		return;
	}

	if (gEnv == nullptr || gEnv->pRenderer == nullptr)
	{
		return;
	}

	if (IRenderAuxGeom* const pAux = gEnv->pRenderer->GetIRenderAuxGeom())
	{
		const QuatTS_tpl<float> worldTransform = m_rCardNode->GetWorldTransform();
		const Vec3_tpl<float> halfSize(
			m_rCardNode->GetSize().x * 0.5f,
			0.0f,
			m_rCardNode->GetSize().y * 0.5f);
		const AABB localBounds(-halfSize, halfSize);
		pAux->DrawAABB(localBounds, Matrix34_tpl<float>(worldTransform), false, ColorB(0, 255, 255, 255), eBBD_Faceted);
	}
}

Vec2i CBuildingBlocks_CardRenderer::GetLastRequestedResolution() const
{
	Vec2i resolution(0, 0);
	if (m_pRTTOwner != nullptr)
	{
		if (const IRenderToTextureObject* const pRTTO = m_pRTTOwner->GetRenderToTextureObject())
		{
			pRTTO->MT_GetLastRequestedResolution(resolution);
		}
	}
	return resolution;
}

void CBuildingBlocks_CardRenderer::RemovePrimsFromService()
{
	if (!m_addedToService)
	{
		return;
	}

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

	for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
	{
		if (pGhostPrim != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *pGhostPrim);
			delete pGhostPrim;
		}
	}
	m_ghostPrims.clear();

	if (m_pPrim != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrim);
	}

	m_addedToService = false;
}
