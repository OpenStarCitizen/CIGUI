#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_WindowRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_WindowSceneNode.h"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/CigSTL.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Matrix34.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <CrySystem/IDebugGUI.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <algorithm>
#include <cmath>

CBuildingBlocks_WindowRendererRTTOwner::CBuildingBlocks_WindowRendererRTTOwner(
	IEntityComponentUIRenderToTexture* rService,
	float fov,
	bool isStatic,
	IRenderToTextureObject::ERenderType renderType,
	const DataCoreRecordRef<SGrabCameraControlParams>& pGrabCameraControlParams,
	IBuildingBlocksFlashService* pFlashService,
	const STag* pickableTag,
	const char* pName)
	: m_rService(rService)
	, m_pickableTag(*pickableTag)
	, m_isStatic(isStatic)
{
	m_renderNodes.reserve(8);
	m_pRTTObject = m_rService->RequestPooledRTTObject(pName);
	if (m_pRTTObject != nullptr)
	{
		const float clampedFov = std::min(180.0f, std::max(1.0f, fov));
		SetCameraParams((clampedFov * gf_PI) / 180.0f);

		m_pRTTObject->MT_SetRenderFlags(184314u);
		m_pRTTObject->MT_UpdateRenderType(renderType);
		m_pRTTObject->MT_UpdateRenderSunLightFlag(false);
		m_pRTTObject->MT_UpdateStreamingActive(false);
		m_pRTTObject->MT_SetAspectRatio(16.0f / 9.0f);
		m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eRequiresZoneQuery, false);
		m_pRTTObject->MT_UpdateRenderSkyBoxFlag(false);
		m_pRTTObject->MT_UpdateRenderIgnoreFlags(406847744u);
		m_pRTTObject->MT_UpdateCamera(&m_rttCamera);

		if (pFlashService != nullptr)
		{
			m_pCachedFlashPlayerWrapper = pFlashService->GetFlashPlayerWrapper();
		}

		if (isStatic)
		{
			m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eStaticContent, true);
			m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eTriggerStaticRenderUpdate, true);
		}

		if (const SGrabCameraControlParams* const pParams = pGrabCameraControlParams.GetRootStruct())
		{
			m_grabCameraRotate = true;
			m_grabCameraResponsiveness = pParams->m_cameraGrabResponsiveness;
			m_pGrabCameraController = std::make_unique<CGrabCameraController>(pParams);
			m_isGrabbableOutOfBounds = pParams->m_isGrabbableOutOfBounds;
			m_grabRotationMode = pParams->m_grabRotationMode;
		}
		else
		{
			m_grabCameraRotate = false;
		}

		m_initializedRenderType = renderType;
	}
}

void CBuildingBlocks_WindowRendererRTTOwner::AddRenderNode(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial,
	bool isLight)
{
	m_renderNodeAddedTimestamp = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_UI);
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	if (!stl::push_back_unique(m_renderNodes, &rRenderNode))
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] AddRenderNode : Node already added");
		return;
	}

	const EERType renderNodeType = rRenderNode.GetRenderNodeType();
	if (renderNodeType != eERType_UIPaint && renderNodeType != eERType_UIPrimitives)
	{
		m_pRTTObject->MT_SetUseStaticStartupFrames(true);
	}

	rRenderNode.SetRndFlags(rRenderNode.GetRndFlags() | 0x110u);

	IRenderToTextureObject::SOverrideParams overrideParams;
	overrideParams.visualOverride.nSilhouettePriority = 0;
	overrideParams.visualOverride.bUseMaterialOverride = true;
	overrideParams.pMaterial = overrideMaterial;
	m_pRTTObject->MT_AddToIncludeList(&rRenderNode, &overrideParams);

	if (isLight)
	{
		++m_numberOfActiveLights;
		const IRenderToTextureObject::ERenderType activeType = (m_numberOfActiveLights != 0 && m_initializedRenderType == IRenderToTextureObject::eForward)
			? IRenderToTextureObject::eTiledForward
			: m_initializedRenderType;
		m_pRTTObject->MT_UpdateRenderType(activeType);
	}
}

