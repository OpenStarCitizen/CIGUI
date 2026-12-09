#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CardRenderer.h"

#include "BuildingBlocks/BuildingBlocks_CardManager.h"
#include "BuildingBlocks/BuildingBlocks_CardSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryCore/Math/Cry_Matrix33.h>
#include <CryCore/Math/Cry_Matrix34.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Color.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderNode.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>
#include <algorithm>
#include <cmath>
#include <cstring>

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
	m_pPrim = new SPrimitiveSegmentedQuad();
	if (m_pPrim != nullptr)
	{
		m_pPrim->m_vUvStart = Vec2_tpl<float>(0.0f, 0.0f);
		m_pPrim->m_vUvSize = Vec2_tpl<float>(1.0f, 1.0f);
		m_pPrim->SetColor(MakeColorF4());
		m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));

		const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
		const uint32 textureGroup = m_rCardNode->m_currentTextureGroup;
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
			textureGroup,
			sortViaPivot,
			true);
		m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrim);
		m_pPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
		m_rPrimitiveService->SetSlotInterference(
			m_slot,
			m_rSceneNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect));
	}

	m_ghostPrims.reserve(static_cast<size_t>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::GhostPrimCount)));
}

void CBuildingBlocks_CardRenderer::OnDeactivate()
{
	for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
	{
		if (pGhostPrim != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *pGhostPrim);
			delete pGhostPrim;
		}
	}
	m_ghostPrims.clear();
	m_ghostPrims.shrink_to_fit();
}

