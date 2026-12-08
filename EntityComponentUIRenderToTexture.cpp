#include "StdAfx.h"
#include "EntityComponentUIRenderToTexture.h"

#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "GrabCameraController.h"
#include "PickableObjects/PickableObjectAspectConstraint.h"
#include "PickableObjects/PickableObjectRenderToTextureOwner.h"
#include "PickableObjects/PickableObjectStaticGeometry.h"
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/ICharacterInstance.h>
#include <Cry3DEngine/IMaterial.h>
#include <Cry3DEngine/IRenderNode.h>
#include <Cry3DEngine/IStatObj.h>
#include <CryAnimation/ICryAnimation.h>
#include <CryCore/Events/UI/RuntimeImageTypes.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityComponentGeometryResource.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IEntityComponentUIOwner.h>
#include <ICIGUI/IInputFocusManager.h>
#include <algorithm>
#include <cmath>
#include <limits>

struct SUIRenderToTextureTargetDef : public SDataCoreComponentParams
{
	DC_DECLARE_STRUCT(SUIRenderToTextureTargetDef);

	float m_staticAspectRatio = 1.0f;
	bool m_usePrimaryTargetBounds = false;
};

struct SUIRenderToTextureEntityComponentParams : public SDataCoreComponentParams
{
	DC_DECLARE_COMPONENT_PARAMS(SUIRenderToTextureEntityComponentParams, "EntityComponentUIRenderToTexture");

	DCString m_fallbackTextureOnOnload;
	DCString m_compositeMaterialName;
	DataCoreRecordRef<SDCTag> m_refPickableTag;
	DataCoreRecordRef<SGrabCameraControlParams> m_grabCameraControlParams;
	DataCoreOptional<SUIRenderToTextureTargetDef> m_secondaryTarget;
	IRenderToTextureObject::ERenderType m_renderType = IRenderToTextureObject::eForward;
	IRenderToTextureObject::EDirectRenderStage m_directRenderStage = IRenderToTextureObject::eNone;
	EPickableCollision m_pickableCollision = EPickableCollision::None;
	float m_aspectRatioOverride = 0.0f;
	float m_fieldOfView = 90.0f;
	float m_nearClip = 0.02f;
	float m_farClip = 65536.0f;
	float m_interactionDistance = 0.0f;
	float m_transparentListDepthBias = 0.0f;
	bool m_hideRenderNodeOnUnload = false;
	bool m_renderFlashBeforeCamera = false;
	RuntimeImageSource::Enum m_runtimeImageSource = RuntimeImageSource::None;
	bool m_runtimeImageToAggregate = false;
};

DC_BEGIN_STRUCT_REGISTRATION(SUIRenderToTextureTargetDef, "UIRenderToTextureTarget")
	DC_REGISTER_MEMBER("aspectRatio", m_staticAspectRatio)
	DC_REGISTER_MEMBER("usePrimaryTargetBounds", m_usePrimaryTargetBounds)
DC_END_STRUCT_REGISTRATION()

DC_BEGIN_COMPONENT_PARAMS_REGISTRATION(SUIRenderToTextureEntityComponentParams, "UIRenderToTextureEntityComponentParams", "DataForgeComponentParams")
	DC_REGISTER_MEMBER("fallbackTextureOnOnload", m_fallbackTextureOnOnload)
	DC_REGISTER_MEMBER("compositeMaterialName", m_compositeMaterialName)
	DC_REGISTER_MEMBER("pickableTag", m_refPickableTag)
	DC_REGISTER_MEMBER("grabCameraControlParams", m_grabCameraControlParams)
	DC_REGISTER_MEMBER("secondaryTarget", m_secondaryTarget)
	DC_REGISTER_MEMBER("renderType", m_renderType)
	DC_REGISTER_MEMBER("directRenderStage", m_directRenderStage)
	DC_REGISTER_MEMBER("pickableCollision", m_pickableCollision)
	DC_REGISTER_MEMBER("aspectRatioOverride", m_aspectRatioOverride)
	DC_REGISTER_MEMBER("fieldOfView", m_fieldOfView)
	DC_REGISTER_MEMBER("nearClip", m_nearClip)
	DC_REGISTER_MEMBER("farClip", m_farClip)
	DC_REGISTER_MEMBER("interactionDistance", m_interactionDistance)
	DC_REGISTER_MEMBER("transparentListDepthBias", m_transparentListDepthBias)
	DC_REGISTER_MEMBER("hideRenderNodeOnUnload", m_hideRenderNodeOnUnload)
	DC_REGISTER_MEMBER("renderFlashBeforeCamera", m_renderFlashBeforeCamera)
	DC_REGISTER_MEMBER("runtimeImageSource", m_runtimeImageSource)
	DC_REGISTER_MEMBER("runtimeImageToAggregate", m_runtimeImageToAggregate)
DC_END_STRUCT_REGISTRATION()

DC_DECLARE_AUTO_REGISTER(CEntityComponentUIRenderToTexture)
{
	DC_REGISTER_ENUM("RenderToTextureTarget", UIRenderToTextureTarget::Enum, sizeof(UIRenderToTextureTarget::Enum), "UIRenderToTextureTarget::Enum",
		{
			{ "All", 3 },
			{ "Primary", 0 },
			{ "Secondary", 1 }
		});
	DC_REGISTER_STRUCT("UIRenderToTextureTarget", SUIRenderToTextureTargetDef);
	DC_REGISTER_STRUCT("GrabCameraControlParams", SGrabCameraControlParams);
}

REGISTER_DATACORE_COMPONENT(CEntityComponentUIRenderToTexture, EntityComponentUIRenderToTexture, SUIRenderToTextureEntityComponentParams, "UIRenderToTextureEntityComponentParams", 0x12);

namespace
{
void SetRTTODefaults(IRenderToTextureObject* rRTTO)
{
	rRTTO->MT_SetRenderFlags(184314u);
	rRTTO->MT_SetFlags(IRenderToTextureObject::eEnabled, true);
	rRTTO->MT_SetFlags(IRenderToTextureObject::eRequiresZoneQuery, false);
	rRTTO->MT_UpdateRenderIgnoreFlags(406847744u);
	rRTTO->MT_UpdateRenderKeepFlags(0);
	rRTTO->MT_UpdateRenderSunLightFlag(false);
	rRTTO->MT_UpdateRenderSkyBoxFlag(false);
	rRTTO->MT_SetTranspListDepthBias(0.0f);
}

_smart_ptr<IRenderToTextureObject> CreateRTTOImpl(
	const char* pName,
	IRenderToTextureObject::EDirectRenderStage directRenderStage,
	float aspectRatio,
	IRenderToTextureObject::ERenderType renderType,
	float transparentListDepthBias)
{
	IRenderToTextureManager* pRTTManager = gEnv->p3DEngine->GetRenderToTextureManager();
	if (pRTTManager == nullptr)
	{
		return nullptr;
	}

	_smart_ptr<IRenderToTextureObject> pRTTO = pRTTManager->MT_CreateRenderToTextureObject(pName, 0, false, 0, -1);
	if (pRTTO == nullptr)
	{
		return nullptr;
	}

	SetRTTODefaults(pRTTO.get());
	pRTTO->MT_UpdateRenderType(renderType);
	pRTTO->MT_UpdateRenderKeepFlags(0x10000000u);
	pRTTO->MT_SetAspectRatio((aspectRatio > 0.0f) ? aspectRatio : 1.0f);
	pRTTO->MT_UpdateStreamingActive(false);
	pRTTO->MT_SetUpdateEntitiesFlag(true);
	pRTTO->MT_UpdateRenderCubemapBackdropFlag(false);
	pRTTO->MT_SetDirectRenderStage(directRenderStage);
	pRTTO->MT_SetTranspListDepthBias(transparentListDepthBias);

	if (directRenderStage == IRenderToTextureObject::eBeforeToneMapping)
	{
		SSilhouetteViewParams params;
		params.tintColor = ColorF(1.0f, 1.0f, 1.0f, 1.0f);
		params.outlineGradient = 0.5f;
		params.fillStrength = 0.125f;
		params.outlineStrength = 1.0f;
		params.tintStrength = 0.0f;
		params.outlineWidth = 8.0f;
		params.blurRadius = 1.0f;
		params.colorSource = SSilhouetteViewParams::PerObject;
		pRTTO->MT_SetPostSilhouette(directRenderStage, &params);
	}

	return pRTTO;
}

void ValidateSubObjectAspectRatio(
	const AABB_tpl<float>& subObjBounds,
	const char* subObjName,
	const char* assetPath,
	const char*& pLastSubObjectName,
	float& fLastAspectRatio)
{
	const Vec3_tpl<float> size = (subObjBounds.min.x > subObjBounds.max.x) ? Vec3_tpl<float>(0.0f, 0.0f, 0.0f) : (subObjBounds.max - subObjBounds.min);
	const float maxYZ = std::max(size.y, size.z);
	if (maxYZ > std::numeric_limits<float>::epsilon())
	{
		const float currentAspect = size.x / maxYZ;
		if (pLastSubObjectName != nullptr && std::abs(static_cast<double>(currentAspect - fLastAspectRatio)) > 0.05)
		{
			cigHandleDataAssertDynamicMessageImpl(
				assetPath,
				DevTeam::GetFromPath(assetPath),
				"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIRenderToTexture.cpp:118;Mismatched Aspect ratio across SubObjects '%s' and '%s' - '%.2f' vs '%.2f' - RTT Will be stretched!!",
				subObjName,
				pLastSubObjectName,
				static_cast<double>(fLastAspectRatio),
				static_cast<double>(currentAspect));
		}
		else
		{
			pLastSubObjectName = subObjName;
			fLastAspectRatio = currentAspect;
		}
	}
}

template <typename EventType>
void QueueRuntimeImageEvent(CEntityComponentUIRenderToTexture& component, bool toAggregate, EventType& eventData)
{
	if (toAggregate)
	{
		if (IEntity* pEntity = component.GetEntity())
		{
			const IEntityPtr aggregateEntityPtr = pEntity->GetAggregateRootPtr();
			if (aggregateEntityPtr)
			{
				gEnv->pEntitySystem->QueueEventToAggregate(aggregateEntityPtr, eventData);
			}
		}
		return;
	}

	const IEntityPtr entityPtr = component.GetEntityPtr();
	if (entityPtr)
	{
		gEnv->pEntitySystem->QueueEventToEntity(entityPtr, eventData);
	}
}
}