void CBuildingBlocks_WindowRendererRTTOwner::RemoveRenderNode(IRenderNode& rRenderNode, bool isLight)
{
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	const std::vector<IRenderNode*>::iterator it = std::find(m_renderNodes.begin(), m_renderNodes.end(), &rRenderNode);
	if (it == m_renderNodes.end())
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] RemoveRenderNode : Node already removed");
		return;
	}

	m_renderNodes.erase(it);
	m_pRTTObject->MT_RemoveFromIncludeList(&rRenderNode, nullptr);

	if (m_isStatic)
	{
		m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eTriggerStaticRenderUpdate, true);
	}

	if (isLight)
	{
		CBuildingBlocks_RenderToTextureOwnerBase::RemoveLight(m_pRTTObject);
	}

	if (m_pRTTObject->MT_GetIncludeListSize() == 0)
	{
		m_pRTTObject->MT_SetUseStaticStartupFrames(false);
	}
}

void CBuildingBlocks_WindowRendererRTTOwner::UpdateMaterial(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial)
{
	if (m_pRTTObject == nullptr)
	{
		return;
	}

	if (std::find(m_renderNodes.begin(), m_renderNodes.end(), &rRenderNode) == m_renderNodes.end())
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] UpdateMaterial : Node not found");
		return;
	}

	IRenderToTextureObject::SOverrideParams overrideParams;
	overrideParams.visualOverride.nSilhouettePriority = 0;
	overrideParams.visualOverride.bUseMaterialOverride = true;
	overrideParams.pMaterial = overrideMaterial;
	m_pRTTObject->MT_AddToIncludeList(&rRenderNode, &overrideParams);
}

float CBuildingBlocks_WindowRendererRTTOwner::GetRenderAspectRatio() const
{
	return m_aspectRatio;
}

const char* CBuildingBlocks_WindowRendererRTTOwner::DebugGUI_GetRTTOName() const
{
	if (m_pRTTObject != nullptr)
	{
		return m_pRTTObject->MT_GetName();
	}
	return "<none>";
}

void CBuildingBlocks_WindowRendererRTTOwner::SetCameraParams(float fovRad)
{
	m_fov = fovRad;
	const float camDist = 1.0f / (2.0f * std::tan(fovRad * 0.5f));
	const Quat_tpl<double> camRot = Quat_tpl<double>::CreateRotationX(static_cast<double>(gf_PI) * 0.5);
	const QuatT_tpl<double> transform(camRot, Vec3_tpl<double>(0.0, 0.0, -static_cast<double>(camDist)));
	const Matrix34_tpl<double> mat(transform);

	m_rttCamera.SetMatrixNoUpdate(mat, gEnv->_real_nMainFrameID);
	m_rttCamera.UpdateFrustum();
	m_rttCamera.SetFrustum(1920, 1080, m_fov, 0.02f, camDist + 65536.0f, 1.0f);

	if (m_pGrabCameraController != nullptr)
	{
		m_pGrabCameraController->SetOrientation(transform);
	}

	if (m_pRTTObject != nullptr)
	{
		m_pRTTObject->MT_UpdateCamera(&m_rttCamera);
	}
}

bool CBuildingBlocks_WindowRendererRTTOwner::GetPickableIsActive() const
{
	return m_pRTTObject != nullptr;
}

float CBuildingBlocks_WindowRendererRTTOwner::GetPickableAspectRatio() const
{
	return m_aspectRatio;
}

void CBuildingBlocks_WindowRendererRTTOwner::ApplyCameraRotation(const Quat_tpl<double>& modRot)
{
	if (m_pGrabCameraController != nullptr)
	{
		m_isUpdatingForCameraRotation = true;
		m_cachedFrameTime = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		m_pGrabCameraController->ApplyCameraRotation(modRot);
	}
}

