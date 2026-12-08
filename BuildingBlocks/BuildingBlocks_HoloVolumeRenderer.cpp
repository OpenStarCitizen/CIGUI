#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_HoloVolumeRenderer.h"

#include "BuildingBlocks/BuildingBlocks_GeometryEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_HoloVolumeSceneNode.h"
#include "CIGUI.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "PickableObjects/PickableObjectHoloVolume.h"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <Cry3DEngine/IHoloProjectorVolumeRenderNode.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/StlUtils.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/IZoneSystem.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/SVisualState.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <CrySystem/IValidator.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
#include <ICIGUI/IUIEntityServiceWrapper.h>
#include <algorithm>
#include <cfloat>

CBuildingBlocks_HoloVolumeRendererRTTOwner::CBuildingBlocks_HoloVolumeRendererRTTOwner(
	const IEntityPtr pHoloVolumeRenderNodeEntity,
	int holoVolumeRenderNodeSlot,
	CBuildingBlocks_HoloVolumeSceneNode* rHoloVolumeNode)
	: m_rHoloVolumeNode(rHoloVolumeNode)
	, m_tag(rHoloVolumeNode->GetPickableTag())
	, m_pHoloVolumeRenderNodeEntity(pHoloVolumeRenderNodeEntity)
	, m_holoVolumeRenderNodeSlot(holoVolumeRenderNodeSlot)
{
	const EHolographicVolumeType::Enum volumeType = rHoloVolumeNode->GetVolumeDef().m_volumeType;
	if (volumeType == static_cast<EHolographicVolumeType::Enum>(0))
	{
		m_volumeType = eHV_Sphere;
	}
	else if (volumeType == EHolographicVolumeType::Cube)
	{
		m_volumeType = eHV_Cube;
	}
	else
	{
		m_volumeType = eHV_Invalid;
	}

	m_renderNodes.reserve(8u);

	if (IHoloProjectorVolumeRenderNode* const pHoloVolumeRenderNode = GetHoloVolumeRenderNode())
	{
		m_pRTTObject = pHoloVolumeRenderNode->GetRTTO();
		if (m_pRTTObject != nullptr)
		{
			const IRenderToTextureObject::ERenderType renderType = m_rHoloVolumeNode->GetVolumeDef().m_renderType;
			m_pRTTObject->MT_SetRenderFlags(184314u);
			m_pRTTObject->MT_UpdateRenderType(renderType);
			m_pRTTObject->MT_UpdateRenderSunLightFlag(false);
			m_pRTTObject->MT_UpdateStreamingActive(false);
			m_pRTTObject->MT_SetAspectRatio(16.0f / 9.0f);
			m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eRequiresZoneQuery, false);
			m_pRTTObject->MT_UpdateRenderSkyBoxFlag(false);
			m_pRTTObject->MT_UpdateRenderIgnoreFlags(406847744u);
			m_initializedRenderType = renderType;
		}
	}
}

void CBuildingBlocks_HoloVolumeRendererRTTOwner::AddRenderNode(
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

void CBuildingBlocks_HoloVolumeRendererRTTOwner::RemoveRenderNode(IRenderNode& rRenderNode, bool isLight)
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

	if (isLight)
	{
		CBuildingBlocks_RenderToTextureOwnerBase::RemoveLight(*m_pRTTObject);
	}
}