template<typename T>
void CEntityComponentUIRenderToTexture::CreateEventHandlerThunkSCEventControl_RenderToTextureEnableEnhancedReality<T>::Invoke(
	IComponent* pComponent,
	const void* pEvent)
{
	CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
	const SCEventControl_RenderToTextureEnableEnhancedReality* pTypedEvent = static_cast<const SCEventControl_RenderToTextureEnableEnhancedReality*>(pEvent);
	SEnhancedReality* pEnhancedReality = pSelf->AcquireEnhancedReality();
	if (pEnhancedReality->m_isEnabled != pTypedEvent->m_enable)
	{
		pEnhancedReality->m_isEnabled = pTypedEvent->m_enable;
		for (SEnhancedReality::SRenderObject& renderObject : pEnhancedReality->m_renderObjects)
		{
			if (renderObject.m_renderNode.IsValid())
			{
				IRenderNode* pRenderNode = renderObject.m_renderNode.get();
				if (pRenderNode != nullptr)
				{
					if (pEnhancedReality->m_isEnabled)
					{
						CBuildingBlocks_AugmentedRealityRenderToTextureOwner::s_instance.AddRenderNode(pRenderNode, renderObject.m_overrideMaterial, renderObject.m_isLight);
						pRenderNode->SetRndFlags(pRenderNode->GetRndFlags() | 0x110u);
					}
					else
					{
						CBuildingBlocks_AugmentedRealityRenderToTextureOwner::s_instance.RemoveRenderNode(pRenderNode, renderObject.m_isLight);
						pRenderNode->SetRndFlags(pRenderNode->GetRndFlags() & 0xFFFFFEEFu);
					}
				}
			}
		}
	}
}

ECalculateAspectRatioResult CEntityComponentUIRenderToTexture::CalculateGeometryAspectRatio(
	float& aspectRatio,
	AABB_tpl<float>& bounds,
	QuatT_tpl<float>& offset) const
{
	bounds = AABB_tpl<float>(0.0f);
	offset.SetIdentity();

	const char* pLastSubObjectName = nullptr;
	bool bFoundBounds = false;
	bool bFoundStatObj = false;
	float fLastAspectRatio = -1.0f;

	TComponentPtr<IEntityRenderProxy> pProxy = QueryComponent<IEntityRenderProxy>();
	if (!pProxy)
	{
		return static_cast<ECalculateAspectRatioResult>(2);
	}

	if (pProxy->GetSlotCount() == 0)
	{
		return static_cast<ECalculateAspectRatioResult>(0);
	}

	_smart_ptr<IMaterial> pProxyMaterial = pProxy->GetRenderMaterial(0);
	IRenderNode* pRenderNode = pProxy->GetRenderNode();
	if (pRenderNode == nullptr)
	{
		return static_cast<ECalculateAspectRatioResult>(1);
	}

	IStatObj* pAssignedStatObj = nullptr;
	IDefaultSkeleton* pAssignedSkeleton = nullptr;

	ICharacterInstance* pCharacter = pRenderNode->GetEntityCharacter(0);
	if (pCharacter != nullptr)
	{
		ISkeletonPose* pSkeletonPose = pCharacter->GetISkeletonPose();
		if (pSkeletonPose == nullptr)
		{
			return static_cast<ECalculateAspectRatioResult>(2);
		}

		IDefaultSkeleton& rDefaultSkeleton = pCharacter->GetIDefaultSkeleton();
		pAssignedSkeleton = &rDefaultSkeleton;
		const uint32 jointCount = pSkeletonPose->GetJointCount();
		if (jointCount == 0)
		{
			return static_cast<ECalculateAspectRatioResult>(2);
		}

		for (uint32 i = 0; i < jointCount; ++i)
		{
			_smart_ptr<IStatObj> pJointStatObj = pSkeletonPose->GetStatObjOnJoint(i);
			if (pJointStatObj == nullptr)
			{
				continue;
			}

			bFoundStatObj = true;
			if (!pJointStatObj->HasRTTMaterial(pProxyMaterial))
			{
				continue;
			}

			const AABB_tpl<float> jointAABB = pJointStatObj->GetAABB();
			ValidateSubObjectAspectRatio(
				jointAABB,
				pJointStatObj->GetGeoName(),
				rDefaultSkeleton.GetModelFilePath(),
				pLastSubObjectName,
				fLastAspectRatio);

			if (!bFoundBounds)
			{
				bFoundBounds = true;
				bounds = pJointStatObj->GetAABB();
				offset = pSkeletonPose->GetAbsJointByID(i);
			}
		}
	}
	else
	{
		_smart_ptr<IStatObj> pStatObj = pRenderNode->GetEntityStatObj(0, 0, false);
		if (pStatObj == nullptr)
		{
			return static_cast<ECalculateAspectRatioResult>(1);
		}

		pAssignedStatObj = pStatObj.get();
		bFoundStatObj = true;
		if ((pStatObj->GetFlags() & 0x20) == 0 && pStatObj->HasRTTMaterial(pProxyMaterial))
		{
			bFoundBounds = true;
			bounds = pStatObj->GetAABB();
		}
		else
		{
			const int subObjectCount = pStatObj->GetSubObjectCount();
			for (int i = 0; i < subObjectCount; ++i)
			{
				IStatObj::SSubObject* pSubObj = pStatObj->GetSubObject(i);
				if (pSubObj == nullptr || pSubObj->pStatObj == nullptr || !pSubObj->pStatObj->HasRTTMaterial(pProxyMaterial))
				{
					continue;
				}

				const AABB_tpl<float> subObjAABB = pSubObj->pStatObj->GetAABB();
				ValidateSubObjectAspectRatio(
					subObjAABB,
					pSubObj->pStatObj->GetGeoName(),
					pStatObj->GetFilePath(),
					pLastSubObjectName,
					fLastAspectRatio);

				if (!bFoundBounds)
				{
					bFoundBounds = true;
					bounds = pSubObj->pStatObj->GetAABB();

					Matrix34_tpl<float> localTM = pSubObj->localTM;
					const Matrix33_tpl<float> localRot(localTM);
					if (!localRot.IsOrthonormalRH(0.1f))
					{
						const char* assetPath = pStatObj->GetFilePath();
						cigHandleDataAssertDynamicMessageImpl(
							assetPath,
							DevTeam::GetFromPath(assetPath),
							"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIRenderToTexture.cpp:224;Found non Orthogonal Matrix[(%f, %f, %f, %f), (%f, %f, %f, %f), (%f, %f, %f, %f)] on subobject: %s",
							static_cast<double>(localTM.m00),
							static_cast<double>(localTM.m01),
							static_cast<double>(localTM.m02),
							static_cast<double>(localTM.m03),
							static_cast<double>(localTM.m10),
							static_cast<double>(localTM.m11),
							static_cast<double>(localTM.m12),
							static_cast<double>(localTM.m13),
							static_cast<double>(localTM.m20),
							static_cast<double>(localTM.m21),
							static_cast<double>(localTM.m22),
							static_cast<double>(localTM.m23),
							pSubObj->name.c_str());
						localTM.OrthonormalizeFast();
					}
					offset = QuatT_tpl<float>(localTM);
				}
			}
		}
	}

	if (bFoundBounds)
	{
		const Vec3_tpl<float> size = (bounds.min.x > bounds.max.x) ? Vec3_tpl<float>(0.0f, 0.0f, 0.0f) : (bounds.max - bounds.min);
		const float maxYZ = std::max(size.y, size.z);
		if (maxYZ > std::numeric_limits<float>::epsilon())
		{
			aspectRatio = size.x / maxYZ;
			return static_cast<ECalculateAspectRatioResult>(0);
		}
		bounds = AABB_tpl<float>(0.0f);
		return static_cast<ECalculateAspectRatioResult>(1);
	}

	if (bFoundStatObj)
	{
		const char* assetPath = nullptr;
		if (pAssignedStatObj != nullptr)
		{
			assetPath = pAssignedStatObj->GetFilePath();
		}
		else if (pAssignedSkeleton != nullptr)
		{
			assetPath = pAssignedSkeleton->GetModelFilePath();
		}
		else
		{
			cigHandleCodeAssertStaticMessage("pStatObj;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIRenderToTexture.cpp:256;bFoundStatObj was true but StatObj not assigned. Something has gone wrong in this function.");
		}

		const IEntity* pEntity = GetEntity();
		const char* entityName = (pEntity != nullptr) ? pEntity->GetName() : "null";
		cigHandleDataAssertDynamicMessageImpl(
			assetPath,
			DevTeam::GetFromPath(assetPath),
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIRenderToTexture.cpp:258;Failed to CalculateGeometryAspectRatio, StatObj and/or Material was invalid. Could not find any RTT materials associated. Entity: '%s'",
			entityName);
		return static_cast<ECalculateAspectRatioResult>(1);
	}

	return static_cast<ECalculateAspectRatioResult>(2);
}