void CBuildingBlocks_WindowRendererRTTOwner::SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance)
{
	if (m_pGrabCameraController != nullptr)
	{
		m_minimumDistance = minimumDistance;
		m_pGrabCameraController->SetCameraFocus(focusPoint, minimumDistance);
		UpdateCameraForGrabControls(focusPoint);
	}
}

void CBuildingBlocks_WindowRendererRTTOwner::UpdateCameraForGrabControls(const Vec3_tpl<double>& focusPoint)
{
	const float halfTan2 = 2.0f * std::tan(m_fov * 0.5f);
	const float camDist = (m_pGrabCameraController->GetDistanceFactor() + m_minimumDistance) / halfTan2;
	const QuatT_tpl<double>& orientation = m_pGrabCameraController->GetOrientation();
	const Vec3_tpl<double> camPos = focusPoint + (orientation.q * Vec3_tpl<double>(0.0, -static_cast<double>(camDist), 0.0));
	const Matrix34_tpl<double> mat(QuatT_tpl<double>(orientation.q, camPos));

	m_rttCamera.SetMatrixNoUpdate(mat, gEnv->_real_nMainFrameID);
	m_rttCamera.UpdateFrustum();
	m_rttCamera.SetFrustum(1920, 1080, m_fov, 0.02f, camDist + 65536.0f, 1.0f);

	if (m_pRTTObject != nullptr)
	{
		m_pRTTObject->MT_UpdateCamera(&m_rttCamera);
	}
}

void CBuildingBlocks_WindowRendererRTTOwner::ApplyCameraZoom(float zoomDelta)
{
	if (m_pGrabCameraController != nullptr)
	{
		m_isUpdatingForCameraRotation = true;
		m_cachedFrameTime = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		m_pGrabCameraController->ApplyCameraZoom(zoomDelta);
	}
}

bool CBuildingBlocks_WindowRendererRTTOwner::IsGrabCameraEnabled(float& responsiveness) const
{
	if (!m_grabCameraRotate)
	{
		return false;
	}
	responsiveness = m_grabCameraResponsiveness;
	return true;
}

bool CBuildingBlocks_WindowRendererRTTOwner::IsGrabCameraGrabbableOutOfBounds() const
{
	return m_isGrabbableOutOfBounds;
}

EGrabRotationMode::Enum CBuildingBlocks_WindowRendererRTTOwner::GetGrabRotationMode() const
{
	return m_grabRotationMode;
}

IPickableObject* CBuildingBlocks_WindowRendererRTTOwner::QueryOrCreatePickableObject()
{
	if (m_pPickableObject == nullptr)
	{
		SPickableCreate_RenderToTextureOwner rParams;
		rParams.m_pickableRTTOwner = this;
		rParams.m_tag = m_pickableTag;
		m_pPickableObject = new CPickableObjectRenderToTextureOwner(rParams);
	}
	return m_pPickableObject;
}

const IRenderToTextureObject* CBuildingBlocks_WindowRendererRTTOwner::GetRenderToTextureObject() const
{
	return m_pRTTObject;
}

void CBuildingBlocks_WindowRenderer::Unregister()
{
	m_pClippingParent = nullptr;
}