void CBuildingBlocks_CardRenderer::OnNodeRegistered()
{
	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rCardNode->GetProxyEnvironment();
	if (pEnvironment != nullptr && m_pRTTOwner != nullptr)
	{
		const SBuildingBlocks_PreviewSceneCardDef* const pCardSceneDef = SBuildingBlocks_PreviewSceneCardDef::GetInstance();
		const SBuildingBlocksPreviewSceneID previewSceneId(pCardSceneDef, m_pRTTOwner.get());
		pEnvironment->GetPreviewSceneService()->CreatePreviewScene(previewSceneId);

		bool enableRTTCamera = false;
		if (CBuildingBlocks_SceneNode* pChild = m_rSceneNode->m_childNode)
		{
			if (pChild->GetWidgetType() != EBuildingBlocks_WidgetType::eWT_CardTexture
				|| (pChild = pChild->m_childNode) != nullptr)
			{
				while (pChild != nullptr)
				{
					if (pChild->GetRendererType() == static_cast<EBuildingBlocks_RendererType::Enum>(3))
					{
						enableRTTCamera = true;
						break;
					}
					pChild->ForEachChild(
						[&enableRTTCamera](CBuildingBlocks_SceneNode* pSubChild) -> bool
						{
							if (pSubChild->GetRendererType() == static_cast<EBuildingBlocks_RendererType::Enum>(3))
							{
								enableRTTCamera = true;
								return false;
							}
							return true;
						},
						true);
					if (enableRTTCamera)
					{
						break;
					}
					pChild = pChild->m_siblingNode;
				}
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

	if (m_pPrim != nullptr)
	{
		SyncGhostPrimCount();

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
	if (IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rCardNode->GetProxyEnvironment())
	{
		if (m_pRTTOwner != nullptr)
		{
			const SBuildingBlocksPreviewSceneID previewSceneId(SBuildingBlocks_PreviewSceneCardDef::GetInstance(), m_pRTTOwner.get());
			pEnvironment->GetPreviewSceneService()->DestroyPreviewScene(previewSceneId);
		}
	}

	m_rCardNode->UnregisterChildRenderers();

	if (m_pPrim != nullptr)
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
	}

	m_rPrimitiveService->RemoveSlot(m_slot);

	if (m_pPrim != nullptr)
	{
		delete m_pPrim;
		m_pPrim = nullptr;
	}
}

void CBuildingBlocks_CardRenderer::SyncGhostPrimCount()
{
	const int64 desiredCount = m_rSceneNode->GetField(EBuildingBlocksIntegerField::GhostPrimCount);
	const size_t targetSize = desiredCount > 0 ? static_cast<size_t>(desiredCount) : 0u;

	if (targetSize <= m_ghostPrims.size())
	{
		while (m_ghostPrims.size() > targetSize)
		{
			SPrimitiveSegmentedQuad* const pBack = m_ghostPrims.back();
			if (pBack != nullptr)
			{
				m_rPrimitiveService->RemovePrimitive(m_slot, *pBack);
				delete pBack;
			}
			m_ghostPrims.pop_back();
		}
	}
	else
	{
		const SPrimitiveColorN<4> colBackground = MakeColorF4();
		m_ghostPrims.reserve(targetSize);

		for (size_t i = m_ghostPrims.size(); i < targetSize; ++i)
		{
			SPrimitiveSegmentedQuad* const pGhostPrim = new SPrimitiveSegmentedQuad();
			if (pGhostPrim != nullptr)
			{
				pGhostPrim->SetColor(colBackground);
				pGhostPrim->SetFlag(0x80u, false);
				const char* const baseName = (m_rSceneNode != nullptr && m_rSceneNode->m_rDef != nullptr)
					? m_rSceneNode->m_rDef->m_name.c_str()
					: "unknown";
				pGhostPrim->m_name.Format("%s %s", baseName, "(Ghost)");
				m_rPrimitiveService->AddPrimitive(m_slot, *pGhostPrim);
				m_ghostPrims.push_back(pGhostPrim);
			}
		}
	}
}

void CBuildingBlocks_CardRenderer::PrepareUpdate()
{
	if (g_pCIGUICVars->ui_buildingBlocks.enableHelpers != 0)
	{
		RenderDebugHelpers();
	}

	if (m_rCardNode->HasProcessPreparePhase(0x80u))
	{
		if (IBuildingBlocksCanvasEnvironment* const pEnv = m_rCardNode->GetProxyEnvironment())
		{
			if (IBuildingBlocksCardManager* const pCardManager = pEnv->GetCardManager())
			{
				pCardManager->MarkForRepacking(m_rCardNode->m_currentTextureGroup);
			}
		}
	}
}

void CBuildingBlocks_CardRenderer::Update()
{
	if (m_rSceneNode->IsDirty(0x100194uLL))
	{
		const bool visible = IsPrimVisible();
		if (visible)
		{
			if (m_pPrim != nullptr && m_pPrim->IsHidden())
			{
				m_pPrim->SetHiddenFlag(0u, false);
			}
			for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
			{
				if (pGhostPrim != nullptr && pGhostPrim->IsHidden())
				{
					pGhostPrim->SetHiddenFlag(0u, false);
				}
			}

			if (m_pPrim != nullptr)
			{
				if (m_rSceneNode->IsDirty(0x100000uLL))
				{
					const float constantScale = m_rSceneNode->GetField(EBuildingBlocksNumberField::PrimitiveConstantScale);
					const bool facingCamera = m_rSceneNode->GetField(EBuildingBlocksBooleanField::PrimitiveIsFacingCamera);
					const bool hasPerspective = m_rSceneNode->GetField(EBuildingBlocksBooleanField::PrimitiveHasPerspective);

					SyncGhostPrimCount();

					m_pPrim->SetFlag(0x10u, facingCamera);
					m_pPrim->SetFlag(0x20u, hasPerspective);
					m_pPrim->m_fConstantScale = constantScale;

					for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
					{
						if (pGhostPrim != nullptr)
						{
							pGhostPrim->SetFlag(0x10u, facingCamera);
							pGhostPrim->SetFlag(0x20u, hasPerspective);
							pGhostPrim->m_fConstantScale = constantScale;
						}
					}
				}

				const Matrix34_tpl<float> localMat = Matrix34_tpl<float>::Create(
					m_rSceneNode->m_cachedScale,
					m_rSceneNode->m_cachedRotation,
					m_rSceneNode->m_cachedTranslation);
				CRY_ASSERT_MESSAGE(m_pPreviewScene, "[BuildingBlocks] : Accessing scene before assigned");

				const Matrix34_tpl<float> matScene = Matrix34_tpl<float>(m_pPreviewScene->GetSceneTransform()) * localMat;
				const SPrimitiveColorN<4> colBackground = MakeColorF4();
				const Vec3_tpl<float> size = m_rSceneNode->GetSize();

				const Vec3_tpl<float> cardSize = m_rCardNode->GetSize();
				const float scaledDiffX = std::round((cardSize.x - m_rCardNode->m_postTransformSizeOffset.x) * m_rCardNode->m_pxPerMeter);
				const float scaledDiffY = std::round((cardSize.y - m_rCardNode->m_postTransformSizeOffset.y) * m_rCardNode->m_pxPerMeter);
				const bool useSideOrientation = scaledDiffX < scaledDiffY;

				const float appliedRadial = (m_rSceneNode->m_appliedRadialTransform != 0.0f)
					? m_rSceneNode->m_appliedRadialTransform
					: m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
				const bool isCurved = appliedRadial != 0.0f;

				const bool ghostPrimRearOffset = m_rSceneNode->GetField(EBuildingBlocksBooleanField::GhostPrimRearOffset);
				const bool flipH = m_rSceneNode->GetField(EBuildingBlocksBooleanField::PrimitiveFlipHorizontal);
				const bool flipV = m_rSceneNode->GetField(EBuildingBlocksBooleanField::PrimitiveFlipVertical);
				const float primaryOffset = ghostPrimRearOffset ? 0.0f : size.z;

				EBuildingBlocks_CurvatureAxis::Enum curvatureAxis = static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2);
				size_t vertexPairs = 0u;
				float conicSlantFactor = 0.0f;

				if (isCurved)
				{
					curvatureAxis = m_rSceneNode->GetRootCurvatureAxisAsEnum();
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
					const float clampedRatio = (m_rSceneNode->m_appliedRadialTransformRatio >= 0.0f)
						? std::min(m_rSceneNode->m_appliedRadialTransformRatio, 1.0f)
						: 0.0f;
					conicSlantFactor = m_rSceneNode->GetRootConicSlantFactor();
					const float vertexPairsF = std::max(
						2.0f,
						std::ceil(static_cast<float>(static_cast<uint8>(radialSubdivisions)) * clampedRatio) + 1.0f);
					vertexPairs = static_cast<size_t>(vertexPairsF);

					SetupCurvedQuadTransform(
						*m_pPrim,
						matScene,
						size,
						curvatureAxis,
						vertexPairs,
						conicSlantFactor,
						primaryOffset,
						1.0f);
				}
				else
				{
					SetupSimpleQuadTransform(*m_pPrim, matScene, size, primaryOffset, 1.0f);
				}

				m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
				m_pPrim->SetFlag(1u, useSideOrientation);
				m_pPrim->SetFlag(4u, flipH);
				m_pPrim->SetFlag(8u, flipV);
				m_pPrim->SetColor(colBackground);

				if (!m_ghostPrims.empty())
				{
					const float ghostCountF = static_cast<float>(m_ghostPrims.size());
					const float alphaStep = m_rSceneNode->GetField(EBuildingBlocksNumberField::GhostPrimAlphaFactor) / ghostCountF;
					const float alphaClamp = m_rSceneNode->GetField(EBuildingBlocksNumberField::GhostPrimAlphaClamp);
					const float scaleStep = (m_rSceneNode->GetField(EBuildingBlocksNumberField::GhostPrimScaleFactor) - 1.0f) / ghostCountF;

					for (size_t i = 0; i < m_ghostPrims.size(); ++i)
					{
						SPrimitiveSegmentedQuad* const pGhostPrim = m_ghostPrims[i];
						if (pGhostPrim == nullptr)
						{
							continue;
						}

						const float stepF = static_cast<float>(i + 1u);
						const float ratio = stepF / ghostCountF;
						const float ghostOffset = ghostPrimRearOffset
							? (ratio * size.z)
							: (size.z - ratio * size.z);
						const float ghostSizeScalar = 1.0f + stepF * scaleStep;
						const float ghostAlphaMul = (1.0f - stepF * alphaStep) * alphaClamp;

						SPrimitiveColorN<4> ghostPrimCol = colBackground;
						for (int k = 0; k < 4; ++k)
						{
							ghostPrimCol.m_values[k].a *= ghostAlphaMul;
						}

						if (isCurved)
						{
							SetupCurvedQuadTransform(
								*pGhostPrim,
								matScene,
								size,
								curvatureAxis,
								vertexPairs,
								conicSlantFactor,
								ghostOffset,
								ghostSizeScalar);
						}
						else
						{
							SetupSimpleQuadTransform(
								*pGhostPrim,
								matScene,
								size,
								ghostOffset,
								ghostSizeScalar);
						}

						pGhostPrim->SetFlag(1u, useSideOrientation);
						pGhostPrim->SetFlag(4u, flipH);
						pGhostPrim->SetFlag(8u, flipV);
						pGhostPrim->SetColor(ghostPrimCol);
					}
				}
			}
		}
		else
		{
			if (m_pPrim != nullptr && !m_pPrim->IsHidden())
			{
				m_pPrim->SetHiddenFlag(0u, true);
			}
			for (SPrimitiveSegmentedQuad* const pGhostPrim : m_ghostPrims)
			{
				if (pGhostPrim != nullptr && !pGhostPrim->IsHidden())
				{
					pGhostPrim->SetHiddenFlag(0u, true);
				}
			}
		}
	}

	if (m_rSceneNode->IsDirty(0x40000uLL))
	{
		m_rPrimitiveService->SetSlotInterference(
			m_slot,
			m_rSceneNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect));
	}
}

void CBuildingBlocks_CardRenderer::RenderDebugHelpers()
{
	const IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment();
	if (pEnv == nullptr || !DebugGUI_ShouldDebugDrawEntity(pEnv->GetHostPtr()) || !m_rSceneNode->ShouldRenderDebug())
	{
		return;
	}

	if (m_pPrim == nullptr || m_pPrim->IsHidden())
	{
		return;
	}

	const char* const entityFilterCVar = g_pCIGUICVars->ui_buildingBlocks.entityFilter;
	if (entityFilterCVar != nullptr && *entityFilterCVar != '\0')
	{
		CryStringT<char> entityFilter(entityFilterCVar);
		CryStringT<char> entityName(m_rPrimitiveService->GetEntity()->GetName());
		entityFilter.MakeLower();
		entityName.MakeLower();
		if (std::strstr(entityName.c_str(), entityFilter.c_str()) == nullptr)
		{
			return;
		}
	}

	const IBuildingBlocksPreviewScene* const pPreviewScene = GetPreviewScene();
	if (pPreviewScene->IsRenderToTexture())
	{
		return;
	}

	const QuatTS_tpl<double> qSceneTransform(pPreviewScene->GetSceneTransform());
	const Vec3_tpl<float> pivot = m_rSceneNode->GetPivot();
	const Vec3_tpl<float> size = m_rSceneNode->GetSize();
	const Matrix34_tpl<float> nodeMat = Matrix34_tpl<float>::Create(
		m_rSceneNode->m_cachedScale,
		m_rSceneNode->m_cachedRotation,
		m_rSceneNode->m_cachedTranslation);

	const Vec3_tpl<double> sceneCenter = qSceneTransform * Vec3_tpl<double>(nodeMat.TransformPoint(Vec3_tpl<float>(size.x * 0.5f, size.y * 0.5f, 0.0f)));
	const Vec3_tpl<double> scenePivot = qSceneTransform * Vec3_tpl<double>(nodeMat.TransformPoint(Vec3_tpl<float>(size.x * pivot.x, size.y * pivot.y, size.z * pivot.z)));
	const Quat_tpl<double> sceneRot = qSceneTransform.q * Quat_tpl<double>(m_rSceneNode->m_cachedRotation);

	if (const IEntity* const pHostEntity = m_rPrimitiveService->GetEntity())
	{
		const QuatTS_tpl<double> qHostTransform = pHostEntity->GetPosRotScale(0, 0, false);
		const Quat_tpl<double> worldRot = qHostTransform.q * sceneRot;
		const double worldScale = qHostTransform.s * qSceneTransform.s;

		if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 1) != 0)
		{
			OBB_tpl<float> obb;
			obb.m33 = Matrix33_tpl<float>(IDENTITY);
			obb.h = Vec3_tpl<float>(size.x * 0.5f, size.y * 0.5f, size.z * 0.5f);
			obb.c = Vec3_tpl<float>(0.0f, 0.0f, size.z * 0.5f);

			const QuatTS_tpl<double> obbQTS(worldRot, qHostTransform * sceneCenter, worldScale);
			const Matrix34_tpl<double> matOBB(obbQTS);
			gEnv->pRenderer->GetIRenderAuxGeom()->DrawOBB(obb, matOBB, false, ColorB(0xFF0000FFu), eBBD_Faceted, -1);
		}

		if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 2) != 0)
		{
			const QuatT_tpl<double> orientQT(worldRot, qHostTransform * scenePivot);
			const float orientLength = static_cast<float>(static_cast<double>(std::min(size.x, size.y) * 0.25f) * worldScale);
			gEnv->pRenderer->GetIRenderAuxGeom()->DrawOrientation(orientQT, orientLength, false, -1);
		}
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