void CEntityComponentUIRenderToTexture::EnhancedReality_AddToList(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& materialPtr,
	bool isLight)
{
	SEnhancedReality* pEnhancedReality = AcquireEnhancedReality();
	const CigPODWeakPtr<SWeakPtrWrapper<IRenderNode>> renderNodeWeak = rRenderNode.GetWeakPtr();

	std::list<SEnhancedReality::SRenderObject>::iterator it = pEnhancedReality->m_renderObjects.begin();
	for (; it != pEnhancedReality->m_renderObjects.end(); ++it)
	{
		if (it->m_renderNode == renderNodeWeak)
		{
			break;
		}
	}

	if (it == pEnhancedReality->m_renderObjects.end())
	{
		pEnhancedReality->m_renderObjects.emplace_back(renderNodeWeak, materialPtr, isLight);
	}
	else
	{
		it->m_overrideMaterial = materialPtr;
	}

	if (pEnhancedReality->m_isEnabled)
	{
		CBuildingBlocks_AugmentedRealityRenderToTextureOwner::s_instance.AddRenderNode(&rRenderNode, materialPtr, isLight);
		rRenderNode.SetRndFlags(rRenderNode.GetRndFlags() | 0x110u);
	}
}

void CEntityComponentUIRenderToTexture::EnhancedReality_RemoveFromList(IRenderNode& rRenderNode, bool isLight)
{
	SEnhancedReality* pEnhancedReality = AcquireEnhancedReality();
	const CigPODWeakPtr<SWeakPtrWrapper<IRenderNode>> renderNodeWeak = rRenderNode.GetWeakPtr();

	std::list<SEnhancedReality::SRenderObject>::iterator it = pEnhancedReality->m_renderObjects.begin();
	for (; it != pEnhancedReality->m_renderObjects.end(); ++it)
	{
		if (it->m_renderNode == renderNodeWeak)
		{
			pEnhancedReality->m_renderObjects.erase(it);
			break;
		}
	}

	if (pEnhancedReality->m_isEnabled)
	{
		CBuildingBlocks_AugmentedRealityRenderToTextureOwner::s_instance.RemoveRenderNode(&rRenderNode, isLight);
		rRenderNode.SetRndFlags(rRenderNode.GetRndFlags() & 0xFFFFFEEFu);
	}
}

bool CEntityComponentUIRenderToTexture::EnhancedReality_IsEnabled() const
{
	return m_enhancedReality != nullptr && m_enhancedReality->m_isEnabled;
}

IRenderToTextureObject* CEntityComponentUIRenderToTexture::GetRTTObject(UIRenderToTextureTarget::Enum targetId) const
{
	if (targetId == UIRenderToTextureTarget::Secondary)
	{
		return m_pRTTObjects[1].get();
	}
	return m_pRTTObjects[0].get();
}

IPickableObject* CEntityComponentUIRenderToTexture::GetPickableObject() const
{
	return m_pickableObjectPtr.get();
}

void CEntityComponentUIRenderToTexture::Initialize()
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());

	m_fov = (params.m_fieldOfView * 3.1415927f) / 180.0f;
	const float halfFovHeight = 1.0f / (tanf(m_fov * 0.5f) * 2.0f);
	m_nearClip = params.m_nearClip;
	m_farClip = params.m_farClip;

	if (const SGrabCameraControlParams* pGrabParams = params.m_grabCameraControlParams.Get())
	{
		m_grabCameraRotate = true;
		m_grabCameraResponsiveness = pGrabParams->m_responsiveness;
		m_pGrabCameraController = std::make_unique<CGrabCameraController>(pGrabParams);
	}

	if (const SDCTag* pTag = params.m_refPickableTag.Get())
	{
		m_pickableTag = pTag->GetTag();
	}

	m_renderFlashBeforeCamera = params.m_renderFlashBeforeCamera;

	QuatT_tpl<double> newCamQuat(IDENTITY);
	newCamQuat.q.v = Vec3_tpl<double>(sin(0.7853981633974483), 0.0, 0.0);
	newCamQuat.q.w = cos(0.7853981633974483);
	newCamQuat.t = Vec3_tpl<double>(0.0, 0.0, -static_cast<double>(halfFovHeight));

	SetCameraParams(newCamQuat, m_fov, m_nearClip, halfFovHeight + m_farClip);

	if (m_grabCameraRotate && m_pGrabCameraController != nullptr)
	{
		m_pGrabCameraController->SetOrientation(newCamQuat);
	}

	SPickableCreate_RenderToTextureOwner rttOwnerCreateParams;
	rttOwnerCreateParams.m_pickableRTTOwner = this;
	rttOwnerCreateParams.m_tag = m_pickableTag;
	m_renderToTextureOwnerPickableObjectPtr = std::make_unique<CPickableObjectRenderToTextureOwner>(rttOwnerCreateParams);

	m_calculateOffset = true;
	if (IEntity* pEntity = GetEntity())
	{
		m_hasGeometryComponent = pEntity->HasComponent<IEntityGeometryResource>();
	}

	if (params.m_directRenderStage != IRenderToTextureObject::eNone)
	{
		CryStackStringT<char, 512> debugName;
		debugName.append("(");
		if (IEntity* pEntity = GetEntity())
		{
			debugName.append(pEntity->GetName());
		}
		debugName.append(")");
		m_pickableObjectPtr = std::make_unique<CPickableObjectAspectConstraint>(debugName.c_str());
	}
	else if (m_hasGeometryComponent && params.m_pickableCollision != EPickableCollision::None)
	{
		SPickableCreate_StaticGeometry staticGeomParams;
		staticGeomParams.m_is3D = true;
		staticGeomParams.m_collisionType = params.m_pickableCollision;
		staticGeomParams.m_interactionDistance = params.m_interactionDistance;
		staticGeomParams.m_entityPtr = GetEntityPtr();
		m_pickableObjectPtr = std::make_unique<CPickableObjectStaticGeometry>(staticGeomParams);
	}
}