void CBuildingBlocks_WindowRenderer::OnActivate()
{
	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	const CryStringT<char>& rMaterialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::PrimitiveMaterialPath);
	const char* const szMaterialName = rMaterialPath.empty()
		? m_rPrimitiveService->GetDefaultMaterialName()
		: rMaterialPath.c_str();

	m_slot = m_rPrimitiveService->AddSlot(
		szMaterialName,
		m_rWindowNode->m_rDef->m_layer,
		*m_pPreviewScene,
		m_useUniqueSlot,
		static_cast<RuntimeImageSource::Enum>(0),
		0u,
		m_rSceneNode->DoesSortViaPivot(),
		true);

	const SBuildingBlocks_WindowWidgetDef* const pDef = m_rWindowNode->m_rWindowDef;
	m_alphaMultiplier = (!pDef->m_isStatic && pDef->m_fadeTime <= 0.0f) ? 1.0f : 0.0f;

	const float fovRad = (m_rWindowNode->GetField(EBuildingBlocksNumberField::WindowCameraFOV) * gf_PI) / 180.0f;
	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rWindowNode->GetEffectiveEnvironment();
	if (IEntityComponentUIRenderToTexture* const pRTTService = pEnvironment->GetRenderToTextureService())
	{
		m_pRTTOwner = new CBuildingBlocks_WindowRendererRTTOwner(
			pRTTService,
			m_rWindowNode->GetField(EBuildingBlocksNumberField::WindowCameraFOV),
			pDef->m_isStatic,
			pDef->m_renderType,
			pDef->m_grabCameraControlParams,
			pEnvironment->GetFlashService(),
			&m_rWindowNode->m_pickableTag,
			m_rWindowNode->m_rDef->m_name.c_str());

		(void)fovRad;
		const Vec3_tpl<float> nodeSize = m_rWindowNode->GetSize();
		if (m_pRTTOwner != nullptr)
		{
			const float aspectRatio = (nodeSize.x > FLT_EPSILON && nodeSize.y > FLT_EPSILON)
				? (nodeSize.x / nodeSize.y)
				: 1.0f;
			m_pRTTOwner->m_aspectRatio = aspectRatio;
			if (m_pRTTOwner->m_pRTTObject != nullptr)
			{
				m_pRTTOwner->m_pRTTObject->MT_SetAspectRatio(aspectRatio);
			}
		}

		const SBuildingBlocksPreviewSceneID previewSceneId(&pDef->m_previewScene, m_pRTTOwner);
		if (pEnvironment->GetPreviewSceneService()->RegisterPreviewScene(previewSceneId))
		{
			UpdatePreviewSceneTransform();
			m_pPrim = new SPrimitiveSegmentedQuad();
			if (m_pPrim != nullptr)
			{
				m_pPrim->m_vUvStart = Vec2_tpl<float>(0.0f, 0.0f);
				m_pPrim->m_vUvSize = Vec2_tpl<float>(1.0f, 1.0f);
				m_pPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
				m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
			}
		}
	}
}

void CBuildingBlocks_WindowRenderer::OnDeactivate()
{
	m_debugGUI.m_didTrigger = false;
	m_alphaMultiplier = 0.0f;
	RemovePrimFromService();
	m_rWindowNode->UnregisterChildRenderers();

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rWindowNode->GetEffectiveEnvironment();
	const SBuildingBlocksPreviewSceneID previewSceneId(&m_rWindowNode->m_rWindowDef->m_previewScene, m_pRTTOwner);
	pEnvironment->GetPreviewSceneService()->UnregisterPreviewScene(previewSceneId);

	if (m_pPrim != nullptr)
	{
		delete m_pPrim;
		m_pPrim = nullptr;
	}

	if (m_pRTTOwner != nullptr)
	{
		delete m_pRTTOwner;
		m_pRTTOwner = nullptr;
	}

	m_rPrimitiveService->RemoveSlot(m_slot);
}