void CBuildingBlocks_HoloVolumeRendererRTTOwner::UpdateMaterial(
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

const char* CBuildingBlocks_HoloVolumeRendererRTTOwner::DebugGUI_GetRTTOName() const
{
	if (m_pRTTObject != nullptr)
	{
		return m_pRTTObject->MT_GetName();
	}
	return "<none>";
}

bool CBuildingBlocks_HoloVolumeRendererRTTOwner::GetPickableIsActive() const
{
	return m_pRTTObject != nullptr;
}

IPickableObject* CBuildingBlocks_HoloVolumeRendererRTTOwner::QueryOrCreatePickableObject()
{
	if (m_pPickableObject == nullptr)
	{
		SPickableCreate_HoloVolume rParams;
		rParams.m_pHoloVolumeRenderNodeEntity = m_pHoloVolumeRenderNodeEntity;
		rParams.m_renderNodeSlot = m_holoVolumeRenderNodeSlot;
		rParams.m_holoVolumeType = m_volumeType;
		rParams.m_tag = m_tag;
		rParams.m_pCursorInteractor = m_rHoloVolumeNode;
		m_pPickableObject = new CPickableObjectHoloVolume(rParams);
	}
	return m_pPickableObject;
}

IHoloProjectorVolumeRenderNode* CBuildingBlocks_HoloVolumeRendererRTTOwner::GetHoloVolumeRenderNode() const
{
	if (!m_pHoloVolumeRenderNodeEntity)
	{
		return nullptr;
	}

	SEntitySlotInfo slotInfo;
	if (!m_pHoloVolumeRenderNodeEntity->GetSlotInfo(m_holoVolumeRenderNodeSlot, slotInfo) || slotInfo.pChildRenderNode == nullptr)
	{
		return nullptr;
	}

	return static_cast<IHoloProjectorVolumeRenderNode*>(slotInfo.pChildRenderNode);
}

CBuildingBlocks_HoloVolumeRenderer::CBuildingBlocks_HoloVolumeRenderer(
	CBuildingBlocks_HoloVolumeSceneNode& rHoloVolumeNode,
	IEntityComponentUIEntityService& rEntityService)
	: CBuildingBlocks_BaseRenderer(rHoloVolumeNode)
	, m_rHoloVolumeNode(&rHoloVolumeNode)
	, m_rEntityService(&rEntityService)
{
	m_rHoloVolumeNode->RequestProcessPreparePhase(2u);
	m_materialPath = m_rHoloVolumeNode->GetField(EBuildingBlocksStringField::PrimitiveMaterialPath);
}

void CBuildingBlocks_HoloVolumeRenderer::OnActivate()
{
	m_rEntityService->AddListener(this);

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
	const IEntityPtr pEntity = pEnvironment ? pEnvironment->GetHostPtr() : IEntityPtr();
	if (!pEntity || pEntity->IsRemoving())
	{
		cigHandleCodeAssertStaticMessage(
			"pEntity && !pEntity->IsRemoving();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_HoloVolumeRenderer.cpp:294;");
	}

	if (pEntity && !pEntity->IsRemoving())
	{
		gEnv->pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);

		IHoloProjectorVolumeCreateParams holoCreateParams(pEntity->IsInitialized() ? eASDS_Sync : eASDS_Async);
		const SBuildingBlocks_HoloVolumeWidgetDef& rVolumeDef = m_rHoloVolumeNode->GetVolumeDef();
		if (rVolumeDef.m_volumeType == static_cast<EHolographicVolumeType::Enum>(0))
		{
			holoCreateParams.eVolumeType = eHV_Sphere;
		}
		else if (rVolumeDef.m_volumeType == EHolographicVolumeType::Cube)
		{
			holoCreateParams.eVolumeType = eHV_Cube;
		}
		else
		{
			holoCreateParams.eVolumeType = eHV_Invalid;
		}

		holoCreateParams.pMaterial = m_pOverrideMaterial.get();
		holoCreateParams.volumeLocalBounds = m_rHoloVolumeNode->GetVolumeLocalBounds();
		holoCreateParams.fObjectFadeDistance = rVolumeDef.m_objectFadeDist;
		holoCreateParams.sEntityName = "BuildingBlocks : HoloVolumeSceneNode Volume";
		holoCreateParams.bSSDO = rVolumeDef.m_enableSSDO;
		holoCreateParams.bSubsurfaceScattering = rVolumeDef.m_enableSubsurfaceScattering;
		holoCreateParams.bTAA = rVolumeDef.m_enableTAA;

		m_renderNodeSlot = pEntity->LoadHoloProjectorVolume(-1, holoCreateParams);

		SEntitySlotInfo slotInfo;
		if (pEntity->GetSlotInfo(m_renderNodeSlot, slotInfo))
		{
			m_pHoloVolumeRenderNode = static_cast<IHoloProjectorVolumeRenderNode*>(slotInfo.pChildRenderNode);
			if (m_pHoloVolumeRenderNode != nullptr)
			{
				if (!m_materialLoaded)
				{
					m_pHoloVolumeRenderNode->Hide(true);
				}
				m_pHoloVolumeRenderNode->MoveToZone(pEntity->GetZone(), QuatT_tpl<double>(IDENTITY), false, nullptr);
			}
			pEntity->SetPosRotScale(Vec3_tpl<double>(ZERO), Quat_tpl<double>(IDENTITY), Vec3_tpl<double>(1.0), 2, 0, false);
			UpdateTransform();
		}
	}

	if (m_pHoloVolumeRenderNode != nullptr)
	{
		m_pHoloVolumeRenderNode->SetRTTObjectRenderType(m_rHoloVolumeNode->GetVolumeDef().m_renderType);
		m_pHoloVolumeRenderNode->EnableStreaming(true);

		const IEntityPtr pOwnerEntity = pEnvironment ? pEnvironment->GetHostPtr() : IEntityPtr();
		m_pRTTOwner = new CBuildingBlocks_HoloVolumeRendererRTTOwner(
			pOwnerEntity,
			m_renderNodeSlot,
			m_rHoloVolumeNode);

		const SBuildingBlocksPreviewSceneID previewSceneId(&m_rHoloVolumeNode->GetVolumeDef().m_previewScene, m_pRTTOwner);
		pEnvironment->GetPreviewSceneService()->RegisterPreviewScene(previewSceneId);
		UpdatePreviewSceneTransform();
	}

	CreateWrapper();
}