void CEntityComponentUIRenderToTexture::PostInitialize()
{
	if (IEntity* pEntity = GetEntity())
	{
		TComponentPtr<IEntityGeometryResource> pGeomResource = pEntity->GetComponent<IEntityGeometryResource>();
		if (pGeomResource)
		{
			m_geomResourceType = pGeomResource->GetGeometryType();
		}
	}

	TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
	if (pUIOwner)
	{
		pUIOwner->GetLegacyEventSystem()->LinkEventSystemToDispatcher(GetLegacyEventSystem(), "CEntityComponentUIRenderToTexture::PostInitialize");

		const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
		SCEvtControl_UIOwnerSetExternalRender setExternalRenderEvent(true, true, params.m_directRenderStage == IRenderToTextureObject::eNone);
		gEnv->pEntitySystem->QueueEventToComponent(pUIOwner.get(), setExternalRenderEvent);

		SCEvtControl_UIOwnerSetHostId setHostIdEvent(GetEntityId());
		gEnv->pEntitySystem->QueueEventToComponent(pUIOwner.get(), setHostIdEvent);
	}
}

void CEntityComponentUIRenderToTexture::Done()
{
	m_pickableObjectPtr.reset();

	TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
	if (pUIOwner)
	{
		pUIOwner->GetLegacyEventSystem()->UnlinkEventSystemFromDispatcher(GetLegacyEventSystem());
	}
}

void CEntityComponentUIRenderToTexture::SetCameraOffset(const QuatT_tpl<float> offset)
{
	if (m_pRTTObjects[0] != nullptr)
	{
		const Matrix34_tpl<double> mat(Matrix34_tpl<double>(m_cameraMT) * Matrix34_tpl<double>(Matrix34_tpl<float>(offset)));
		m_rttCamera.SetMatrixNoUpdate(mat, gEnv->nMainFrameID);
		m_rttCamera.UpdateFrustum();
		m_pRTTObjects[0]->MT_UpdateCamera(&m_rttCamera);
	}
}

void CEntityComponentUIRenderToTexture::ApplyCameraRotation(const Quat_tpl<double>& modRot)
{
	if (m_pGrabCameraController != nullptr)
	{
		m_pGrabCameraController->ApplyCameraRotation(modRot);
		m_isUpdatingForCameraRotation = true;
		EnableComponentUpdate(EComponentUpdate_0);
	}
}

void CEntityComponentUIRenderToTexture::SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance)
{
	if (m_pGrabCameraController != nullptr)
	{
		m_minimumDistance = minimumDistance;
		m_pGrabCameraController->SetCameraFocus(focusPoint);

		const float halfFovTan2 = tanf(m_fov * 0.5f) * 2.0f;
		const float camDistance = (m_pGrabCameraController->GetDistanceFactor() + m_minimumDistance) / halfFovTan2;
		const Quat_tpl<double>& orientation = m_pGrabCameraController->GetOrientation();
		const Vec3_tpl<double> camPos = focusPoint + orientation * Vec3_tpl<double>(0.0, -static_cast<double>(camDistance), 0.0);
		const Matrix34_tpl<double> mat(orientation, camPos);

		m_cameraMT = Matrix34_tpl<float>(mat);
		m_rttCamera.SetMatrixNoUpdate(mat, gEnv->nMainFrameID);
		m_rttCamera.UpdateFrustum();
		m_rttCamera.SetFrustum(1920, 1080, m_fov, m_nearClip, camDistance + m_farClip, 1.0f);

		if (m_pRTTObjects[0] != nullptr)
		{
			m_pRTTObjects[0]->MT_UpdateCamera(&m_rttCamera);
		}
	}
}

void CEntityComponentUIRenderToTexture::ApplyCameraZoom(float zoomDelta)
{
	if (m_pGrabCameraController != nullptr)
	{
		m_pGrabCameraController->ApplyCameraZoom(zoomDelta);
		m_isUpdatingForCameraRotation = true;
		EnableComponentUpdate(EComponentUpdate_0);
	}
}

bool CEntityComponentUIRenderToTexture::IsGrabCameraEnabled(float& rOUT_responsiveness) const
{
	if (!m_grabCameraRotate)
	{
		return false;
	}
	rOUT_responsiveness = m_grabCameraResponsiveness;
	return true;
}

bool CEntityComponentUIRenderToTexture::IsGrabCameraGrabbableOutOfBounds() const
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	const SGrabCameraControlParams* pGrabParams = params.m_grabCameraControlParams.Get();
	if (pGrabParams != nullptr)
	{
		return pGrabParams->m_grabbableOutOfBounds;
	}
	return false;
}

EGrabRotationMode::Enum CEntityComponentUIRenderToTexture::GetGrabRotationMode() const
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	const SGrabCameraControlParams* pGrabParams = params.m_grabCameraControlParams.Get();
	if (pGrabParams != nullptr)
	{
		return pGrabParams->m_rotationMode;
	}
	return static_cast<EGrabRotationMode::Enum>(0);
}

void CEntityComponentUIRenderToTexture::SetForceShowRenderToTexture(const bool forceShowRTT)
{
	m_forceShowRTT = forceShowRTT;
}

void CEntityComponentUIRenderToTexture::HandleComponentEvent(const SCEvtNotify_OnUIOwnerFlashReady& evt)
{
	(void)evt;
	if (!m_bindUIOwner)
	{
		return;
	}

	TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
	if (!pUIOwner)
	{
		return;
	}

	UpdateFlashPlayer(pUIOwner->GetFlashPlayerWrapper(), pUIOwner->GetEnableFlashColourCorrection());

	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (params.m_directRenderStage != IRenderToTextureObject::eNone)
	{
		int priority = 0;
		IUIElement* pUIElement = pUIOwner->GetUIElement();
		if (pUIElement != nullptr)
		{
			priority = 10 * pUIElement->GetLayer();
		}

		float contentAspect = 0.0f;
		if (!pUIOwner->GetIsFullScreen() && pUIOwner->GetFlashPlayer() != nullptr)
		{
			IFlashPlayer* pFlashPlayer = pUIOwner->GetFlashPlayer();
			const float flashWidth = static_cast<float>(pFlashPlayer->GetWidth());
			const float flashHeight = static_cast<float>(pFlashPlayer->GetHeight());
			contentAspect = (flashHeight > 0.0f) ? (flashWidth / flashHeight) : 1.0f;
		}

		CPickableObjectAspectConstraint* pAspectConstraint = static_cast<CPickableObjectAspectConstraint*>(m_pickableObjectPtr.get());
		if (pAspectConstraint != nullptr)
		{
			pAspectConstraint->SetParams(contentAspect, priority);
			IInputFocusManager* pInputFocusManager = g_pCIGUI->GetInputFocusManager();
			pAspectConstraint->SetParent(pInputFocusManager->GetRootPickableObject());
		}
	}
}

void CEntityComponentUIRenderToTexture::HandleComponentEvent(const SCEvtControl_RenderToTextureSetFlashBeforeCamera& evt)
{
	if (m_bindUIOwner)
	{
		TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
		if (pUIOwner)
		{
			SetRenderFlashBeforeCamera(pUIOwner->GetFlashPlayerWrapper(), pUIOwner->GetEnableFlashColourCorrection(), evt.m_bRenderFlashBeforeCamera);
		}
	}
}

void CEntityComponentUIRenderToTexture::HandleComponentEvent(const SCEvtControl_RenderToTextureResetFlashBeforeCamera& evt)
{
	(void)evt;
	if (m_bindUIOwner)
	{
		TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
		if (pUIOwner)
		{
			const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
			SetRenderFlashBeforeCamera(pUIOwner->GetFlashPlayerWrapper(), pUIOwner->GetEnableFlashColourCorrection(), params.m_renderFlashBeforeCamera);
		}
	}
}

