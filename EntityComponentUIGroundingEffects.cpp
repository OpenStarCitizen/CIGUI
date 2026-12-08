#include "StdAfx.h"
#include "EntityComponentUIGroundingEffects.h"

#include <ICIGUI/IPrimitiveRenderNode.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IRenderNode.h>
#include <CryCore/Math/Cry_Camera.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/IUIEntityServiceWrapper.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <tuple>

CIGInplaceTrie<EComponentTypeIndex>::SEntry SUIGroundingEffectsEntityComponentParams::GetComponentIdFromRecord() const
{
	return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIGroundingEffects");
}

const char* SUIGroundingEffectsEntityComponentParams::GetTypeName() const
{
	return "UIGroundingEffectsEntityComponentParams";
}

const CStringHash SUIGroundingEffectsEntityComponentParams::GetTypeNameHash() const
{
	static unsigned int hashId = CStringHash("UIGroundingEffectsEntityComponentParams").GetHash();
	return CStringHash(hashId);
}

void SUIGroundingEffectsEntityComponentParams::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static CRecordCreator<SUIGroundingEffectsEntityComponentParams> creator;
	static SDataCoreFieldDesc defs[] =
	{
		{ "manualEnable", offsetof(SUIGroundingEffectsEntityComponentParams, m_manualEnable), sizeof(bool), eDataCoreFieldType_Bool, false, nullptr },
		{ "materialName", offsetof(SUIGroundingEffectsEntityComponentParams, m_materialName), sizeof(DCString), eDataCoreFieldType_String, false, nullptr },
		{ "rayGradientToTextureRatio", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayGradientToTextureRatio), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayExtensionFactor", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayExtensionFactor), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayBaseOpacity", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayBaseOpacity), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayFlickerOpacity", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayFlickerOpacity), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayPulseOpacity", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayPulseOpacity), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayPulseTime", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayPulseTime), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayMinSaturation", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayMinSaturation), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayMaxDistance", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayMaxDistance), sizeof(float), eDataCoreFieldType_Single, false, nullptr },
		{ "rayOriginPoints", offsetof(SUIGroundingEffectsEntityComponentParams, m_rayOriginPoints), sizeof(DataCoreArray<SVec3Def>), eDataCoreFieldType_Array, true, nullptr },
		{ nullptr, 0, 0, 0, false, nullptr }
	};
	pDC->RegisterStruct(typeName, &creator, defs, 11u, "DataForgeComponentParams", bDoPostLoad, sizeof(SUIGroundingEffectsEntityComponentParams));
}

struct EntityComponentUIGroundingEffectsAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIGroundingEffects> _creator(18);
		IComponent::RegisterComponentFactory(&_creator);
	}

	virtual void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();
		SUIGroundingEffectsEntityComponentParams::Register("UIGroundingEffectsEntityComponentParams", pDC, false);
	}
};

static EntityComponentUIGroundingEffectsAutoRegComponent g__EntityComponentUIGroundingEffectsAutoRegComponent;

CEntityComponentUIGroundingEffects::CEntityComponentUIGroundingEffects()
	: m_raysSlotId(0)
	, m_pParams(nullptr)
{
}

void CEntityComponentUIGroundingEffects::PostInitialize()
{
	if (IEntity* pEntity = GetEntity())
	{
		m_pEntityService = pEntity->GetComponent<IEntityComponentUIEntityService>();
		m_pPrimitiveService = pEntity->GetComponent<IEntityComponentUIPrimitiveRenderNode>();
	}
	else
	{
		m_pEntityService = TComponentPtr<IEntityComponentUIEntityService>();
		m_pPrimitiveService = TComponentPtr<IEntityComponentUIPrimitiveRenderNode>();
	}

	if (!m_pPrimitiveService)
	{
		CRY_ASSERT_MESSAGE(
			m_pPrimitiveService,
			"%s - Grounding Effects component requires UI primitive service component - entity details: %s",
			"CEntityComponentUIGroundingEffects::PostInitialize",
			GetEntity()->GetEntityTextDescription().c_str());
	}

	if (m_pPrimitiveService)
	{
		const SUIGroundingEffectsEntityComponentParams& params = static_cast<const SUIGroundingEffectsEntityComponentParams&>(GetDataCoreParams());
		if (params.m_rayBaseOpacity > 0.0f && !params.m_manualEnable)
		{
			EnableComponentUpdate(EComponentUpdate_0);
		}
	}

	m_pParams = &static_cast<const SUIGroundingEffectsEntityComponentParams&>(GetDataCoreParams());
	if (IDataCore* pDataCore = gEnv->pSystem->GetIDataCore())
	{
		pDataCore->RegisterObserver(&m_recordObserver);
		m_recordObserver.m_ObservedType = "EntityClassDefinition";
		m_recordObserver.m_Funk = functor(*this, &CEntityComponentUIGroundingEffects::DcRefreshItemRecord);
	}
}