void CBuildingBlocks_HoloVolumeRenderer::OnDeactivate()
{
	gEnv->pCIGUI->GetAssetManager()->RemoveMaterialEntry(m_materialPath.c_str(), this);
	m_rEntityService->RemoveListener(this);

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
	if (const IEntityPtr pEntity = pEnvironment ? pEnvironment->GetHostPtr() : IEntityPtr())
	{
		pEntity->FreeSlot(m_renderNodeSlot);
		m_pHoloVolumeRenderNode = nullptr;
		m_renderNodeSlot = -1;
	}

	if (m_pEntityWrapper != nullptr)
	{
		if (IBindingsVariableService* const pVarService = pEnvironment ? pEnvironment->GetVariableService() : nullptr)
		{
			const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
			pVarService->RemoveVariableListener(spawnedURL, this, true);
		}
		if (IEntityComponentUIEntityService* const pEntityService = pEnvironment ? pEnvironment->GetEntityService() : nullptr)
		{
			pEntityService->ReleaseWrapper(m_pEntityWrapper, m_cacheKey);
		}
		m_pEntityWrapper = nullptr;
	}

	m_rHoloVolumeNode->UnregisterChildRenderers();

	if (pEnvironment != nullptr)
	{
		const SBuildingBlocksPreviewSceneID previewSceneId(&m_rHoloVolumeNode->GetVolumeDef().m_previewScene, m_pRTTOwner);
		pEnvironment->GetPreviewSceneService()->UnregisterPreviewScene(previewSceneId);
	}

	if (m_pRTTOwner != nullptr)
	{
		delete m_pRTTOwner;
		m_pRTTOwner = nullptr;
	}
}

const char* CBuildingBlocks_HoloVolumeRenderer::DebugGUI_GetName() const
{
	return "HoloVolume";
}