void CEntityComponentUIRenderToTexture::OnResolutionChange(int width, int height)
{
	TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
	if (!pUIOwner)
	{
		return;
	}

	IUIElement* pUIElement = pUIOwner->GetUIElement();
	if (pUIElement == nullptr || !pUIElement->GetConstraints().bScale)
	{
		return;
	}

	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (gEnv->pRenderer->IsStereoEnabled() && params.m_directRenderStage != 3)
	{
		width = gEnv->pRenderer->MT_GetRenderWidthAfterTSR();
		height = gEnv->pRenderer->MT_GetRenderHeightAfterTSR();
	}

	const float newAspectRatio = (width > 0 && height > 0) ? (static_cast<float>(width) / static_cast<float>(height)) : 0.0f;

	if (m_pRTTObjects[0] != nullptr)
	{
		m_pRTTObjects[0]->MT_SetAspectRatio((newAspectRatio > 0.0f) ? newAspectRatio : 1.0f);
	}

	if (m_aspectRatio != newAspectRatio)
	{
		m_aspectRatio = newAspectRatio;
		SCEvtNotify_AspectRatioChange aspectEvent;
		aspectEvent.m_aspectRatio = m_aspectRatio;
		GetLegacyEventSystem()->DispatchNotifyEvent(aspectEvent);
	}

	m_hostBounds.Reset();
	m_hostBounds.Add(Vec3_tpl<float>(0.0f, 0.0f, 0.0f));
	m_hostBounds.Add(Vec3_tpl<float>(static_cast<float>(width), static_cast<float>(height), 0.0f));

	SCEvtNotify_GeomBoundsChange boundsEvent;
	boundsEvent.m_bounds = m_hostBounds;
	boundsEvent.m_offset = m_offset;
	boundsEvent.m_isSecondaryTarget = false;
	GetLegacyEventSystem()->DispatchNotifyEvent(boundsEvent);
}

float CEntityComponentUIRenderToTexture::GetStreamingAndUpdateRadius() const
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	return (params.m_directRenderStage == IRenderToTextureObject::eNone) ? 2.0f : 0.0f;
}

uint64 CEntityComponentUIRenderToTexture::GetEventSubscriptions() const
{
	return 0x1000000020ULL;
}

void CEntityComponentUIRenderToTexture::ProcessEvent(SEntityEvent& evt)
{
	if (evt.event == ENTITY_EVENT_RESET)
	{
		if (evt.nParam[0] == 1)
		{
			ClearPool();
			DestroyRTTO();
			CreateRTTO();

			TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
			if (pUIOwner)
			{
				UpdateFlashPlayer(pUIOwner->GetFlashPlayerWrapper(), pUIOwner->GetEnableFlashColourCorrection());
			}
		}
	}
	else if (evt.event == AGGREGATE_COMPLETE_BOUNDS_LEAVE_IN_RANGE_deprecated)
	{
		m_releasedRTTO.clear();
	}
}

void CEntityComponentUIRenderToTexture::DestroyRTTO()
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	const RuntimeImageSource::Enum imageSource = params.m_runtimeImageSource;
	if (static_cast<unsigned int>(imageSource) >= 15u)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"imageSource < RuntimeImageSource::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\ICIGUI/RuntimeImageTypes.h:82;SCEvt_UnregisterRuntimeImageSource : imageSource of %d out of bounds",
			static_cast<int>(imageSource));
	}

	SCEvt_UnregisterRuntimeImageSource unregisterEvent(imageSource);
	QueueRuntimeImageEvent(*this, params.m_runtimeImageToAggregate, unregisterEvent);

	if (params.m_directRenderStage == IRenderToTextureObject::eNone && (m_hasGeometryComponent || m_forceShowRTT))
	{
		_smart_ptr<IRenderToTextureObject> pPrimaryRTTO = m_pRTTObjects[0];
		if (pPrimaryRTTO != nullptr)
		{
			TComponentPtr<IEntityRenderProxy> pRenderProxy = QueryComponent<IEntityRenderProxy>();
			if (pRenderProxy)
			{
				IRenderNode* pRenderNode = pRenderProxy->GetRenderNode();
				if (pRenderNode != nullptr)
				{
					pPrimaryRTTO->MT_UnlinkTargetRenderNode(pRenderNode);
				}
			}
		}
	}

	m_rttWrapperPtr.reset();
	for (_smart_ptr<IRenderToTextureObject>& pRTTO : m_pRTTObjects)
	{
		pRTTO = nullptr;
	}
}

void CEntityComponentUIRenderToTexture::UpdateFlashPlayer(
	const _smart_ptr<IFlashPlayerWrapper>& pWrapper,
	bool bEnableFlashColourCorrection)
{
	if (pWrapper == nullptr)
	{
		if (m_flashSlot != static_cast<unsigned int>(-1))
		{
			for (_smart_ptr<IRenderToTextureObject>& pRTTO : m_pRTTObjects)
			{
				if (pRTTO != nullptr)
				{
					pRTTO->MT_SetFlashPlayer(nullptr, m_flashSlot, bEnableFlashColourCorrection, m_renderFlashBeforeCamera);
				}
			}
		}
		return;
	}

	IFlashPlayer* pFlashPlayer = pWrapper->GetSourceTemp();
	if (pFlashPlayer != nullptr)
	{
		const float previousAspectRatio = m_aspectRatio;
		const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());

		if (params.m_directRenderStage != IRenderToTextureObject::eNone)
		{
			float width = static_cast<float>(pFlashPlayer->GetWidth());
			float height = static_cast<float>(pFlashPlayer->GetHeight());

			TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
			if (pUIOwner)
			{
				IUIElement* pUIElement = pUIOwner->GetUIElement();
				if (pUIElement != nullptr && pUIElement->GetConstraints().bScale)
				{
					width = static_cast<float>(gEnv->pRenderer->MT_GetRenderWidth());
					height = static_cast<float>(gEnv->pRenderer->MT_GetRenderHeight());
					if (gEnv->pRenderer->IsStereoEnabled() && params.m_directRenderStage == 3)
					{
						width = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
						height = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
					}

					IFlashUI* pFlashUI = gEnv->pFlashUI;
					if (pFlashUI != nullptr)
					{
						pFlashUI->RemoveResolutionChangeListener(this);
						pFlashUI->AddResolutionChangeListener(this, pUIOwner->GetElementName());
					}
				}
			}

			m_aspectRatio = (width > 0.0f && height > 0.0f) ? (width / height) : 1.0f;
			m_hostBounds.Reset();
			m_hostBounds.Add(Vec3_tpl<float>(0.0f, 0.0f, 0.0f));
			m_hostBounds.Add(Vec3_tpl<float>(width, height, 0.0f));
		}
		else if (params.m_secondaryTarget.HasValue() || params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon())
		{
			float calculatedAspect = 0.0f;
			const ECalculateAspectRatioResult result = CalculateGeometryAspectRatio(calculatedAspect, m_hostBounds, m_offset);
			if (result == static_cast<ECalculateAspectRatioResult>(0))
			{
				m_aspectRatio = (params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon()) ? calculatedAspect : params.m_aspectRatioOverride;
			}
			else if (result == static_cast<ECalculateAspectRatioResult>(1))
			{
				m_aspectRatio = (params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon()) ? 1.0f : params.m_aspectRatioOverride;
			}
			else if (result == static_cast<ECalculateAspectRatioResult>(2))
			{
				m_isUpdatingForAspectChange = true;
				EnableComponentUpdate(EComponentUpdate_0);
			}
		}
		else
		{
			m_aspectRatio = params.m_aspectRatioOverride;
			m_hostBounds.Reset();
			m_hostBounds.Add(Vec3_tpl<float>(-0.5f * m_aspectRatio, 0.0f, -0.5f));
			m_hostBounds.Add(Vec3_tpl<float>(0.5f * m_aspectRatio, 0.0f, 0.5f));
		}

		if (m_aspectRatio != previousAspectRatio)
		{
			TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
			if (pUIOwner)
			{
				SCEvtNotify_AspectRatioChange aspectEvent;
				aspectEvent.m_aspectRatio = m_aspectRatio;
				GetLegacyEventSystem()->DispatchNotifyEvent(aspectEvent);
			}
		}

		if (m_pRTTObjects[0] != nullptr)
		{
			if (m_flashSlot == static_cast<unsigned int>(-1))
			{
				m_flashSlot = m_pRTTObjects[0]->MT_AddFlashPlayer(nullptr);
			}
			m_pRTTObjects[0]->MT_SetAspectRatio((m_aspectRatio > 0.0f) ? m_aspectRatio : 1.0f);
			m_pRTTObjects[0]->MT_SetFlashPlayer(pWrapper, m_flashSlot, bEnableFlashColourCorrection, m_renderFlashBeforeCamera);
		}

		if (pWrapper == nullptr)
		{
			m_flashSlot = static_cast<unsigned int>(-1);
		}

		pFlashPlayer->SetBackgroundAlpha(0.0f);
		HideRenderNode(false);
	}
	else
	{
		HideRenderNode(true);
	}

	if (m_pRTTObjects[1] != nullptr)
	{
		m_pRTTObjects[1]->MT_SetFlashPlayer(pWrapper, m_flashSlot, bEnableFlashColourCorrection, m_renderFlashBeforeCamera);
	}

	if (pFlashPlayer != nullptr)
	{
		pFlashPlayer->Release();
	}
}