void CBuildingBlocks_WindowRenderer::PrepareUpdate()
{
	if (m_pRTTOwner == nullptr)
	{
		return;
	}

	if (m_pRTTOwner->m_isUpdatingForCameraRotation)
	{
		const CTimeValue currentTime = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		const float deltaTime = static_cast<float>((currentTime - m_pRTTOwner->m_cachedFrameTime).GetSeconds());
		if (m_pRTTOwner->m_pGrabCameraController->Update(deltaTime))
		{
			m_pRTTOwner->m_cachedFrameTime = currentTime;
		}
		else
		{
			m_pRTTOwner->m_isUpdatingForCameraRotation = false;
		}

		if (m_pRTTOwner->m_pGrabCameraController->DoesCameraNeedUpdating())
		{
			m_pRTTOwner->UpdateCameraForGrabControls(m_pRTTOwner->m_pGrabCameraController->GetCameraFocus());
		}
	}

	const SBuildingBlocks_WindowWidgetDef* const pDef = m_rWindowNode->m_rWindowDef;
	const float fadeTime = pDef->m_fadeTime;
	const bool isStatic = pDef->m_isStatic;
	if (fadeTime > 0.0f || isStatic)
	{
		const CTimeValue lastAdded = m_pRTTOwner->m_renderNodeAddedTimestamp;
		if (lastAdded.GetSeconds() > 0.0)
		{
			if (m_alphaMultiplier < 1.0f || m_lastRenderNodeAddedTimestamp != lastAdded)
			{
				m_lastRenderNodeAddedTimestamp = lastAdded;
				const CTimeValue currentTime = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_UI);
				const float elapsed = static_cast<float>((currentTime - lastAdded).GetSeconds()) - pDef->m_loadDelay;

				if (isStatic && elapsed >= 0.0f && m_alphaMultiplier <= 0.0f)
				{
					m_debugGUI.m_didTrigger = true;
					if (m_pRTTOwner->m_pRTTObject != nullptr)
					{
						m_pRTTOwner->m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eTriggerStaticRenderUpdate, true);
					}
				}

				float targetAlpha = 1.0f;
				if (elapsed < fadeTime)
				{
					const float t = (fadeTime > 0.0f) ? std::max(0.0f, elapsed / fadeTime) : 0.0f;
					targetAlpha = BuildingBlocks_GammaToLinear(t);
				}

				if (m_alphaMultiplier != targetAlpha)
				{
					m_alphaMultiplier = targetAlpha;
					if (m_pPrim != nullptr)
					{
						SPrimitiveColorN<4> col = MakeColorF4();
						for (int i = 0; i < 4; ++i)
						{
							col.m_values[i].a *= m_alphaMultiplier;
						}
						m_pPrim->SetColor(col);
					}
				}
			}
		}
	}
}

void CBuildingBlocks_WindowRenderer::Update()
{
	if ((m_rWindowNode->m_dirtyFlags & 0x194uLL) != 0)
	{
		if (IsPrimVisible())
		{
			AddPrimToService();
		}
		else
		{
			RemovePrimFromService();
		}

		if (m_pPrim != nullptr)
		{
			const Matrix34_tpl<float> matNode(
				m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local),
				m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local),
				m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Local));

			if (m_pPreviewScene == nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
			}

			const Matrix34_tpl<float> matPreview(m_pPreviewScene->GetSceneTransform());
			Matrix34_tpl<float> matScene = matPreview * matNode;
			Vec3_tpl<float> size = m_rSceneNode->GetSize();

			const float radialTransform = (m_rSceneNode->m_appliedRadialTransform != 0.0f)
				? m_rSceneNode->m_appliedRadialTransform
				: m_rSceneNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);

			if (radialTransform != 0.0f)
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
				const float slantFactor = m_rSceneNode->GetRootConicSlantFactor();
				const float segmentCountF = std::max(
					2.0f,
					std::ceil(static_cast<float>(static_cast<uint8>(radialSubdivisions)) * clampedRatio) + 1.0f);
				SetupCurvedQuadTransform(
					*m_pPrim,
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
					const Vec3_tpl<float> translation = m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Local);
					const Vec3_tpl<float> scale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
					const Vec3_tpl<float> sizeCorrection = ClipQuadPrimitive(*m_pClippingParent, translation, scale, *m_pPrim, size);
					if (sizeCorrection.x != 0.0f || sizeCorrection.y != 0.0f || sizeCorrection.z != 0.0f)
					{
						matScene.SetTranslation(matScene.TransformPoint(sizeCorrection));
					}
				}

				SetupSimpleQuadTransform(*m_pPrim, matScene, size, 0.0f, 1.0f);
			}

			SPrimitiveColorN<4> col = MakeColorF4();
			for (int i = 0; i < 4; ++i)
			{
				col.m_values[i].a *= m_alphaMultiplier;
			}
			m_pPrim->SetColor(col);
			m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
		}
	}

	if ((m_rWindowNode->m_dirtyFlags & 0x200uLL) != 0)
	{
		UpdatePreviewSceneTransform();
	}

	if (m_pRTTOwner != nullptr && (m_rWindowNode->m_dirtyFlags & 0x80000uLL) != 0)
	{
		const float fovRad = (m_rWindowNode->GetField(EBuildingBlocksNumberField::WindowCameraFOV) * gf_PI) / 180.0f;
		m_pRTTOwner->SetCameraParams(fovRad);
	}

	if ((m_rSceneNode->m_dirtyFlags & 0x40000uLL) != 0)
	{
		m_rPrimitiveService->SetSlotInterference(
			m_slot,
			m_rSceneNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect));
	}
}

