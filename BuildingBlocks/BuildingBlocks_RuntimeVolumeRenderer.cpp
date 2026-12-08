#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeVolumeRenderer.h"

#include "BuildingBlocks/BuildingBlocks_GeometryEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeVolumeSceneNode.h"
#include "CIGUI.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "PickableObjects/PickableObjectBase.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PickableObjects/PickableObjectRuntimeVolume.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/IZoneSystem.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/SVisualState.h>
#include <CryString/CryFixedString.h>
#include <CryThreading/CryAtomics.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IUIEntityServiceWrapper.h>
#include <algorithm>

CBuildingBlocks_RuntimeVolumeRenderer::CBuildingBlocks_RuntimeVolumeRenderer(
	CBuildingBlocks_RuntimeVolumeSceneNode& rSceneNode,
	IEntityComponentUIEntityService& rEntityService)
	: CBuildingBlocks_BaseRenderer(rSceneNode)
	, m_rRuntimeVolumeNode(&rSceneNode)
	, m_rEntityService(&rEntityService)
	, m_parentTransform(IDENTITY)
	, m_sourceVolumeTransform(IDENTITY)
{
	m_rRuntimeVolumeNode->RequestProcessPreparePhase(2u);
	m_materialPath = m_rRuntimeVolumeNode->GetField(EBuildingBlocksStringField::PrimitiveMaterialPath);
}