void CEntityComponentUIGroundingEffects::Done()
{
	ClearRayPrims();
	m_rttTransforms.clear();
}

void CEntityComponentUIGroundingEffects::DcRefreshItemRecord(const char* recordName, RecordUpdateType type)
{
	if (type == eRecordUpdateType_Updated)
	{
		if (IEntity* pEntity = GetEntity())
		{
			if (m_pParams != nullptr)
			{
				if (IEntityClass* pClass = pEntity->GetClass())
				{
					if (const IDataCoreRecordWrapper* pRecordWrapper = pClass->GetDataCoreRecord())
					{
						if (std::strcmp(pRecordWrapper->GetName(), recordName) == 0)
						{
							IDataCore* pDataCore = gEnv->pSystem->GetIDataCore();
							const DataCoreRecordRef<SCEntityClass> record = pDataCore->GetRecord<SCEntityClass>(CryStringT<char>(recordName));
							if (const SCEntityClass* pRoot = record.GetRootStruct())
							{
								const CIGInplaceTrie<EComponentTypeIndex>::SEntry id = m_pParams->GetComponentIdFromRecord();
								for (const DataCoreStructPtr<SDataCoreComponentParams>& pCompParams : pRoot->m_components)
								{
									if (pCompParams && pCompParams->GetComponentIdFromRecord() == id)
									{
										m_pParams = static_cast<const SUIGroundingEffectsEntityComponentParams*>(pDataCore->CloneRecord(pCompParams.get()));
										DisableComponentUpdate(EComponentUpdate_0);
										if (m_pPrimitiveService)
										{
											const SUIGroundingEffectsEntityComponentParams& params = GetParams();
											if (params.m_rayBaseOpacity > 0.0f && !params.m_manualEnable)
											{
												EnableComponentUpdate(EComponentUpdate_0);
											}
										}
										break;
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

void CEntityComponentUIGroundingEffects::HandleComponentEvent(const SCEvt_RegisterRuntimeImageSource& evt)
{
	if (static_cast<unsigned int>(evt.m_imageSource - 1) <= 0xDu)
	{
		if (!GetEntity()->IsGarbage())
		{
			for (SRegisteredRuntimeImage& registered : m_registeredRuntimeImages)
			{
				if (registered.m_imageType == evt.m_imageSource)
				{
					registered.m_pRTTWrapper = evt.m_rttWrapperPtr;
					return;
				}
			}
			m_registeredRuntimeImages.emplace_back(evt.m_rttWrapperPtr, evt.m_imageSource);
		}
	}
}

void CEntityComponentUIGroundingEffects::HandleComponentEvent(const SCEvt_UnregisterRuntimeImageSource& evt)
{
	if (static_cast<unsigned int>(evt.m_imageSource - 1) <= 0xDu)
	{
		for (size_t i = 0; i < m_registeredRuntimeImages.size(); ++i)
		{
			if (m_registeredRuntimeImages[i].m_imageType == evt.m_imageSource)
			{
				m_registeredRuntimeImages.erase(m_registeredRuntimeImages.begin() + i);
				break;
			}
		}
	}
}

void CEntityComponentUIGroundingEffects::HandleComponentEvent(const SCEvt_AddZonePositionExternalRays& evt)
{
	if (static_cast<unsigned int>(evt.m_imageSourceTarget - 1) > 0xDu)
	{
		CRY_ASSERT_MESSAGE(false, "%s - Invalid image source supplied!", "CEntityComponentUIGroundingEffects::HandleComponentEvent");
		return;
	}

	eastl::vector<SGroundingEffectsZonePositionExternalRayData, eastl::allocator>& bucket = m_zonePositionExternalRayRTIBuckets.at(static_cast<size_t>(evt.m_imageSourceTarget));
	bucket.reserve(evt.m_rays.size());

	if (evt.m_replaceExistingEntries)
	{
		const size_t initialSize = bucket.size();
		size_t searchIndex = 0;
		for (const SGroundingEffectsZonePositionExternalRayData& ray : evt.m_rays)
		{
			bool replaced = false;
			while (searchIndex < initialSize && !replaced)
			{
				if (bucket[searchIndex].m_pComponent == evt.m_pComponent)
				{
					bucket[searchIndex] = ray;
					replaced = true;
				}
				++searchIndex;
			}
			if (!replaced)
			{
				bucket.push_back(ray);
			}
		}
		if (initialSize == bucket.size())
		{
			ClearExternalRays(bucket, evt.m_pComponent, searchIndex);
		}
	}
	else
	{
		for (const SGroundingEffectsZonePositionExternalRayData& ray : evt.m_rays)
		{
			bucket.push_back(ray);
		}
	}
}

void CEntityComponentUIGroundingEffects::Update(const SEntityUpdateContext& ctx)
{
	CIG_PROFILE_SCOPE_ENTITY("CEntityComponentUIGroundingEffects::Update", GetEntity()->GetProfilingHandle());

	if (!m_pPrimitiveService)
	{
		return;
	}

	const Matrix34_tpl<double> entityTMInv_ws = Matrix34_tpl<double>(GetEntity()->GetWorldTM()).GetInverted();
	const float frameTime = ctx.fFrameTime;
	const int frameId = ctx.nFrameID;

	if (m_pEntityService)
	{
		m_pEntityService->ForEachActiveEntry([&entityTMInv_ws, &frameTime, &frameId, this](int id, const IUIEntityServiceWrapper& rWrapper) -> void
		{
			if (!rWrapper.IsIncludeInGroundingEffects())
			{
				return;
			}
			const IEntityPtr entityPtr = rWrapper.GetEntity();
			if (!entityPtr)
			{
				return;
			}
			IEntity* pEntity = entityPtr.get();
			if (pEntity == nullptr)
			{
				return;
			}
			TComponentPtr<const IEntityRenderProxy> pRenderProxy = pEntity->GetComponent<IEntityRenderProxy>();
			if (!pRenderProxy || pEntity->IsHidden())
			{
				return;
			}
			const float alpha = pRenderProxy->GetSilhouetteAlpha();
			const ColorB rawCol = pRenderProxy->GetSilhouetteColor();
			Color_tpl<float> objectCol(
				static_cast<float>(rawCol.r) / 255.0f,
				static_cast<float>(rawCol.g) / 255.0f,
				static_cast<float>(rawCol.b) / 255.0f,
				(static_cast<float>(rawCol.a) / 255.0f) * alpha);
			if (objectCol.a == 0.0f || (objectCol.r == 0.0f && objectCol.g == 0.0f && objectCol.b == 0.0f))
			{
				return;
			}
			AABB_tpl<double> bounds_ws(AABB_tpl<double>::RESET);
			pRenderProxy->GetWorldBounds(bounds_ws, true);
			float objectRadius = 0.0f;
			if (!bounds_ws.IsReset())
			{
				const Vec3_tpl<double> extents = bounds_ws.GetExtents();
				objectRadius = static_cast<float>(std::max(extents.x, std::max(extents.y, extents.z)));
			}
			if (objectRadius <= 0.0f)
			{
				return;
			}
			Vec3_tpl<double> objectPos_ws = bounds_ws.GetCenter();
			if (const SRTTTransform* pTransform = GetOrCreateRTTTransform(rWrapper.GetRTTOwner()))
			{
				if (!pTransform->GetTransformed(objectPos_ws, objectRadius))
				{
					return;
				}
			}
			UpdateRay(reinterpret_cast<uint64>(&rWrapper), entityTMInv_ws, objectPos_ws, objectCol, objectRadius, frameTime, frameId);
		});
	}

	m_pPrimitiveService->ForEachRenderNode([&entityTMInv_ws, &frameTime, &frameId, this](
		unsigned int slotId,
		unsigned char renderLayer,
		const _smart_ptr<IMaterial>& rMaterial,
		const CCamera& rCamera,
		const QuatTS_tpl<double>& rTransform_ws,
		const char* szName,
		IPrimitiveRenderNode* pRenderNode,
		IBuildingBlocksRenderToTextureOwner* pRTTOwner) -> void
	{
		if (slotId == m_raysSlotId || pRenderNode == nullptr)
		{
			return;
		}
		const SRTTTransform* pTransform = GetOrCreateRTTTransform(pRTTOwner);
		pRenderNode->ForEachPrimitive(rCamera, rTransform_ws, [&entityTMInv_ws, &frameTime, &frameId, pTransform, this](
			const IRenderPrimitive& rPrim,
			const Vec3_tpl<float>& rExtents,
			float radius,
			const Vec3_tpl<double>& rPos_ws) -> void
		{
			if (!rPrim.GetIsIncludedInGroundingEffects() || rPrim.IsHidden() || radius <= 0.0f)
			{
				return;
			}
			const ColorB rawCol = rPrim.GetColor(false);
			const Color_tpl<float> objectCol(
				static_cast<float>(rawCol.r) / 255.0f,
				static_cast<float>(rawCol.g) / 255.0f,
				static_cast<float>(rawCol.b) / 255.0f,
				static_cast<float>(rawCol.a) / 255.0f);
			if (objectCol.a == 0.0f || (objectCol.r == 0.0f && objectCol.g == 0.0f && objectCol.b == 0.0f))
			{
				return;
			}
			Vec3_tpl<double> objectPos_ws = rPos_ws;
			float objectRadius = radius;
			if (pTransform != nullptr && !pTransform->GetTransformed(objectPos_ws, objectRadius))
			{
				return;
			}
			UpdateRay(reinterpret_cast<uint64>(&rPrim), entityTMInv_ws, objectPos_ws, objectCol, objectRadius, frameTime, frameId);
		});
	});

	for (const SRegisteredRuntimeImage& regImage : m_registeredRuntimeImages)
	{
		if (static_cast<unsigned int>(regImage.m_imageType - 1) <= 0xDu)
		{
			const eastl::vector<SGroundingEffectsZonePositionExternalRayData, eastl::allocator>& extRays = m_zonePositionExternalRayRTIBuckets[static_cast<size_t>(regImage.m_imageType)];
			if (!extRays.empty())
			{
				std::shared_ptr<SRenderToTextureObjectWrapper> rttWrapper = regImage.m_pRTTWrapper.lock();
				_smart_ptr<const IRenderToTextureObject> pRTTO = rttWrapper != nullptr ? rttWrapper->m_pRTTO : nullptr;
				if (pRTTO != nullptr && const_cast<IRenderToTextureObject*>(pRTTO.get())->MT_GetNumRenderNodes() != 0)
				{
					const SRTTTransform rttTransform(pRTTO.get());
					if (rttTransform.m_transformType != SRTTTransform::eNone)
					{
						for (const SGroundingEffectsZonePositionExternalRayData& rayData : extRays)
						{
							float radius = rayData.m_radius;
							if (radius > 0.0f && rayData.m_color.a > 0.0f && (rayData.m_color.r > 0.0f || rayData.m_color.g > 0.0f || rayData.m_color.b > 0.0f))
							{
								const unsigned int mainFrameId = gEnv->_real_nMainFrameID;
								Vec3_tpl<double> objectPos_ws(0.0, 0.0, 0.0);
								if (IZone* pZone = rayData.m_position.GetZone())
								{
									pZone->ConvertZoneSpaceToWorldSpace(objectPos_ws, rayData.m_position, mainFrameId);
								}
								else
								{
									objectPos_ws = rayData.m_position;
								}
								if (rttTransform.GetTransformed(objectPos_ws, radius))
								{
									UpdateRay(reinterpret_cast<uint64>(&rayData), entityTMInv_ws, objectPos_ws, rayData.m_color, radius, frameTime, frameId);
								}
							}
						}
					}
				}

				const VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>, std::less<int>, std::allocator<std::pair<int, std::weak_ptr<SRenderToTextureObjectWrapper>>>>& volumes = m_runtimeVolumes.at(static_cast<size_t>(regImage.m_imageType));
				for (const std::pair<int, std::weak_ptr<SRenderToTextureObjectWrapper>>& volEntry : volumes)
				{
					if (std::shared_ptr<SRenderToTextureObjectWrapper> volWrapper = volEntry.second.lock())
					{
						if (const IRenderToTextureObject* pVolRTTO = volWrapper->m_pRTTO.get())
						{
							if (const_cast<IRenderToTextureObject*>(pVolRTTO)->MT_GetNumRenderNodes() != 0)
							{
								const SRTTTransform volTransform(pVolRTTO);
								if (volTransform.m_transformType != SRTTTransform::eNone)
								{
									for (const SGroundingEffectsZonePositionExternalRayData& rayData : extRays)
									{
										float radius = rayData.m_radius;
										if (radius > 0.0f && rayData.m_color.a > 0.0f && (rayData.m_color.r > 0.0f || rayData.m_color.g > 0.0f || rayData.m_color.b > 0.0f))
										{
											const unsigned int mainFrameId = gEnv->_real_nMainFrameID;
											Vec3_tpl<double> objectPos_ws(0.0, 0.0, 0.0);
											if (IZone* pZone = rayData.m_position.GetZone())
											{
												pZone->ConvertZoneSpaceToWorldSpace(objectPos_ws, rayData.m_position, mainFrameId);
											}
											else
											{
												objectPos_ws = rayData.m_position;
											}
											if (volTransform.GetTransformed(objectPos_ws, radius))
											{
												UpdateRay(reinterpret_cast<uint64>(&rayData), entityTMInv_ws, objectPos_ws, rayData.m_color, radius, frameTime, frameId);
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}

	if (m_raysSlotId == 0 && !m_rayPrims.empty())
	{
		if (m_pPrimitiveService)
		{
			m_raysSlotId = m_pPrimitiveService->AllocateSlot(GetParams().m_materialName.c_str(), false);
		}
		for (std::pair<const uint64, SRayPrimData>& entry : m_rayPrims)
		{
			if (m_pPrimitiveService)
			{
				m_pPrimitiveService->AddPrimitive(m_raysSlotId, &entry.second.m_rayPrim);
			}
		}
	}

	TrimRayPrims(frameId);
	m_rttTransforms.clear();
}

void CEntityComponentUIGroundingEffects::UpdateRay(
	uint64 objectPtrHash,
	const Matrix34_tpl<double>& rEntityTMInv_ws,
	const Vec3_tpl<double>& rObjectPos_ws,
	const Color_tpl<float>& objectColor,
	float objectRadius,
	float frameTime,
	int frameId)
{
	CIG_PROFILE_SCOPE_ENTITY("CEntityComponentUIGroundingEffects::UpdateRay", GetEntity()->GetProfilingHandle());

	if (!m_pPrimitiveService)
	{
		return;
	}

	const Vec3_tpl<double> objectPos_ls = rEntityTMInv_ws.TransformPoint(rObjectPos_ws);
	Vec3_tpl<double> originPos_ls(0.0, 0.0, 0.0);

	const SUIGroundingEffectsEntityComponentParams& params = GetParams();
	double minDistSq = params.m_rayOriginPoints.empty() ? (objectPos_ls - originPos_ls).GetLengthSquared() : 1e12;
	for (const SVec3Def& originPoint : params.m_rayOriginPoints)
	{
		const Vec3_tpl<double> candidate(static_cast<double>(originPoint.x), static_cast<double>(originPoint.y), static_cast<double>(originPoint.z));
		const double distSq = (objectPos_ls - candidate).GetLengthSquared();
		if (distSq < minDistSq)
		{
			originPos_ls = candidate;
			minDistSq = distSq;
		}
	}

	if (objectPos_ls == originPos_ls)
	{
		return;
	}

	const float maxDistance = params.m_rayMaxDistance;
	if (minDistSq > static_cast<double>(maxDistance * maxDistance))
	{
		return;
	}

	const float randomVal = cry_frand();
	cig::phmap_adapter::node_hash_map<uint64, SRayPrimData, cig::hash<uint64>, cig::equal_to<uint64>, eastl::allocator>::iterator it = m_rayPrims.find(objectPtrHash);
	if (it == m_rayPrims.end())
	{
		SPrimitiveSegmentedQuad prim;
		prim.ReserveVertices(4u);
		prim.SetFlag(0x40u, false);
		prim.m_vUvSize = Vec2_tpl<float>(1.0f, 1.0f);

		SRayPrimData newRayData;
		newRayData.m_rayPrim = prim;
		newRayData.m_pulseTime = params.m_rayPulseTime * randomVal + params.m_rayPulseTime;
		newRayData.m_pulseOpacity = (1.0f - params.m_rayPulseOpacity) * randomVal + params.m_rayPulseOpacity;
		newRayData.m_lastUpdateFrameId = frameId;

		std::pair<cig::phmap_adapter::node_hash_map<uint64, SRayPrimData, cig::hash<uint64>, cig::equal_to<uint64>, eastl::allocator>::iterator, bool> emplaceResult =
			m_rayPrims.emplace(std::piecewise_construct, std::forward_as_tuple(objectPtrHash), std::forward_as_tuple(std::move(newRayData)));
		if (!emplaceResult.second)
		{
			return;
		}
		it = emplaceResult.first;
		if (m_raysSlotId != 0)
		{
			m_pPrimitiveService->AddPrimitive(m_raysSlotId, &it->second.m_rayPrim);
		}
	}

	SRayPrimData& rayData = it->second;
	float gradientToTextureRatio = params.m_rayGradientToTextureRatio;
	if (gradientToTextureRatio <= 0.0f)
	{
		gradientToTextureRatio = 1.0f;
	}

	const Vec3_tpl<double> rayDelta = objectPos_ls - originPos_ls;
	const Vec3_tpl<double> rayEnd_ls = objectPos_ls + rayDelta * static_cast<double>(params.m_rayExtensionFactor);

	const Vec3_tpl<double> camPos_ls = rEntityTMInv_ws.TransformPoint(gEnv->pSystem->GetViewCamera().GetPosition());
	const Vec3_tpl<double> toCam = camPos_ls - objectPos_ls;
	const Vec3_tpl<double> toOrigin = originPos_ls - objectPos_ls;
	const Vec3_tpl<double> sideDir = toCam.Cross(toOrigin).GetNormalizedSafe();
	const Vec3_tpl<double> halfWidthVec = sideDir * (static_cast<double>(objectRadius) / static_cast<double>(gradientToTextureRatio) * 0.5);

	rayData.m_rayPrim.ClearVertices();
	const Matrix34_tpl<float> identityTM(IDENTITY);
	rayData.m_rayPrim.AddSegmentVertexPair(identityTM, Vec3_tpl<float>(rayEnd_ls - halfWidthVec), Vec3_tpl<float>(originPos_ls - halfWidthVec));
	rayData.m_rayPrim.AddSegmentVertexPair(identityTM, Vec3_tpl<float>(rayEnd_ls + halfWidthVec), Vec3_tpl<float>(originPos_ls + halfWidthVec));
	rayData.m_lastUpdateFrameId = frameId;

	Color_tpl<float> adjustedColor = objectColor;
	if (params.m_rayMinSaturation > 0.0f)
	{
		float hue = 0.0f;
		float saturation = 0.0f;
		float value = 0.0f;
		adjustedColor.toHSV(hue, saturation, value);
		saturation = clamp_tpl(std::max(params.m_rayMinSaturation, saturation), 0.0f, 1.0f);
		hue = clamp_tpl(hue, 0.0f, 1.0f);
		value = clamp_tpl(value, 0.0f, 1.0f);
		adjustedColor.a = clamp_tpl(adjustedColor.a, 0.0f, 1.0f);
		adjustedColor.fromHSV(hue, saturation, value);
	}

	const float flickerFactor = (randomVal < 0.5f) ? 1.0f : params.m_rayFlickerOpacity;
	const float finalAlpha = std::abs(rayData.m_pulseOpacity) * (adjustedColor.a * params.m_rayBaseOpacity) * flickerFactor;

	SPrimitiveColorN<4> gradientCol;
	for (size_t i = 0; i < 4; ++i)
	{
		gradientCol.m_values[i] = Color_tpl<float>(adjustedColor.r, adjustedColor.g, adjustedColor.b, finalAlpha);
	}
	gradientCol.m_values[0].a = 0.0f;
	gradientCol.m_values[2].a = 0.0f;
	rayData.m_rayPrim.SetColor(gradientCol);

	const float pulseDelta = (rayData.m_pulseTime > 0.0f) ? std::max(0.0f, frameTime / rayData.m_pulseTime) : 0.0f;
	rayData.m_pulseOpacity += pulseDelta;
	if (rayData.m_pulseOpacity >= 1.0f)
	{
		rayData.m_pulseOpacity -= 2.0f;
	}
	else if (std::abs(rayData.m_pulseOpacity) < params.m_rayPulseOpacity)
	{
		rayData.m_pulseTime = randomVal * params.m_rayPulseTime + params.m_rayPulseTime;
		rayData.m_pulseOpacity = (params.m_rayPulseOpacity - std::abs(rayData.m_pulseOpacity)) + params.m_rayPulseOpacity;
	}
}

void CEntityComponentUIGroundingEffects::TrimRayPrims(int frameId)
{
	for (cig::phmap_adapter::node_hash_map<uint64, SRayPrimData, cig::hash<uint64>, cig::equal_to<uint64>, eastl::allocator>::iterator it = m_rayPrims.begin(); it != m_rayPrims.end();)
	{
		if (it->second.m_lastUpdateFrameId == frameId)
		{
			++it;
		}
		else
		{
			if (m_pPrimitiveService)
			{
				m_pPrimitiveService->RemovePrimitive(m_raysSlotId, &it->second.m_rayPrim);
			}
			it = m_rayPrims.erase(it);
		}
	}

	if (m_raysSlotId != 0 && m_rayPrims.empty())
	{
		if (m_pPrimitiveService)
		{
			m_pPrimitiveService->FreeSlot(m_raysSlotId);
		}
		m_raysSlotId = 0;
	}
}

void CEntityComponentUIGroundingEffects::ClearRayPrims()
{
	for (std::pair<const uint64, SRayPrimData>& entry : m_rayPrims)
	{
		if (m_pPrimitiveService)
		{
			m_pPrimitiveService->RemovePrimitive(m_raysSlotId, &entry.second.m_rayPrim);
		}
	}
	m_rayPrims.clear();

	if (m_raysSlotId != 0)
	{
		if (m_pPrimitiveService)
		{
			m_pPrimitiveService->FreeSlot(m_raysSlotId);
		}
		m_raysSlotId = 0;
	}
}

void CEntityComponentUIGroundingEffects::ClearExternalRays(eastl::vector<SGroundingEffectsZonePositionExternalRayData, eastl::allocator>& rBucket, TComponentPtr<const IComponent> pComponent, size_t startIndex)
{
	if (!rBucket.empty() && startIndex < rBucket.size())
	{
		if (pComponent)
		{
			eastl::vector<SGroundingEffectsZonePositionExternalRayData, eastl::allocator>::iterator it = std::remove_if(
				rBucket.begin() + startIndex,
				rBucket.end(),
				[pComponent](const SGroundingEffectsZonePositionExternalRayData& entry) -> bool
				{
					return entry.m_pComponent == pComponent;
				});
			rBucket.erase(it, rBucket.end());
		}
		else
		{
			rBucket.clear();
		}
	}
}

const CEntityComponentUIGroundingEffects::SRTTTransform* CEntityComponentUIGroundingEffects::GetOrCreateRTTTransform(const IBuildingBlocksRenderToTextureOwner* pRTTOwner)
{
	if (pRTTOwner == nullptr)
	{
		return nullptr;
	}
	const IRenderToTextureObject* pRTTO = pRTTOwner->GetRenderToTextureObject();
	if (pRTTO == nullptr || const_cast<IRenderToTextureObject*>(pRTTO)->MT_GetNumRenderNodes() == 0)
	{
		return nullptr;
	}
	const int rttoId = const_cast<IRenderToTextureObject*>(pRTTO)->MT_GetID();
	cig::phmap_adapter::node_hash_map<int, SRTTTransform, cig::hash<int>, cig::equal_to<int>, eastl::allocator>::iterator it = m_rttTransforms.find(rttoId);
	if (it == m_rttTransforms.end())
	{
		std::pair<cig::phmap_adapter::node_hash_map<int, SRTTTransform, cig::hash<int>, cig::equal_to<int>, eastl::allocator>::iterator, bool> emplaceResult =
			m_rttTransforms.emplace(std::piecewise_construct, std::forward_as_tuple(rttoId), std::forward_as_tuple(pRTTO));
		if (emplaceResult.second)
		{
			it = emplaceResult.first;
		}
	}
	return (it != m_rttTransforms.end()) ? &it->second : nullptr;
}

CEntityComponentUIGroundingEffects::SRTTTransform::SRTTTransform(const IRenderToTextureObject* pRTTO)
	: m_renderNodeTM(NAN)
	, m_sourceVolumeTransform_ws(Quat_tpl<double>(NAN, NAN, NAN, NAN), Vec3_tpl<double>(NAN, NAN, NAN), 1.0)
	, m_bounds_ls(AABB_tpl<float>::RESET)
	, m_transformType(ERTTTransformType::eNone)
	, m_pRTTPrim(nullptr)
	, m_pRTTPrimCamera(nullptr)
{
	m_bounds_ls.min = Vec3_tpl<float>(NAN, NAN, NAN);
	m_bounds_ls.max = Vec3_tpl<float>(NAN, NAN, NAN);
	m_sourceVolumeTransform_ws.t = Vec3_tpl<double>(NAN, NAN, NAN);

	if (pRTTO != nullptr)
	{
		const_cast<IRenderToTextureObject*>(pRTTO)->MT_ForEachRenderNode([this](const IRenderNode* pRenderNode) -> void
		{
			if (m_transformType == ERTTTransformType::eNone && pRenderNode != nullptr)
			{
				const EERType nodeType = pRenderNode->GetRenderNodeType();
				if (nodeType == eERType_PrimitiveRenderNode)
				{
					const IPrimitiveRenderNode* pPrimRenderNode = static_cast<const IPrimitiveRenderNode*>(pRenderNode);
					if (pPrimRenderNode->GetPrimCount() == 1)
					{
						m_pRTTPrim = pPrimRenderNode->GetPrimitive(0);
						if (m_pRTTPrim != nullptr)
						{
							m_pRTTPrimCamera = pPrimRenderNode->GetCamera();
							if (m_pRTTPrimCamera != nullptr)
							{
								m_RTTPrimDrawEnv = SPrimitiveDrawEnvironment();
								pPrimRenderNode->PopulateDrawEnvironment(m_RTTPrimDrawEnv, gEnv->pSystem->GetViewCamera(), pPrimRenderNode->GetWorldTM());
								m_renderNodeTM = m_RTTPrimDrawEnv.m_worldTM;
								m_pRTTPrim->GetLocalBBox(m_bounds_ls);
								m_transformType = ERTTTransformType::ePlane;
							}
						}
					}
				}
				else if (nodeType == eERType_HoloProjectorVolume)
				{
					const IHoloProjectorVolumeRenderNode* pHoloNode = static_cast<const IHoloProjectorVolumeRenderNode*>(pRenderNode);
					const IEntityPtr pSourceVolume = pHoloNode->GetParams().m_entityPtr;
					if (pSourceVolume)
					{
						QuatTS_tpl<double> volumeTM_ws;
						gEnv->pZoneSystem->GetTransform(volumeTM_ws, pHoloNode->m_zHandle, WORLD_SPACE);
						m_renderNodeTM = Matrix34_tpl<double>(volumeTM_ws);
						m_sourceVolumeTransform_ws = pSourceVolume->GetWorldTM();
						pHoloNode->GetLocalBBox(m_bounds_ls);
						m_transformType = ERTTTransformType::eVolume;
					}
				}
			}
		});
	}
}

bool CEntityComponentUIGroundingEffects::SRTTTransform::GetTransformed(Vec3_tpl<double>& rOUT_transformedPos_ws, float& rOUT_transformedRadius) const
{
	if (m_transformType == ERTTTransformType::eNone)
	{
		return true;
	}

	if (m_transformType == ERTTTransformType::ePlane)
	{
		if (m_pRTTPrim == nullptr || m_pRTTPrimCamera == nullptr || !m_pRTTPrimCamera->IsPointVisible(rOUT_transformedPos_ws))
		{
			return false;
		}

		Vec3_tpl<float> projectedCoords(-1.0f, -1.0f, -1.0f);
		m_pRTTPrimCamera->Project(rOUT_transformedPos_ws, projectedCoords, Vec2i(0, 0), Vec2i(0, 0), false);
		projectedCoords.x /= static_cast<float>(m_pRTTPrimCamera->GetViewSurfaceX());
		projectedCoords.y /= static_cast<float>(m_pRTTPrimCamera->GetViewSurfaceZ());
		if (projectedCoords.x < 0.0f || projectedCoords.x > 1.0f || projectedCoords.y < 0.0f || projectedCoords.y > 1.0f)
		{
			return false;
		}

		Vec3_tpl<float> rttUntransformedPos_ls(0.0f, 0.0f, 0.0f);
		if (!m_pRTTPrim->UnprojectUV(m_RTTPrimDrawEnv, Vec2_tpl<float>(projectedCoords.x, projectedCoords.y), rttUntransformedPos_ls))
		{
			return false;
		}

		const float dist = static_cast<float>((m_pRTTPrimCamera->GetPosition() - rOUT_transformedPos_ws).GetLength());
		CRY_ASSERT(!m_pRTTPrimCamera->IsOrthographic());
		const float fovHeight = 2.0f * dist * std::tan(0.5f * m_pRTTPrimCamera->GetFov());
		if (fovHeight <= 0.0f)
		{
			return false;
		}

		rOUT_transformedPos_ws = m_renderNodeTM.TransformPoint(Vec3_tpl<double>(rttUntransformedPos_ls));
		float primExtent = 0.0f;
		if (m_bounds_ls.min.x <= m_bounds_ls.max.x)
		{
			const Vec3_tpl<float> halfExtents = (m_bounds_ls.max - m_bounds_ls.min) * 0.5f;
			primExtent = std::max(halfExtents.x, std::max(halfExtents.y, halfExtents.z));
		}
		rOUT_transformedRadius = (2.0f * rOUT_transformedRadius / fovHeight) * primExtent;
		return true;
	}

	if (m_transformType == ERTTTransformType::eVolume)
	{
		float volExtent = 0.0f;
		if (m_bounds_ls.min.x <= m_bounds_ls.max.x)
		{
			const Vec3_tpl<float> halfExtents = (m_bounds_ls.max - m_bounds_ls.min) * 0.5f;
			volExtent = std::max(halfExtents.x, std::max(halfExtents.y, halfExtents.z));
		}

		const Vec3_tpl<double> posInSourceVolume_ls = m_sourceVolumeTransform_ws.GetInverted() * rOUT_transformedPos_ws;
		if (m_sourceVolumeTransform_ws.s < 0.0 || posInSourceVolume_ls.GetLengthSquared() > 1.0)
		{
			return false;
		}

		const Vec3_tpl<double> col0 = m_renderNodeTM.GetColumn0();
		const Vec3_tpl<double> col1 = m_renderNodeTM.GetColumn1();
		const Vec3_tpl<double> col2 = m_renderNodeTM.GetColumn2();
		const Vec3_tpl<double> crossDir = col0.GetNormalizedSafe().Cross(col1);
		const double detSign = (crossDir.GetNormalizedSafe().Dot(col2) < 0.0) ? -1.0 : 1.0;

		rOUT_transformedPos_ws = m_renderNodeTM.TransformPoint(posInSourceVolume_ls);
		const float maxRenderScale = std::max(
			static_cast<float>(detSign * col2.GetLength()),
			std::max(static_cast<float>(col1.GetLength()), static_cast<float>(col0.GetLength())));
		rOUT_transformedRadius = maxRenderScale * (volExtent / static_cast<float>(m_sourceVolumeTransform_ws.s)) * rOUT_transformedRadius;
		return true;
	}

	return false;
}