void CBuildingBlocks_WindowRenderer::DebugGUI_OnDraw(IDebugGUI& rDebugGUI)
{
	rDebugGUI.Text("alpha:      %.2f", m_alphaMultiplier);
	rDebugGUI.Text("added:      %d", m_addedToService);
	rDebugGUI.Text("size:       %.2f %.2f", m_size.x, m_size.y);
	rDebugGUI.Text("triggered:  %d", m_debugGUI.m_didTrigger);

	if (m_pRTTOwner != nullptr)
	{
		const CTimeValue lastAdded = m_pRTTOwner->m_renderNodeAddedTimestamp;
		if (lastAdded.GetSeconds() > 0.0)
		{
			const CTimeValue elapsed = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_UI) - lastAdded;
			rDebugGUI.Text("fade time:  %5.2f", static_cast<float>(elapsed.GetSeconds()));
			rDebugGUI.Text(
				"rtt owner:  %s",
				(m_pRTTOwner->m_pRTTObject != nullptr) ? m_pRTTOwner->m_pRTTObject->MT_GetName() : "<no RTTO>");
			rDebugGUI.Text("rtt linked: %d", m_pRTTOwner->m_debugGUI.m_isLinked);

			const IRenderToTextureObject::ERenderType renderType = (m_pRTTOwner->m_pRTTObject != nullptr)
				? m_pRTTOwner->m_pRTTObject->MT_GetRenderType()
				: m_pRTTOwner->m_initializedRenderType;

			const char* szRenderType = "Unknown";
			if (renderType == IRenderToTextureObject::eForward)
			{
				szRenderType = "Forward";
			}
			else if (renderType == IRenderToTextureObject::eTiledForward)
			{
				szRenderType = "TiledForward";
			}
			else if (renderType == IRenderToTextureObject::eDeferred)
			{
				szRenderType = "Deferred";
			}
			rDebugGUI.Text("rtt render type: %s", szRenderType);
		}

		if (rDebugGUI.Button("Trigger Static"))
		{
			if (m_pRTTOwner->m_pRTTObject != nullptr)
			{
				m_pRTTOwner->m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eTriggerStaticRenderUpdate, true);
			}
		}

		if (rDebugGUI.Button("Reset"))
		{
			m_alphaMultiplier = 0.0f;
			m_pRTTOwner->m_renderNodeAddedTimestamp = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_UI);
		}
	}
}