void CBuildingBlocks_RuntimeVolumeRenderer::Update()
{
	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x80000uLL) != 0)
	{
		RemoveTargetVolume();
		UpdateSourceVolumeBindingsURLs();
		AddTargetVolume();
	}

	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x114uLL) != 0)
	{
		UpdateTransform();
	}

	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x100000uLL) != 0)
	{
		UpdateSourceZoneHost();
	}

	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x200200uLL) != 0 && m_pEntityWrapper != nullptr)
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			entityPtr->SetPosRotScale(
				Vec3_tpl<double>(m_sourceVolumeTransform.t),
				Quat_tpl<double>(m_sourceVolumeTransform.q),
				Vec3_tpl<double>(m_sourceVolumeTransform.s));
		}
	}

	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x200uLL) != 0 && m_pRuntimeVolumeRenderNode != nullptr)
	{
		SHoloProjectorVolumeRenderNodeParams newParams = m_pRuntimeVolumeRenderNode->GetParams();
		newParams.pMaterial = m_pOverrideMaterial.get();
		newParams.volumeLocalBounds = GetNormalizedVolumeLocalBounds();
		m_pRuntimeVolumeRenderNode->SetParams(newParams);
	}

	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x4000uLL) != 0)
	{
		if (m_pRuntimeVolumeRenderNode != nullptr)
		{
			m_pRuntimeVolumeRenderNode->SetMaterial(m_pOverrideMaterial);
		}
		if (m_pEntityWrapper != nullptr)
		{
			m_pEntityWrapper->SetOverrideMaterial(m_pOverrideMaterial);
		}
	}

	if ((m_rRuntimeVolumeNode->GetDirtyFlags() & 0x40000uLL) != 0 && m_pRuntimeVolumeRenderNode != nullptr)
	{
		const float interference = std::clamp(
			m_rRuntimeVolumeNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect),
			0.0f,
			1.0f);
		SVisualState& rVisualState = m_pRuntimeVolumeRenderNode->GetVisualState();
		rVisualState.SetValue(rVisualState.nInterferenceAmount, static_cast<uint8>(interference * 255.0f));
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::PrepareUpdate()
{
	m_rRuntimeVolumeNode->SetDirty(static_cast<uint64>(_InterlockedExchange64(reinterpret_cast<volatile int64*>(&m_locklessFlags), 0)), false);

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 1) != 0 && m_pRuntimeVolumeRenderNode != nullptr)
	{
		if (IRenderAuxGeom* const pAuxGeom = gEnv->pRenderer ? gEnv->pRenderer->GetIRenderAuxGeom() : nullptr)
		{
			const QuatTS_tpl<double> renderNodeTransform_ws = gEnv->pZoneSystem->GetTransform(m_pRuntimeVolumeRenderNode->m_zHandle, ZoneSystem::eSpace_World);
			const AABB_tpl<float> renderNodeLocalBounds_ls = m_pRuntimeVolumeRenderNode->GetLocalBounds();
			const Vec3 halfExtents = renderNodeLocalBounds_ls.IsReset() ? Vec3(ZERO) : (renderNodeLocalBounds_ls.GetSize() * 0.5f);
			const float maxRadius = std::max({ halfExtents.x, halfExtents.y, halfExtents.z }) * static_cast<float>(renderNodeTransform_ws.s);

			const SAuxGeomRenderFlags prevRenderFlags = pAuxGeom->GetRenderFlags();
			SAuxGeomRenderFlags renderFlags = prevRenderFlags;
			renderFlags.SetDepthTestFlag(e_DepthTestOff);
			pAuxGeom->SetRenderFlags(renderFlags);

			const EHolographicVolumeType::Enum volumeType = m_rRuntimeVolumeNode->GetVolumeDef().m_volumeType;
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

	const uint16 updateRequested = m_updateRequested;
	m_updateRequested = 0;
	if (updateRequested != 0)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		if (!m_materialLoaded)
		{
			if (m_entitySpawned && m_pRuntimeVolumeRenderNode != nullptr)
			{
				m_pRuntimeVolumeRenderNode->Hide(false);
			}
			m_materialLoaded = true;
		}
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnVariableUpdated(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rVariable.GetID() == m_sourceVolumeZoneIdURL.GetID())
	{
		m_sourceVolumeZoneID = static_cast<ZoneID>(rVariable.AsInteger());
		m_rRuntimeVolumeNode->RequestProcessPreparePhase(3u);
		m_rRuntimeVolumeNode->SetDirty(0x100000uLL);
		return;
	}

	if (rVariable.GetID() == m_sourceVolumeTransformURL.GetID())
	{
		const QuatT_tpl<float> tm = rVariable.AsTransform();
		m_sourceVolumeTransform.q = tm.q;
		m_sourceVolumeTransform.t = tm.t;
		m_rRuntimeVolumeNode->RequestProcessPreparePhase(3u);
		m_rRuntimeVolumeNode->SetDirty(0x200000uLL);
		return;
	}

	if (rVariable.GetID() == m_sourceVolumeScaleURL.GetID())
	{
		m_sourceVolumeTransform.s = rVariable.AsNumber();
		m_rRuntimeVolumeNode->RequestProcessPreparePhase(3u);
		m_rRuntimeVolumeNode->SetDirty(0x200000uLL);
		return;
	}

	if (m_pEntityWrapper != nullptr)
	{
		const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
		if (rVariable.GetID() == spawnedURL.GetID() && rVariable.AsBoolean())
		{
			if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
			{
				entityPtr->Hide(false);
				m_entitySpawned = true;
				if (m_pRuntimeVolumeRenderNode != nullptr)
				{
					if (m_materialLoaded)
					{
						m_pRuntimeVolumeRenderNode->Hide(false);
					}
					if (IRenderToTextureObject* const pRTTO = m_pRuntimeVolumeRenderNode->GetRTTO())
					{
						pRTTO->AddEntity(entityPtr.get());
					}
				}
				m_rRuntimeVolumeNode->RequestProcessPreparePhase(3u);
				m_rRuntimeVolumeNode->SetDirty(0x300000uLL);
			}
		}
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnXForm(const QuatTS_tpl<double>& rZoneTransform)
{
	m_parentTransform = rZoneTransform;
	UpdateTransform();
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnMoveToZone(IZone* pZone)
{
	if (m_pRuntimeVolumeRenderNode != nullptr)
	{
		m_pRuntimeVolumeRenderNode->MoveToZone(pZone, QuatT_tpl<double>(IDENTITY), false, nullptr);
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr)
{
	if (rMtrPtr != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		m_pOverrideMaterial = rMtrPtr;
		m_updateRequested = 1;
		_InterlockedOr64(reinterpret_cast<volatile int64*>(&m_locklessFlags), 0x4200uLL);
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnLoadedMaterialFail()
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_updateRequested = 1;
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnActivate()
{
	m_rEntityService->AddListener(this);

	const IEntityPtr pEntity = m_rRuntimeVolumeNode->GetEnvironment()->GetHostPtr();
	if (!pEntity || pEntity->IsRemoving())
	{
		cigHandleCodeAssertStaticMessage(
			"pEntity && !pEntity->IsRemoving();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_RuntimeVolumeRenderer.cpp:229;");
	}

	if (pEntity && !pEntity->IsRemoving())
	{
		g_pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);
		m_rRuntimeVolumeNode->RequestProcessPreparePhase(3u);
		m_rRuntimeVolumeNode->SetDirty(0x80000uLL);
	}

	CreateWrapper();
}

void CBuildingBlocks_RuntimeVolumeRenderer::OnDeactivate()
{
	g_pCIGUI->GetAssetManager()->RemoveMaterialEntry(m_materialPath.c_str(), this);
	m_rEntityService->RemoveListener(this);
	RemoveTargetVolume();

	if (m_pEntityWrapper != nullptr)
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = m_rRuntimeVolumeNode->GetEnvironment();
		if (IBindingsVariableService* const pVarService = pEnv ? pEnv->GetVariableService() : nullptr)
		{
			const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
			pVarService->RemoveVariableListener(spawnedURL, this, true);
		}
		if (IEntityComponentUIEntityService* const pEntityService = pEnv ? pEnv->GetEntityService() : nullptr)
		{
			pEntityService->ReleaseWrapper(m_pEntityWrapper, m_cacheKey);
		}
		m_pEntityWrapper = nullptr;
	}

	m_rRuntimeVolumeNode->UnregisterChildRenderers();
}

AABB_tpl<float> CBuildingBlocks_RuntimeVolumeRenderer::GetNormalizedVolumeLocalBounds() const
{
	const AABB_tpl<float> bounds_ls = m_rRuntimeVolumeNode->GetVolumeLocalBounds();
	const Vec3 size = bounds_ls.IsReset() ? Vec3(ZERO) : bounds_ls.GetSize();
	const float maxAxis = std::max({ size.x, size.y, size.z });

	if (maxAxis <= 1.192092896e-07f)
	{
		return AABB_tpl<float>(AABB_tpl<float>::RESET);
	}

	const float invScale = 1.0f / maxAxis;
	return AABB_tpl<float>(bounds_ls.min * invScale, bounds_ls.max * invScale);
}

void CBuildingBlocks_RuntimeVolumeRenderer::AddTargetVolume()
{
	const RuntimeImageSource::Enum imageSource = GetRuntimeImageSource();
	if (imageSource < RuntimeImageSource::FIRST || imageSource > RuntimeImageSource::LAST)
	{
		return;
	}

	if (!m_rRuntimeVolumeNode->HasBoolFlag(0x20000u))
	{
		return;
	}

	IBuildingBlocksCanvasEnvironment* const pEnv = m_rRuntimeVolumeNode->GetEnvironment();
	const IEntityPtr pEntity = pEnv ? pEnv->GetHostPtr() : IEntityPtr();
	std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper;

	if (pEntity && !pEntity->IsRemoving())
	{
		IHoloProjectorVolumeCreateParams holoCreateParams(pEntity->IsInitialized() ? eASDS_Sync : eASDS_Async);
		const EHolographicVolumeType::Enum volumeType = m_rRuntimeVolumeNode->GetVolumeDef().m_volumeType;
		if (volumeType == static_cast<EHolographicVolumeType::Enum>(0))
		{
			holoCreateParams.eVolumeType = eHV_Sphere;
		}
		else if (volumeType == EHolographicVolumeType::Cube)
		{
			holoCreateParams.eVolumeType = eHV_Cube;
		}
		else
		{
			holoCreateParams.eVolumeType = eHV_Invalid;
		}

		holoCreateParams.pMaterial = m_pOverrideMaterial.get();
		holoCreateParams.volumeLocalBounds = GetNormalizedVolumeLocalBounds();
		if (m_pEntityWrapper != nullptr)
		{
			if (const IEntityPtr pSourceEntity = m_pEntityWrapper->GetEntity())
			{
				holoCreateParams.pLinkedSourceVolume = pSourceEntity;
			}
		}
		holoCreateParams.fObjectFadeDistance = m_rRuntimeVolumeNode->GetVolumeDef().m_objectFadeDist;
		holoCreateParams.sEntityName = "BuildingBlocks : RuntimeVolumeSceneNode Volume";

		m_renderNodeSlot = pEntity->LoadHoloProjectorVolume(-1, holoCreateParams);
		SEntitySlotInfo slotInfo;
		if (pEntity->GetSlotInfo(m_renderNodeSlot, slotInfo))
		{
			m_pRuntimeVolumeRenderNode = static_cast<IHoloProjectorVolumeRenderNode*>(slotInfo.pChildRenderNode);
			m_cachedImageSource = imageSource;
			if (m_pRuntimeVolumeRenderNode != nullptr)
			{
				m_pRuntimeVolumeRenderNode->Hide(true);
				m_pRuntimeVolumeRenderNode->MoveToZone(pEntity->GetZone(), QuatT_tpl<double>(IDENTITY), false, nullptr);
			}
			m_parentTransform = pEntity->GetZoneTM();
			UpdateTransform();
		}
	}

	if (m_pRuntimeVolumeRenderNode != nullptr && pEntity)
	{
		if (IRenderToTextureObject* const pRTTO = m_pRuntimeVolumeRenderNode->GetRTTO())
		{
			pRTTO->SetActive(false);
			pWrapper = std::make_shared<SRenderToTextureObjectWrapper>(pRTTO);
			m_pRTTOWrapper = pWrapper;
			m_rttoId = pRTTO->GetID();

			if (gEnv != nullptr && gEnv->pEntitySystem != nullptr)
			{
				const RuntimeImageSource::Enum resolvedSource = GetRuntimeImageSource();
				if (resolvedSource < RuntimeImageSource::FIRST || resolvedSource > RuntimeImageSource::LAST)
				{
					cigHandleCodeAssertDynamicMessageImpl(
						"imageSource >= RuntimeImageSource::FIRST && imageSource <= RuntimeImageSource::LAST;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\ICIGUI/RuntimeImageTypes.h:98;SCEvt_RegisterRuntimeVolume : imageSource of %d out of bounds",
						static_cast<int>(resolvedSource));
				}
				if (m_rttoId < 0)
				{
					cigHandleCodeAssertDynamicMessageImpl(
						"rttoId >= 0;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\ICIGUI/RuntimeImageTypes.h:99;SCEvt_RegisterRuntimeVolume : rttoId must be a valid RTTO ID: %d",
						m_rttoId);
				}

				if (const IEntityPtr pAggregate = pEntity->GetAggregateEntity())
				{
					SCEvt_RegisterRuntimeVolume registerEvt(resolvedSource, m_rttoId, m_pRTTOWrapper, pEntity->GetId());
					gEnv->pEntitySystem->QueueEventToAggregate(pAggregate, registerEvt);
				}
			}

			if (IPickableObject* const pPreviewPickable = GetPreviewScene().GetPickableObject())
			{
				SPickableCreate_RuntimeVolume pickCreate;
				pickCreate.m_solidType = static_cast<EPickableSolidType>(3);
				pickCreate.m_collisionType = static_cast<EPickableCollision>(3);
				const EHolographicVolumeType::Enum volumeType = m_rRuntimeVolumeNode->GetVolumeDef().m_volumeType;
				if (volumeType == static_cast<EHolographicVolumeType::Enum>(0))
				{
					pickCreate.m_volumeType = eHV_Sphere;
				}
				else if (volumeType == EHolographicVolumeType::Cube)
				{
					pickCreate.m_volumeType = eHV_Cube;
				}
				else
				{
					pickCreate.m_volumeType = eHV_Invalid;
				}
				pickCreate.m_pRuntimeVolumeRenderNodeEntity = pEntity;
				pickCreate.m_renderNodeSlot = m_renderNodeSlot;
				pickCreate.m_tag = m_rRuntimeVolumeNode->GetPickableTag();
				pickCreate.m_pCursorInteractor = m_rRuntimeVolumeNode;

				m_pPickableObject = new CPickableObjectRuntimeVolume(pickCreate);
				m_pPickableObject->SetParent(pPreviewPickable);
				if (IPickableStorageNotifier* const pNotifier = pEnv ? pEnv->GetPickableStorageNotifier() : nullptr)
				{
					pNotifier->AddPickableObject(m_pPickableObject);
				}
			}
		}
	}

	if (m_sourceVolumeZoneIdURL.IsValid() && m_sourceVolumeTransformURL.IsValid() && m_sourceVolumeScaleURL.IsValid())
	{
		if (IBindingsVariableService* const pVarService = pEnv ? pEnv->GetVariableService() : nullptr)
		{
			pVarService->AddVariableListener(m_sourceVolumeZoneIdURL, this);
			pVarService->AddVariableListener(m_sourceVolumeTransformURL, this);
			pVarService->AddVariableListener(m_sourceVolumeScaleURL, this);
		}
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::RemoveTargetVolume()
{
	m_pRTTOWrapper.reset();

	IBuildingBlocksCanvasEnvironment* const pEnv = m_rRuntimeVolumeNode->GetEnvironment();
	if (m_pPickableObject != nullptr)
	{
		if (IPickableStorageNotifier* const pNotifier = pEnv ? pEnv->GetPickableStorageNotifier() : nullptr)
		{
			pNotifier->RemovePickableObject(m_pPickableObject);
		}
		m_pPickableObject->SetParent(nullptr);
		delete m_pPickableObject;
		m_pPickableObject = nullptr;
	}

	if (m_sourceVolumeZoneIdURL.IsValid() && m_sourceVolumeTransformURL.IsValid() && m_sourceVolumeScaleURL.IsValid())
	{
		if (IBindingsVariableService* const pVarService = pEnv ? pEnv->GetVariableService() : nullptr)
		{
			pVarService->RemoveVariableListener(m_sourceVolumeZoneIdURL, this, true);
			pVarService->RemoveVariableListener(m_sourceVolumeTransformURL, this, true);
			pVarService->RemoveVariableListener(m_sourceVolumeScaleURL, this, true);
		}
	}

	if (m_renderNodeSlot > -1)
	{
		if (const IEntityPtr pEntity = pEnv ? pEnv->GetHostPtr() : IEntityPtr())
		{
			if (m_cachedImageSource < RuntimeImageSource::FIRST || m_cachedImageSource > RuntimeImageSource::LAST)
			{
				cigHandleCodeAssertDynamicMessageImpl(
					"imageSource >= RuntimeImageSource::FIRST && imageSource <= RuntimeImageSource::LAST;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\ICIGUI/RuntimeImageTypes.h:116;SCEvt_UnregisterRuntimeVolume : imageSource of %d out of bounds",
					static_cast<int>(m_cachedImageSource));
			}
			if (m_rttoId < 0)
			{
				cigHandleCodeAssertDynamicMessageImpl(
					"rttoId >= 0;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\ICIGUI/RuntimeImageTypes.h:117;SCEvt_UnregisterRuntimeVolume : rttoId must be a valid RTTO ID: %d",
					m_rttoId);
			}

			if (gEnv != nullptr && gEnv->pEntitySystem != nullptr)
			{
				if (const IEntityPtr pAggregate = pEntity->GetAggregateEntity())
				{
					SCEvt_UnregisterRuntimeVolume unregisterEvt(m_cachedImageSource, m_rttoId);
					gEnv->pEntitySystem->QueueEventToAggregate(pAggregate, unregisterEvt);
				}
			}

			pEntity->FreeSlot(m_renderNodeSlot);
			m_pRuntimeVolumeRenderNode = nullptr;
			m_renderNodeSlot = -1;
			m_rttoId = -1;
		}
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::CreateWrapper()
{
	if (m_pEntityWrapper != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pEntityWrapper == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_RuntimeVolumeRenderer.cpp:387;[BuildingBlocks] %s creating a wrapper where a wrapper already exists",
			"CBuildingBlocks_RuntimeVolumeRenderer::CreateWrapper");
	}

	const CryStringT<char> defaultGeoPath("Objects/default/primitive_sphere_noproxy.cgf");
	CryStringT<char> cacheKey = CBuildingBlocks_GeometryEntitySpawner::CreateCacheKey(defaultGeoPath, CryStringT<char>());
	cacheKey += "_Spawned";
	m_cacheKey = cacheKey;

	IBuildingBlocksCanvasEnvironment* const pEnv = m_rRuntimeVolumeNode->GetEnvironment();
	if (IEntityComponentUIEntityService* const pEntityService = pEnv ? pEnv->GetEntityService() : nullptr)
	{
		if (IBuildingBlocksPreviewSceneService* const pPreviewSceneSvc = pEnv->GetPreviewSceneService())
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
		g_pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);
		m_pEntityWrapper->Hide(true);
		if (IBindingsVariableService* const pVarService = pEnv ? pEnv->GetVariableService() : nullptr)
		{
			const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
			pVarService->AddVariableListener(spawnedURL, this);
		}
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::UpdateTransform()
{
	if (m_pRuntimeVolumeRenderNode == nullptr)
	{
		return;
	}

	const AABB_tpl<float> bounds_ls = m_rRuntimeVolumeNode->GetVolumeLocalBounds();
	const Vec3 size = bounds_ls.IsReset() ? Vec3(ZERO) : bounds_ls.GetSize();
	const float maxAxis = std::max({ size.x, size.y, size.z });
	const float boundScale = (maxAxis > 1.192092896e-07f) ? maxAxis : 1.0f;

	const Matrix34_tpl<double> localWorldTM = m_rRuntimeVolumeNode->CreateWorldTransform();
	const Matrix34_tpl<double> scaledLocalTM = localWorldTM * Matrix34_tpl<double>::CreateScale(Vec3_tpl<double>(boundScale));
	const QuatTS_tpl<double> normalizedLocalQTS(scaledLocalTM);

	const QuatTS_tpl<double> previewTransform = GetPreviewScene().GetTransform();
	const QuatTS_tpl<double> finalTransform = m_parentTransform * previewTransform * normalizedLocalQTS;
	m_pRuntimeVolumeRenderNode->SetMatrix(Matrix34_tpl<double>(finalTransform));
}

void CBuildingBlocks_RuntimeVolumeRenderer::UpdateSourceZoneHost()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr pEntity = m_pEntityWrapper->GetEntity();
	if (!pEntity)
	{
		return;
	}

	if (IZone* const pZone = gEnv->pZoneSystem->GetZone(m_sourceVolumeZoneID))
	{
		pEntity->MoveToZone(pZone, QuatT_tpl<double>(IDENTITY), false, nullptr);
	}
	else
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = m_rRuntimeVolumeNode->GetEnvironment();
		if (const IEntityPtr pHost = pEnv ? pEnv->GetHostPtr() : IEntityPtr())
		{
			pEntity->MoveToZone(pHost->GetZone(), QuatT_tpl<double>(IDENTITY), false, nullptr);
		}
	}
}

void CBuildingBlocks_RuntimeVolumeRenderer::UpdateSourceVolumeBindingsURLs()
{
	const RuntimeImageSource::Enum imageSource = GetRuntimeImageSource();
	const char* prefix = nullptr;

	switch (static_cast<int>(imageSource))
	{
	case 1:
		prefix = "CommsCall";
		break;
	case 2:
		prefix = "FuelCamera";
		break;
	case 3:
		prefix = "UserInterface";
		break;
	case 4:
		prefix = "InteriorMap";
		break;
	case 5:
		prefix = "Slot_1";
		break;
	case 6:
		prefix = "Slot_2";
		break;
	case 7:
		prefix = "Slot_3";
		break;
	case 8:
		prefix = "Slot_4";
		break;
	case 9:
		prefix = "Slot_5";
		break;
	case 10:
		prefix = "Slot_6";
		break;
	case 11:
		prefix = "Slot_7";
		break;
	case 12:
		prefix = "Slot_8";
		break;
	case 13:
		prefix = "Slot_9";
		break;
	case 14:
		prefix = "Slot_10";
		break;
	default:
		m_sourceVolumeZoneIdURL.Reset();
		m_sourceVolumeTransformURL.Reset();
		m_sourceVolumeScaleURL.Reset();
		return;
	}

	CryStackStringT<char, 512> zoneUrlStr = prefix;
	zoneUrlStr += "_ZoneID";
	m_sourceVolumeZoneIdURL = CBindingsURL(zoneUrlStr.c_str());

	CryStackStringT<char, 512> transformUrlStr = prefix;
	transformUrlStr += "_Transform";
	m_sourceVolumeTransformURL = CBindingsURL(transformUrlStr.c_str());

	CryStackStringT<char, 512> scaleUrlStr = prefix;
	scaleUrlStr += "_Scale";
	m_sourceVolumeScaleURL = CBindingsURL(scaleUrlStr.c_str());
}

RuntimeImageSource::Enum CBuildingBlocks_RuntimeVolumeRenderer::GetRuntimeImageSource() const
{
	const int64 rawSource = m_rRuntimeVolumeNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(0x23));
	if (rawSource >= 15)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"imageSource < RuntimeImageSource::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_RuntimeVolumeRenderer.cpp:541;[BuildingBlocks] %s : Runtime volume image source of %d is out of bounds",
			"CBuildingBlocks_RuntimeVolumeRenderer::GetRuntimeImageSource",
			static_cast<int>(rawSource));
	}
	return static_cast<RuntimeImageSource::Enum>(rawSource);
}