void CBuildingBlocks_HoloVolumeRenderer::Update()
{
	if ((m_rHoloVolumeNode->GetDirtyFlags() & 0x114uLL) != 0)
	{
		UpdateTransform();
	}

	if ((m_rHoloVolumeNode->GetDirtyFlags() & 0x200uLL) != 0)
	{
		UpdatePreviewSceneTransform();
		if (m_pHoloVolumeRenderNode != nullptr)
		{
			SHoloProjectorVolumeRenderNodeParams newParams = m_pHoloVolumeRenderNode->GetParams();
			newParams.pMaterial = m_pOverrideMaterial.get();
			newParams.volumeLocalBounds = m_rHoloVolumeNode->GetVolumeLocalBounds();
			const SBuildingBlocks_HoloVolumeWidgetDef& rVolumeDef = m_rHoloVolumeNode->GetVolumeDef();
			newParams.bSSDO = rVolumeDef.m_enableSSDO;
			newParams.bSubsurfaceScattering = rVolumeDef.m_enableSubsurfaceScattering;
			newParams.bTAA = rVolumeDef.m_enableTAA;
			m_pHoloVolumeRenderNode->SetParams(newParams);
		}
	}

	if ((m_rHoloVolumeNode->GetDirtyFlags() & 0x4000uLL) != 0)
	{
		if (m_pHoloVolumeRenderNode != nullptr)
		{
			m_pHoloVolumeRenderNode->SetMaterial(m_pOverrideMaterial);
		}
		if (m_pEntityWrapper != nullptr)
		{
			m_pEntityWrapper->SetOverrideMaterial(m_pOverrideMaterial);
		}
	}

	if ((m_rHoloVolumeNode->GetDirtyFlags() & 0x40000uLL) != 0 && m_pHoloVolumeRenderNode != nullptr)
	{
		const float interference = std::clamp(
			m_rHoloVolumeNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect),
			0.0f,
			1.0f);
		SVisualState& rVisualState = m_pHoloVolumeRenderNode->GetVisualState();
		rVisualState.SetValue(rVisualState.nInterferenceAmount, static_cast<uint8>(interference * 255.0f));
	}
}

void CBuildingBlocks_HoloVolumeRenderer::PrepareUpdate()
{
	m_rHoloVolumeNode->SetDirty(static_cast<uint64>(_InterlockedExchange64(reinterpret_cast<volatile int64*>(&m_locklessFlags), 0)), false);

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 1) != 0 && m_pHoloVolumeRenderNode != nullptr)
	{
		if (IRenderAuxGeom* const pAuxGeom = gEnv->pRenderer ? gEnv->pRenderer->GetIRenderAuxGeom() : nullptr)
		{
			const QuatTS_tpl<double> renderNodeTransform_ws = gEnv->pZoneSystem->GetTransform(m_pHoloVolumeRenderNode->m_zHandle, ZoneSystem::eSpace_World);
			const AABB_tpl<float> renderNodeLocalBounds_ls = m_pHoloVolumeRenderNode->GetLocalBounds();
			const Vec3 halfExtents = renderNodeLocalBounds_ls.IsReset() ? Vec3(ZERO) : (renderNodeLocalBounds_ls.GetSize() * 0.5f);
			const float maxRadius = std::max({ halfExtents.x, halfExtents.y, halfExtents.z }) * static_cast<float>(renderNodeTransform_ws.s);

			if (m_renderNodeSlot != -1)
			{
				IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
				if (const IEntityPtr pEntity = pEnvironment ? pEnvironment->GetHostPtr() : IEntityPtr())
				{
					const SAuxGeomRenderFlags prevRenderFlags = pAuxGeom->GetRenderFlags();
					SAuxGeomRenderFlags renderFlags = prevRenderFlags;
					renderFlags.SetDepthTestFlag(e_DepthTestOff);
					pAuxGeom->SetRenderFlags(renderFlags);

					const EHolographicVolumeType::Enum volumeType = m_rHoloVolumeNode->GetVolumeDef().m_volumeType;
					if (volumeType == static_cast<EHolographicVolumeType::Enum>(0))
					{
						pAuxGeom->DrawSphere(renderNodeTransform_ws.t, maxRadius, ColorB(255, 192, 203, 255), false);
					}
					else if (volumeType == EHolographicVolumeType::Cube)
					{
						const OBB_tpl<double> obb = OBB_tpl<double>::CreateOBBfromAABB(
							Matrix33_tpl<double>(renderNodeTransform_ws.q),
							AABB_tpl<double>(renderNodeLocalBounds_ls));
						const Matrix34_tpl<double> scaledTM(
							Vec3_tpl<double>(renderNodeTransform_ws.s),
							Quat_tpl<double>(IDENTITY),
							renderNodeTransform_ws.t);
						pAuxGeom->DrawOBB(obb, scaledTM, false, ColorB(255, 255, 0, 255), eBBD_Faceted);
					}

					pAuxGeom->SetRenderFlags(prevRenderFlags);
					pAuxGeom->DrawOrientation(Matrix34_tpl<double>(renderNodeTransform_ws), maxRadius * 0.5f, true);
				}
			}
		}
	}

	const uint16 updateRequested = m_updateRequested;
	m_updateRequested = 0;
	if (updateRequested != 0)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		if (!m_materialLoaded)
		{
			if (m_pEntityWrapper != nullptr)
			{
				m_pEntityWrapper->Hide(false);
			}
			if (m_pHoloVolumeRenderNode != nullptr)
			{
				m_pHoloVolumeRenderNode->Hide(false);
			}
			m_materialLoaded = true;
		}
	}
}