void CBuildingBlocks_WindowRenderer::AddPrimToService()
{
	if (m_addedToService || m_pPrim == nullptr || m_pRTTOwner == nullptr)
	{
		return;
	}

	m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrim);
	m_addedToService = true;

	const IPrimitiveRenderNode* const pRenderNode = m_rPrimitiveService->GetRenderNode(m_slot);
	if (pRenderNode == nullptr)
	{
		UpdatePrimitiveEffect();
		return;
	}

	if (m_pRTTOwner->m_pRTTObject != nullptr)
	{
		m_pRTTOwner->m_debugGUI.m_isLinked = true;
		m_pRTTOwner->m_pRTTObject->MT_LinkTargetRenderNode(const_cast<IPrimitiveRenderNode*>(pRenderNode));
	}

	bool bCanInteract = m_rWindowNode->m_rDef->m_interactions.m_canInteract;
	if (!bCanInteract)
	{
		m_rWindowNode->ForEachChild(
			[&bCanInteract](CBuildingBlocks_SceneNode* pChild) -> bool
			{
				if (pChild->m_rDef->m_interactions.m_canInteract || pChild->m_rDef->m_interactions.m_blocksCursor)
				{
					bCanInteract = true;
					return false;
				}
				return true;
			},
			true);
	}

	if (bCanInteract)
	{
		IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rWindowNode->GetEffectiveEnvironment();
		const SBuildingBlocksPreviewSceneID previewSceneId(&m_rWindowNode->m_rWindowDef->m_previewScene, m_pRTTOwner);
		if (IBuildingBlocksPreviewScene* const pScene = pEnvironment->GetPreviewSceneService()->GetPreviewScene(previewSceneId))
		{
			if (IPickableObject* const pScenePickable = pScene->GetPickableObject())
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
					if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
					{
						pNodePickable->SetParent(m_pPickableObject);
					}
					m_rPrimitiveService->AddPickable(m_slot, *m_pPickableObject);
					pScenePickable->SetParent(m_pPickableObject);
				}
			}
		}
	}

	UpdatePrimitiveEffect();
}

void CBuildingBlocks_WindowRenderer::RemovePrimFromService()
{
	if (!m_addedToService || m_pPrim == nullptr)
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

	if (m_pRTTOwner != nullptr)
	{
		if (const IPrimitiveRenderNode* const pRenderNode = m_rPrimitiveService->GetRenderNode(m_slot))
		{
			if (m_pRTTOwner->m_pRTTObject != nullptr)
			{
				m_pRTTOwner->m_debugGUI.m_isLinked = false;
				m_pRTTOwner->m_pRTTObject->MT_UnlinkTargetRenderNode(const_cast<IPrimitiveRenderNode*>(pRenderNode));
			}
		}
	}

	m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrim);
	m_addedToService = false;
}

void CBuildingBlocks_WindowRenderer::UpdatePreviewSceneTransform()
{
	const Vec3_tpl<float> nodeSize = m_rWindowNode->GetSize();
	m_size.x = nodeSize.x;
	m_size.y = nodeSize.y;

	const float aspectRatio = (nodeSize.x > FLT_EPSILON && nodeSize.y > FLT_EPSILON)
		? (nodeSize.x / nodeSize.y)
		: 1.0f;

	if (m_pRTTOwner != nullptr)
	{
		m_pRTTOwner->m_aspectRatio = aspectRatio;
		if (m_pRTTOwner->m_pRTTObject != nullptr)
		{
			m_pRTTOwner->m_pRTTObject->MT_SetAspectRatio(aspectRatio);
		}
	}

	const float coordSpace = m_rWindowNode->GetField(EBuildingBlocksNumberField::LocalCoordinateSpace);
	const float coordScale = (coordSpace <= FLT_EPSILON)
		? 1.0f
		: (std::min(m_size.x, m_size.y) / coordSpace);

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rWindowNode->GetEffectiveEnvironment();
	const SBuildingBlocksPreviewSceneID previewSceneId(&m_rWindowNode->m_rWindowDef->m_previewScene, m_pRTTOwner);
	if (IBuildingBlocksPreviewScene* const pScene = pEnvironment->GetPreviewSceneService()->GetPreviewScene(previewSceneId))
	{
		const QuatTS_tpl<double> sceneTransform(
			Quat_tpl<double>::CreateIdentity(),
			Vec3_tpl<double>(
				static_cast<double>(aspectRatio * -0.5f * coordScale),
				static_cast<double>(-0.5f * coordScale),
				0.0),
			static_cast<double>(1.0f / m_size.y) * static_cast<double>(coordScale));
		pScene->SetSceneTransform(sceneTransform);
	}
}