void CEntityComponentUIRenderToTexture::SetCameraParams(
	const QuatT_tpl<double>& transform,
	float fov,
	float nearClip,
	float farClip)
{
	m_fov = fov;
	m_nearClip = nearClip;
	m_farClip = farClip;

	const int renderHeight = gEnv->pRenderer->MT_GetRenderHeight();
	const int renderWidth = gEnv->pRenderer->MT_GetRenderWidth();
	m_rttCamera.SetFrustum(renderWidth, renderHeight, m_fov, m_nearClip, m_farClip, 1.0f);

	const Matrix34_tpl<double> mat(transform);
	m_cameraMT = Matrix34_tpl<float>(mat);
	m_rttCamera.SetMatrixNoUpdate(mat, gEnv->nMainFrameID);
	m_rttCamera.UpdateFrustum();
}

void CEntityComponentUIRenderToTexture::SetRenderFlashBeforeCamera(
	const _smart_ptr<IFlashPlayerWrapper>& pWrapper,
	bool bEnableFlashColourCorrection,
	bool bRenderFlashBeforeCamera)
{
	m_renderFlashBeforeCamera = bRenderFlashBeforeCamera;
	if (pWrapper != nullptr && m_flashSlot != static_cast<unsigned int>(-1))
	{
		for (_smart_ptr<IRenderToTextureObject>& pRTTO : m_pRTTObjects)
		{
			if (pRTTO != nullptr)
			{
				pRTTO->MT_SetFlashPlayer(pWrapper, m_flashSlot, bEnableFlashColourCorrection, m_renderFlashBeforeCamera);
			}
		}
	}
}

void CEntityComponentUIRenderToTexture::LinkRenderNode(IRenderNode* pRenderNode)
{
	CreateRTTO();

	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (pRenderNode != nullptr && params.m_directRenderStage == IRenderToTextureObject::eNone && (m_hasGeometryComponent || m_forceShowRTT))
	{
		if (m_pRTTObjects[0] != nullptr)
		{
			m_pRTTObjects[0]->MT_LinkTargetRenderNode(pRenderNode);
		}

		TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
		if (pUIOwner)
		{
			UpdateFlashPlayer(pUIOwner->GetFlashPlayerWrapper(), pUIOwner->GetEnableFlashColourCorrection());
		}
	}
}

void CEntityComponentUIRenderToTexture::UnlinkRenderNode(IRenderNode* pRenderNode)
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (pRenderNode != nullptr && params.m_directRenderStage == IRenderToTextureObject::eNone && (m_hasGeometryComponent || m_forceShowRTT))
	{
		if (m_pRTTObjects[0] != nullptr)
		{
			m_pRTTObjects[0]->MT_UnlinkTargetRenderNode(pRenderNode);
		}
	}
}

void CEntityComponentUIRenderToTexture::AddToIncludeList(
	IRenderNode& rRenderNode,
	IRenderToTextureObject::SOverrideParams& overrideParams)
{
	if (m_pRTTObjects[0] == nullptr)
	{
		return;
	}

	if (m_renderNodeIncludeCount == 0)
	{
		m_pRTTObjects[0]->MT_SetFlags(IRenderToTextureObject::eRequiresZoneQuery, false);
		if (rRenderNode.GetRenderNodeType() == eERType_UIPaint)
		{
			m_pRTTObjects[0]->MT_UpdateRenderType(static_cast<IRenderToTextureObject::ERenderType>(4));
		}
		m_useRTTCamera = true;
		if (m_pRTTObjects[0] != nullptr)
		{
			m_pRTTObjects[0]->MT_UpdateCamera(&m_rttCamera);
		}
	}

	if (m_pRTTObjects[0]->MT_GetRenderType() == IRenderToTextureObject::ePaint && rRenderNode.GetRenderNodeType() != eERType_UIPaint)
	{
		const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
		m_pRTTObjects[0]->MT_UpdateRenderType(params.m_renderType);
	}

	m_pRTTObjects[0]->MT_AddToIncludeList(&rRenderNode, &overrideParams);
	++m_renderNodeIncludeCount;
}

void CEntityComponentUIRenderToTexture::UpdateIncludeList(
	IRenderNode& rRenderNode,
	IRenderToTextureObject::SOverrideParams& overrideParams)
{
	if (m_pRTTObjects[0] != nullptr && m_renderNodeIncludeCount != 0)
	{
		m_pRTTObjects[0]->MT_AddToIncludeList(&rRenderNode, &overrideParams);
	}
}

void CEntityComponentUIRenderToTexture::RemoveFromIncludeList(IRenderNode& rRenderNode)
{
	if (m_pRTTObjects[0] == nullptr)
	{
		return;
	}

	--m_renderNodeIncludeCount;
	m_pRTTObjects[0]->MT_RemoveFromIncludeList(&rRenderNode, nullptr);
	if (m_renderNodeIncludeCount == 0)
	{
		m_pRTTObjects[0]->MT_SetFlags(IRenderToTextureObject::eRequiresZoneQuery, true);
		m_useRTTCamera = false;
		if (m_pRTTObjects[0] != nullptr)
		{
			m_pRTTObjects[0]->MT_UpdateCamera(nullptr);
		}
	}
}

void CEntityComponentUIRenderToTexture::HideRenderNode(bool hide)
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (m_geomResourceType == static_cast<SGeometryTypes::Enum>(1) && params.m_hideRenderNodeOnUnload)
	{
		TComponentPtr<IEntityRenderProxy> pRenderProxy = QueryComponent<IEntityRenderProxy>();
		if (pRenderProxy)
		{
			IRenderNode* pRenderNode = pRenderProxy->GetRenderNode();
			if (pRenderNode != nullptr)
			{
				pRenderNode->Hide(hide);
			}
		}
	}
}

bool CEntityComponentUIRenderToTexture::GetUseCamera() const
{
	return m_useRTTCamera;
}

void CEntityComponentUIRenderToTexture::SetUseCamera(bool enable)
{
	m_useRTTCamera = enable;
	if (m_pRTTObjects[0] != nullptr)
	{
		m_pRTTObjects[0]->MT_UpdateCamera(enable ? &m_rttCamera : nullptr);
	}
}

CCamera& CEntityComponentUIRenderToTexture::GetCamera()
{
	return m_rttCamera;
}

const STag& CEntityComponentUIRenderToTexture::GetPickableTag() const
{
	return m_pickableTag;
}

void CEntityComponentUIRenderToTexture::RegisterWithExternalSystems()
{
	CreateRTTO();

	TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
	if (pUIOwner)
	{
		return;
	}

	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (params.m_secondaryTarget.HasValue() || params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon())
	{
		float calculatedAspect = 0.0f;
		const ECalculateAspectRatioResult result = CalculateGeometryAspectRatio(calculatedAspect, m_hostBounds, m_offset);
		if (result == static_cast<ECalculateAspectRatioResult>(0))
		{
			m_aspectRatio = (params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon()) ? calculatedAspect : params.m_aspectRatioOverride;
		}
		else if (result == static_cast<ECalculateAspectRatioResult>(1))
		{
			m_aspectRatio = (params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon()) ? 1.0f : params.m_aspectRatioOverride;
		}
		else if (result == static_cast<ECalculateAspectRatioResult>(2))
		{
			m_isUpdatingForAspectChange = true;
			EnableComponentUpdate(EComponentUpdate_0);
		}
	}
	else
	{
		m_aspectRatio = params.m_aspectRatioOverride;
		m_hostBounds.Reset();
		m_hostBounds.Add(Vec3_tpl<float>(-0.5f * m_aspectRatio, 0.0f, -0.5f));
		m_hostBounds.Add(Vec3_tpl<float>(0.5f * m_aspectRatio, 0.0f, 0.5f));
	}

	if (m_pRTTObjects[0] != nullptr)
	{
		m_pRTTObjects[0]->MT_SetAspectRatio((m_aspectRatio > 0.0f) ? m_aspectRatio : 1.0f);
	}
}