void CBuildingBlocks_HoloVolumeRenderer::OnVariableUpdated(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (m_pEntityWrapper != nullptr && rVariable.AsBoolean())
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			OnEntitySpawned(entityPtr);
		}
	}
}

void CBuildingBlocks_HoloVolumeRenderer::OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr)
{
	if (rMtrPtr != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		m_pOverrideMaterial = rMtrPtr;
		m_updateRequested = 1;
		_InterlockedOr64(reinterpret_cast<volatile int64*>(&m_locklessFlags), 0x4200uLL);
	}
}

void CBuildingBlocks_HoloVolumeRenderer::OnLoadedMaterialFail()
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_updateRequested = 1;
}

void CBuildingBlocks_HoloVolumeRenderer::OnXForm(const QuatTS_tpl<double>& rZoneTransform)
{
	UpdateTransform();
}

void CBuildingBlocks_HoloVolumeRenderer::OnMoveToZone(IZone* pZone)
{
	if (m_pHoloVolumeRenderNode != nullptr)
	{
		m_pHoloVolumeRenderNode->MoveToZone(pZone, QuatT_tpl<double>(IDENTITY), false, nullptr);
	}
}

void CBuildingBlocks_HoloVolumeRenderer::CreateWrapper()
{
	if (m_pEntityWrapper != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pEntityWrapper == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_HoloVolumeRenderer.cpp:524;[BuildingBlocks] %s creating a wrapper where a wrapper already exists",
			"CBuildingBlocks_HoloVolumeRenderer::CreateWrapper");
	}

	const CryStringT<char> defaultGeoPath("Objects/default/primitive_sphere_noproxy.cgf");
	CryStringT<char> cacheKey = CBuildingBlocks_GeometryEntitySpawner::CreateCacheKey(defaultGeoPath, CryStringT<char>());
	cacheKey += "_Spawned";
	m_cacheKey = cacheKey;

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
	if (IEntityComponentUIEntityService* const pEntityService = pEnvironment ? pEnvironment->GetEntityService() : nullptr)
	{
		if (IBuildingBlocksPreviewSceneService* const pPreviewSceneSvc = pEnvironment->GetPreviewSceneService())
		{
			const SBuildingBlocksPreviewSceneID originId(SBuildingBlocks_PreviewSceneWorldOriginDef::GetInstance(), nullptr);
			if (IBuildingBlocksPreviewScene* const pOriginScene = pPreviewSceneSvc->FindPreviewScene(originId))
			{
				CBuildingBlocks_GeometryEntitySpawner* const pSpawner =
					new CBuildingBlocks_GeometryEntitySpawner(defaultGeoPath, CryStringT<char>());
				m_pEntityWrapper = pEntityService->RequestWrapper(m_cacheKey, *pOriginScene, pSpawner);
			}
		}
	}

	if (m_pEntityWrapper != nullptr)
	{
		gEnv->pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);
		if (!m_materialLoaded)
		{
			m_pEntityWrapper->Hide(true);
		}
		if (IBindingsVariableService* const pVarService = pEnvironment ? pEnvironment->GetVariableService() : nullptr)
		{
			const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
			pVarService->AddVariableListener(spawnedURL, this);
		}
	}
}