void CEntityComponentUIRenderToTexture::UnregisterFromExternalSystems()
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	if (params.m_directRenderStage != IRenderToTextureObject::eNone)
	{
		IFlashUI* pFlashUI = gEnv->pFlashUI;
		if (pFlashUI != nullptr)
		{
			pFlashUI->RemoveResolutionChangeListener(this);
		}
	}

	DestroyRTTO();
	ClearPool();
	DestroyRTTO();
}

void CEntityComponentUIRenderToTexture::ClearPool()
{
	m_retainedRTTO.clear();
	m_releasedRTTO.clear();
}

void CEntityComponentUIRenderToTexture::CreateRTTO()
{
	IEntity* pEntity = GetEntity();
	if (pEntity->CheckFlags(ENTITY_FLAG_UI_PREVIEW))
	{
		return;
	}

	unsigned int primaryWrapperIdx = 2;
	TComponentPtr<const IEntityComponentUIOwner> pUIOwner = GetComponent<IEntityComponentUIOwner>();
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());

	CryStackStringT<char, 512> hostName;
	if (pEntity != nullptr)
	{
		hostName.append(pEntity->GetName());
	}
	else
	{
		hostName.append("?");
	}
	hostName.append(" (");
	if (pUIOwner)
	{
		hostName.append(pUIOwner->GetElementName());
	}
	else
	{
		hostName.append("?");
	}
	hostName.append(")");

	if (m_pRTTObjects[0] == nullptr)
	{
		m_renderNodeIncludeCount = 0;

		CryStackStringT<char, 512> rttoName = hostName;
		rttoName.append(" Primary");

		m_pRTTObjects[0] = CreateRTTOImpl(
			rttoName.c_str(),
			params.m_directRenderStage,
			m_aspectRatio,
			params.m_renderType,
			params.m_transparentListDepthBias);

		if (m_pRTTObjects[0] != nullptr)
		{
			primaryWrapperIdx = 0;

			if (pUIOwner)
			{
				pUIOwner->SetRTTObjectId(UIRenderToTextureTarget::Primary, m_pRTTObjects[0]->MT_GetID());
			}

			if (!params.m_hideRenderNodeOnUnload && !params.m_fallbackTextureOnOnload.empty())
			{
				static const cig::static_function_name s_loadFallbackFn("class _smart_ptr<class ITexture> __cdecl CEntityComponentUIRenderToTexture::LoadFallbackTexture(void) const");
				_smart_ptr<ITexture> pFallbackTexture = gEnv->pRenderer->EF_LoadTexture(
					params.m_fallbackTextureOnOnload.c_str(),
					0x40000u,
					0,
					EProfiledSubsystem::UI,
					s_loadFallbackFn);

				if (pFallbackTexture != nullptr)
				{
					const int maxDim = std::max(pFallbackTexture->GetWidth(), pFallbackTexture->GetHeight());
					if (maxDim > 128)
					{
						cigHandleDataAssertDynamicMessageImpl(
							params.m_fallbackTextureOnOnload.c_str(),
							EDevTeam::UITech,
							"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIRenderToTexture.cpp:1224;[UI RenderToTexture] Entity '%s' is using a fallback texture with dimensions of '%d' x '%d' which is too large.\nPlease specify a texture with width and height smaller than '%d.",
							GetEntity()->GetName(),
							pFallbackTexture->GetWidth(),
							pFallbackTexture->GetHeight(),
							128);
						pFallbackTexture = nullptr;
					}
				}

				m_pRTTObjects[0]->MT_SetFallbackTexture(pFallbackTexture);
			}

			if (!params.m_compositeMaterialName.empty())
			{
				if (params.m_directRenderStage != IRenderToTextureObject::eNone)
				{
					_smart_ptr<IMaterial> pCompositeMaterial = gEnv->p3DEngine->GetMaterialManager()->LoadMaterial(
						params.m_compositeMaterialName.c_str(),
						true,
						0);

					if (pCompositeMaterial != nullptr)
					{
						m_pRTTObjects[0]->MT_SetCompositeMaterial(pCompositeMaterial);
					}
					else
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_ERROR,
							"[RenderToTexture] Composite material '%s' not for for Entity '%s'",
							params.m_compositeMaterialName.c_str(),
							GetEntity()->GetName());
					}
				}
				else
				{
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_ERROR,
						"[RenderToTexture] Composite material '%s' use for Entity '%s' when not a valid Direct Render Stage",
						params.m_compositeMaterialName.c_str(),
						GetEntity()->GetName());
				}
			}

			if (params.m_directRenderStage == IRenderToTextureObject::eNone && (m_hasGeometryComponent || m_forceShowRTT))
			{
				TComponentPtr<IEntityRenderProxy> pRenderProxy = QueryComponent<IEntityRenderProxy>();
				if (pRenderProxy)
				{
					IRenderNode* pRenderNode = pRenderProxy->GetRenderNode();
					if (pRenderNode != nullptr)
					{
						m_pRTTObjects[0]->MT_LinkTargetRenderNode(pRenderNode);
					}
				}
			}
		}
	}

	if (m_pRTTObjects[1] == nullptr && params.m_secondaryTarget.HasValue())
	{
		CryStackStringT<char, 512> rttoName = hostName;
		rttoName.append(" Secondary");

		m_pRTTObjects[1] = CreateRTTOImpl(
			rttoName.c_str(),
			IRenderToTextureObject::eNone,
			params.m_secondaryTarget.Get().m_staticAspectRatio,
			IRenderToTextureObject::eForward,
			params.m_transparentListDepthBias);

		if (m_pRTTObjects[1] != nullptr && pUIOwner)
		{
			primaryWrapperIdx = 1;
			pUIOwner->SetRTTObjectId(UIRenderToTextureTarget::Secondary, m_pRTTObjects[1]->MT_GetID());
		}
	}

	if (m_rttWrapperPtr == nullptr && primaryWrapperIdx < 2u)
	{
		m_rttWrapperPtr = std::make_shared<SRenderToTextureObjectWrapper>(m_pRTTObjects[primaryWrapperIdx]);
	}

	const RuntimeImageSource::Enum imageSource = params.m_runtimeImageSource;
	if (static_cast<unsigned int>(imageSource) > static_cast<unsigned int>(RuntimeImageSource::LAST))
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"imageSource >= RuntimeImageSource::FIRST && imageSource <= RuntimeImageSource::LAST;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\ICIGUI/RuntimeImageTypes.h:68;SCEvt_RegisterRuntimeImageSource : imageSource of %d out of bounds",
			static_cast<int>(imageSource));
	}

	SCEvt_RegisterRuntimeImageSource registerEvent(imageSource, m_rttWrapperPtr);
	QueueRuntimeImageEvent(*this, params.m_runtimeImageToAggregate, registerEvent);

	HideRenderNode(true);
}

IRenderToTextureObject* CEntityComponentUIRenderToTexture::RequestPooledRTTObject(const char* pName)
{
	const size_t retainedCount = m_retainedRTTO.size();
	CryStackStringT<char, 512> rttName;
	rttName.Format("%s_%llu_", GetEntity()->GetName(), retainedCount);
	if (pName != nullptr && pName[0] != '\0')
	{
		rttName.append(pName);
	}

	IRenderToTextureObject* pResult = nullptr;
	if (m_releasedRTTO.empty())
	{
		IRenderToTextureManager* pManager = gEnv->p3DEngine->GetRenderToTextureManager();
		if (pManager != nullptr)
		{
			_smart_ptr<IRenderToTextureObject> pRTTO = pManager->MT_CreateRenderToTextureObject(rttName.c_str(), 0, false, 0, -1);
			pResult = pRTTO.get();
			if (pResult != nullptr)
			{
				m_retainedRTTO.emplace(pResult);
				SetRTTODefaults(pResult);
			}
		}
	}
	else
	{
		std::set<_smart_ptr<IRenderToTextureObject>>::const_iterator it = m_releasedRTTO.begin();
		pResult = it->get();
		if (pResult != nullptr)
		{
			m_retainedRTTO.emplace(pResult);
			SetRTTODefaults(pResult);
		}
		m_releasedRTTO.erase(it);
		pResult->MT_SetName(rttName.c_str());
	}

	return pResult;
}

void CEntityComponentUIRenderToTexture::ReleasePooledRTTObject(IRenderToTextureObject*& pRTTO)
{
	if (pRTTO == nullptr)
	{
		return;
	}

	m_releasedRTTO.emplace(pRTTO);
	pRTTO->MT_UpdateCamera(nullptr);
	pRTTO->MT_SetFlashPlayer(nullptr, 0, false, false);
	pRTTO->MT_SetFlags(IRenderToTextureObject::eEnabled, false);
	pRTTO->MT_SetFlags(IRenderToTextureObject::eStreamingActive, false);
	pRTTO->MT_SetFlags(IRenderToTextureObject::eRequiresZoneQuery, false);
	pRTTO->MT_SetFlags(IRenderToTextureObject::eStaticContent, false);
	pRTTO->MT_SetFlags(IRenderToTextureObject::eTriggerStaticRenderUpdate, false);

	for (std::set<_smart_ptr<IRenderToTextureObject>>::const_iterator it = m_retainedRTTO.begin(); it != m_retainedRTTO.end(); ++it)
	{
		if (it->get() == pRTTO)
		{
			m_retainedRTTO.erase(it);
			break;
		}
	}

	pRTTO = nullptr;
}

CEntityComponentUIRenderToTexture::SEnhancedReality* CEntityComponentUIRenderToTexture::AcquireEnhancedReality()
{
	if (m_enhancedReality == nullptr)
	{
		m_enhancedReality = std::make_unique<SEnhancedReality>();
	}
	return m_enhancedReality.get();
}

float CEntityComponentUIRenderToTexture::GetHostAspectRatio(UIRenderToTextureTarget::Enum targetId) const
{
	if (targetId == UIRenderToTextureTarget::Secondary)
	{
		const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
		if (params.m_secondaryTarget.HasValue())
		{
			return params.m_secondaryTarget.Get().m_staticAspectRatio;
		}
		cigHandleCodeAssertStaticMessage("false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIRenderToTexture.cpp:1316;[UI RenderToTexture] Secondary target not found");
	}
	return m_aspectRatio;
}

QuatT_tpl<float> CEntityComponentUIRenderToTexture::GetHostOffset()
{
	if (m_calculateOffset)
	{
		float aspectRatio = 0.0f;
		AABB_tpl<float> bounds(0.0f);
		CalculateGeometryAspectRatio(aspectRatio, bounds, m_offset);
		m_calculateOffset = false;
	}
	return m_offset;
}

AABB_tpl<float> CEntityComponentUIRenderToTexture::GetHostBounds(UIRenderToTextureTarget::Enum renderDestinationId) const
{
	if (renderDestinationId == UIRenderToTextureTarget::Secondary)
	{
		const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
		if (params.m_secondaryTarget.HasValue() && !params.m_secondaryTarget.Get().m_usePrimaryTargetBounds)
		{
			const float secondaryAspect = GetHostAspectRatio(UIRenderToTextureTarget::Secondary);
			return AABB_tpl<float>(Vec3_tpl<float>(0.0f, 0.0f, 0.0f), Vec3_tpl<float>(secondaryAspect, 1.0f, 1.0f));
		}
	}
	return m_hostBounds;
}

bool CEntityComponentUIRenderToTexture::GetIsDirectRenderStage(UIRenderToTextureTarget::Enum renderDestinationId) const
{
	const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
	return renderDestinationId != UIRenderToTextureTarget::Secondary && params.m_directRenderStage != IRenderToTextureObject::eNone;
}

void CEntityComponentUIRenderToTexture::Update(const SEntityUpdateContext& ctx)
{
	if (m_isUpdatingForAspectChange)
	{
		float aspectRatio = 0.0f;
		const ECalculateAspectRatioResult result = CalculateGeometryAspectRatio(aspectRatio, m_hostBounds, m_offset);
		if (result == static_cast<ECalculateAspectRatioResult>(2))
		{
			return;
		}

		const SUIRenderToTextureEntityComponentParams& params = static_cast<const SUIRenderToTextureEntityComponentParams&>(GetDataCoreParams());
		float newAspectRatio = 1.0f;
		if (result == static_cast<ECalculateAspectRatioResult>(1))
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_ERROR,
				"[RenderToTexture] Failed to retrieve aspect ratio for entity '%s'",
				GetEntity()->GetName());
			newAspectRatio = 1.0f;
		}
		else if (params.m_aspectRatioOverride <= std::numeric_limits<float>::epsilon())
		{
			newAspectRatio = aspectRatio;
		}
		else
		{
			newAspectRatio = params.m_aspectRatioOverride;
		}

		if (m_pRTTObjects[0] != nullptr)
		{
			m_pRTTObjects[0]->MT_UpdateCamera(m_useRTTCamera ? &m_rttCamera : nullptr);
			m_pRTTObjects[0]->MT_SetAspectRatio((newAspectRatio > 0.0f) ? newAspectRatio : 1.0f);
		}

		if (m_aspectRatio != newAspectRatio)
		{
			m_aspectRatio = newAspectRatio;
			SCEvtNotify_AspectRatioChange aspectEvent;
			aspectEvent.m_aspectRatio = m_aspectRatio;
			GetLegacyEventSystem()->DispatchNotifyEvent(aspectEvent);
		}

		SCEvtNotify_GeomBoundsChange primaryBoundsEvent;
		primaryBoundsEvent.m_bounds = m_hostBounds;
		primaryBoundsEvent.m_offset = m_offset;
		primaryBoundsEvent.m_isSecondaryTarget = false;
		GetLegacyEventSystem()->DispatchNotifyEvent(primaryBoundsEvent);

		if (params.m_secondaryTarget.HasValue() && params.m_secondaryTarget.Get().m_usePrimaryTargetBounds)
		{
			SCEvtNotify_GeomBoundsChange secondaryBoundsEvent;
			secondaryBoundsEvent.m_bounds = m_hostBounds;
			secondaryBoundsEvent.m_offset = m_offset;
			secondaryBoundsEvent.m_isSecondaryTarget = true;
			GetLegacyEventSystem()->DispatchNotifyEvent(secondaryBoundsEvent);
		}

		m_isUpdatingForAspectChange = false;
	}

	if (m_isUpdatingForCameraRotation)
	{
		m_isUpdatingForCameraRotation = m_pGrabCameraController->Update(ctx.fFrameTime);
		if (m_pGrabCameraController->DoesCameraNeedUpdating())
		{
			const float halfFovTan2 = tanf(m_fov * 0.5f) * 2.0f;
			const float camDistance = (m_pGrabCameraController->GetDistanceFactor() + m_minimumDistance) / halfFovTan2;
			const Quat_tpl<double>& orientation = m_pGrabCameraController->GetOrientation();
			const Vec3_tpl<double>& focusPoint = m_pGrabCameraController->GetCameraFocus();
			const Vec3_tpl<double> camPos = focusPoint + orientation * Vec3_tpl<double>(0.0, -static_cast<double>(camDistance), 0.0);
			const Matrix34_tpl<double> mat(orientation, camPos);

			m_cameraMT = Matrix34_tpl<float>(mat);
			m_rttCamera.SetMatrixNoUpdate(mat, gEnv->nMainFrameID);
			m_rttCamera.UpdateFrustum();
			m_rttCamera.SetFrustum(1920, 1080, m_fov, m_nearClip, camDistance + m_farClip, 1.0f);

			if (m_pRTTObjects[0] != nullptr)
			{
				m_pRTTObjects[0]->MT_UpdateCamera(&m_rttCamera);
			}
		}
	}

	if (!m_isUpdatingForAspectChange && !m_isUpdatingForCameraRotation)
	{
		DisableComponentUpdate(EComponentUpdate_0);
	}
}

bool CEntityComponentUIRenderToTexture::GetPickableIsActive() const
{
	return m_pRTTObjects[0] != nullptr;
}

float CEntityComponentUIRenderToTexture::GetPickableAspectRatio() const
{
	return m_aspectRatio;
}

void CEntityComponentUIRenderToTexture::DebugUpdate(Vec2_tpl<float>& rScreenPos, const SEntityUpdateContext& rContext)
{
	(void)rScreenPos;
	(void)rContext;
	IRenderAuxGeom* pAuxGeom = gEnv->pSystem->GetIRenderer()->GetIRenderAuxGeom();
	if (pAuxGeom != nullptr)
	{
		if (m_calculateOffset)
		{
			float aspectRatio = 0.0f;
			AABB_tpl<float> bounds(0.0f);
			CalculateGeometryAspectRatio(aspectRatio, bounds, m_offset);
			m_calculateOffset = false;
		}

		const QuatT_tpl<double> entityTransform = GetEntity()->GetWorldTransform();
		const QuatT_tpl<double> debugTransform = entityTransform * QuatT_tpl<double>(m_offset);
		pAuxGeom->DrawAxis(debugTransform, 1.0f, true, -1);
	}
}