void CBuildingBlocks_HoloVolumeRenderer::OnEntitySpawned(IEntityPtr entityPtr)
{
	entityPtr->Hide(false);

	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
	if (const IEntityPtr pHostEntity = pEnvironment ? pEnvironment->GetHostPtr() : IEntityPtr())
	{
		entityPtr->MoveToZone(pHostEntity->GetZone(), QuatT_tpl<double>(IDENTITY), false, nullptr);
		entityPtr->SetPosRotScale(Vec3_tpl<double>(ZERO), Quat_tpl<double>(IDENTITY), Vec3_tpl<double>(1.0), 2, 14, true);
	}

	if (m_pHoloVolumeRenderNode != nullptr)
	{
		m_pHoloVolumeRenderNode->UpdateLinkedSourceVolume(entityPtr);
	}
}

void CBuildingBlocks_HoloVolumeRenderer::UpdateTransform()
{
	if (m_pHoloVolumeRenderNode == nullptr)
	{
		return;
	}

	Matrix34_tpl<double> localWorldTM = m_rHoloVolumeNode->CreateWorldTransform();
	const Vec3_tpl<double> halfSizeOffset = Vec3_tpl<double>(m_rHoloVolumeNode->GetSize() * 0.5f);
	localWorldTM.SetTranslation(localWorldTM.TransformPoint(halfSizeOffset));

	if (m_renderNodeSlot != -1)
	{
		IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
		if (const IEntityPtr pEntity = pEnvironment ? pEnvironment->GetHostPtr() : IEntityPtr())
		{
			if (m_pPreviewScene == nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
			}

			const QuatTS_tpl<double> centeredQTS(localWorldTM);
			const QuatTS_tpl<double> finalTransform = m_pPreviewScene->GetSceneTransform() * centeredQTS;
			pEntity->SetSlotLocalTM(m_renderNodeSlot, Matrix34_tpl<float>(finalTransform));
		}
	}
}

void CBuildingBlocks_HoloVolumeRenderer::UpdatePreviewSceneTransform()
{
	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_rHoloVolumeNode->GetEffectiveEnvironment();
	if (pEnvironment == nullptr)
	{
		return;
	}

	const SBuildingBlocksPreviewSceneID previewSceneId(&m_rHoloVolumeNode->GetVolumeDef().m_previewScene, m_pRTTOwner);
	if (IBuildingBlocksPreviewScene* const pScene = pEnvironment->GetPreviewSceneService()->GetPreviewScene(previewSceneId))
	{
		const AABB_tpl<float> bounds_ls = m_rHoloVolumeNode->GetVolumeLocalBounds();
		const Vec3 halfExtents = bounds_ls.IsReset() ? Vec3(ZERO) : (bounds_ls.GetSize() * 0.5f);
		const float maxHalf = std::max({ halfExtents.x, halfExtents.y, halfExtents.z });

		const float coordSpace = m_rHoloVolumeNode->GetField(EBuildingBlocksNumberField::LocalCoordinateSpace);
		const float scale = (coordSpace <= FLT_EPSILON) ? 1.0f : (maxHalf / (coordSpace * 0.5f));

		const Vec3_tpl<double> translation = Vec3_tpl<double>(m_rHoloVolumeNode->GetSize()) * (-0.5 * static_cast<double>(scale));
		const QuatTS_tpl<double> sceneTransform(Quat_tpl<double>::CreateIdentity(), translation, static_cast<double>(scale));
		pScene->SetSceneTransform(sceneTransform);
	}
}
