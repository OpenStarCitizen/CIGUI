#pragma once

#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/VectorMap.h>
#include <CryCore/Events/UI/Events.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Matrix34.h>
#include <CryCore/Primitives/PrimitiveSegmentedQuad.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <ICIGUI/RuntimeImageTypes.h>
#include <eastl/array.h>
#include <eastl/vector.h>
#include <memory>

class CCamera;
struct IBuildingBlocksRenderToTextureOwner;
struct IEntityComponentUIEntityService;
struct IEntityComponentUIPrimitiveRenderNode;
struct IRenderPrimitive;
struct IRenderToTextureObject;
struct SCEvt_AddZonePositionExternalRays;
struct SCEvt_ClearZonePositionExternalRays;
struct SCEvt_GroundingEffectsDisable;
struct SCEvt_GroundingEffectsEnable;
struct SCEvt_RegisterRuntimeImageSource;
struct SCEvt_RegisterRuntimeVolume;
struct SCEvt_UnregisterRuntimeImageSource;
struct SCEvt_UnregisterRuntimeVolume;
struct SGroundingEffectsZonePositionExternalRayData;
struct SRenderToTextureObjectWrapper;

struct SUIGroundingEffectsEntityComponentParams : public SDataCoreComponentParams
{
	bool m_manualEnable = false;
	DCString m_materialName;
	float m_rayGradientToTextureRatio = 0.0f;
	float m_rayExtensionFactor = 0.0f;
	float m_rayBaseOpacity = 0.0f;
	float m_rayFlickerOpacity = 0.0f;
	float m_rayPulseOpacity = 0.0f;
	float m_rayPulseTime = 0.0f;
	float m_rayMinSaturation = 0.0f;
	float m_rayMaxDistance = 0.0f;
	DataCoreArray<SVec3Def> m_rayOriginPoints;

	virtual ~SUIGroundingEffectsEntityComponentParams() override = default;
	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override { return "DataForgeComponentParams"; }
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override { return CStringHash("DataForgeComponentParams"); }
	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);
};

class CEntityComponentUIGroundingEffects : public IComponent
{
public:
	enum EHiddenReason : uint8
	{
		eHR_Hidden = 0
	};

	struct SRTTTransform
	{
		enum ERTTTransformType : uint8
		{
			eNone = 0,
			ePlane = 1,
			eVolume = 2
		};

		explicit SRTTTransform(const IRenderToTextureObject* pRTTO);
		bool GetTransformed(Vec3_tpl<double>& rOUT_transformedPos_ws, float& rOUT_transformedRadius) const;

		SPrimitiveDrawEnvironment m_RTTPrimDrawEnv;
		Matrix34_tpl<double> m_renderNodeTM;
		QuatTS_tpl<double> m_sourceVolumeTransform_ws;
		AABB_tpl<float> m_bounds_ls;
		ERTTTransformType m_transformType;
		const IRenderPrimitive* m_pRTTPrim;
		const CCamera* m_pRTTPrimCamera;
	};

	struct SRayPrimData
	{
		SPrimitiveSegmentedQuad m_rayPrim;
		float m_pulseTime;
		float m_pulseOpacity;
		int m_lastUpdateFrameId;
	};

	struct SRegisteredRuntimeImage
	{
		std::weak_ptr<SRenderToTextureObjectWrapper> m_pRTTWrapper;
		RuntimeImageSource::Enum m_imageType;
	};

	CEntityComponentUIGroundingEffects();
	virtual ~CEntityComponentUIGroundingEffects() override = default;

	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIGroundingEffects");
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		return IComponent::IsCompatible(componentId);
	}

	virtual EProfiledSubsystem GetSubSystem() const override { return static_cast<EProfiledSubsystem>(115); }

	virtual SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = SComponentUpdateFunction::EActivatePolicy::Manual;
		updateFunction.pThunk = [](IComponent* pThis, const SEntityUpdateContext& rContext) -> void
		{
			static_cast<CEntityComponentUIGroundingEffects*>(pThis)->Update(rContext);
		};
		updateFunction.eAuthority = 0;
		updateFunction.nEnvironment = EComponentExecutionEnvironment::All;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.nPass = EComponentUpdate_Update;
		updateFunction.Apply(SComponentRunAfterPass("EntityComponentUISimpleRenderNode"));
		return updateFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_GroundingEffectsEnable::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_GroundingEffectsEnable";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			CEntityComponentUIGroundingEffects* pSelf = static_cast<CEntityComponentUIGroundingEffects*>(pComponent);
			if (pSelf->m_pPrimitiveService)
			{
				const SUIGroundingEffectsEntityComponentParams& params = pSelf->GetParams();
				if (params.m_rayBaseOpacity > 0.0f && params.m_manualEnable)
				{
					pSelf->EnableComponentUpdate(EComponentUpdate_0);
				}
			}
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler1__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_GroundingEffectsDisable::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_GroundingEffectsDisable";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			CEntityComponentUIGroundingEffects* pSelf = static_cast<CEntityComponentUIGroundingEffects*>(pComponent);
			pSelf->DisableComponentUpdate(EComponentUpdate_0);
			pSelf->ClearRayPrims();
			pSelf->m_rttTransforms.clear();
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler2__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_RegisterRuntimeImageSource::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_RegisterRuntimeImageSource";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIGroundingEffects*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvt_RegisterRuntimeImageSource*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler3__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_UnregisterRuntimeImageSource::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_UnregisterRuntimeImageSource";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIGroundingEffects*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvt_UnregisterRuntimeImageSource*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler4__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_AddZonePositionExternalRays::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_AddZonePositionExternalRays";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			static_cast<CEntityComponentUIGroundingEffects*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvt_AddZonePositionExternalRays*>(pEvent));
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler5__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_ClearZonePositionExternalRays::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_ClearZonePositionExternalRays";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			CEntityComponentUIGroundingEffects* pSelf = static_cast<CEntityComponentUIGroundingEffects*>(pComponent);
			const SCEvt_ClearZonePositionExternalRays& evt = *static_cast<const SCEvt_ClearZonePositionExternalRays*>(pEvent);
			if (static_cast<unsigned int>(evt.m_imageSourceTarget - 1) <= 0xDu)
			{
				pSelf->ClearExternalRays(pSelf->m_zonePositionExternalRayRTIBuckets.at(static_cast<size_t>(evt.m_imageSourceTarget)), evt.m_pComponent, 0);
			}
			else
			{
				CRY_ASSERT_MESSAGE(false, "%s - Invalid image source supplied!", "CEntityComponentUIGroundingEffects::HandleComponentEvent");
			}
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler6__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_RegisterRuntimeVolume::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_RegisterRuntimeVolume";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			CEntityComponentUIGroundingEffects* pSelf = static_cast<CEntityComponentUIGroundingEffects*>(pComponent);
			const SCEvt_RegisterRuntimeVolume& evt = *static_cast<const SCEvt_RegisterRuntimeVolume*>(pEvent);
			if (static_cast<unsigned int>(evt.m_imageSource - 1) <= 0xDu)
			{
				if (!pSelf->GetEntity()->IsGarbage())
				{
					pSelf->m_runtimeVolumes.at(static_cast<size_t>(evt.m_imageSource))[evt.m_rttoId] = evt.m_rttWrapperPtr;
				}
			}
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler7__() const override
	{
		SComponentEventHandlerFunction handlerFunction;
		handlerFunction.eViewRatio = ECUSViewRatio::ECUS;
		handlerFunction.nEventId = SCEvt_UnregisterRuntimeVolume::GetEventUniqueID();
		handlerFunction.sEventType = "SCEvt_UnregisterRuntimeVolume";
		handlerFunction.eAuthority = 0;
		handlerFunction.pThunk = [](IComponent* pComponent, const void* pEvent) -> void
		{
			CEntityComponentUIGroundingEffects* pSelf = static_cast<CEntityComponentUIGroundingEffects*>(pComponent);
			const SCEvt_UnregisterRuntimeVolume& evt = *static_cast<const SCEvt_UnregisterRuntimeVolume*>(pEvent);
			if (static_cast<unsigned int>(evt.m_imageSource - 1) <= 0xDu)
			{
				if (!pSelf->GetEntity()->IsGarbage())
				{
					VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>>& volumes = pSelf->m_runtimeVolumes.at(static_cast<size_t>(evt.m_imageSource));
					VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>>::iterator it = volumes.find(evt.m_rttoId);
					if (it != volumes.end())
					{
						volumes.erase(it);
					}
				}
			}
		};
		handlerFunction.nEnvironment = EComponentExecutionEnvironment::All;
		handlerFunction.nPass = EComponentUpdate_Update;
		handlerFunction.nPolicy = EComponentEventHandlerPolicy::ALWAYS;
		return handlerFunction;
	}

	virtual void Done() override;

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIGroundingEffects");
		return s_profileMarker;
	}

	virtual void PostInitialize() override;

private:
	const SUIGroundingEffectsEntityComponentParams& GetParams() const
	{
		return m_pParams != nullptr ? *m_pParams : static_cast<const SUIGroundingEffectsEntityComponentParams&>(GetDataCoreParams());
	}

	void DcRefreshItemRecord(const char* recordName, RecordUpdateType type);
	void Update(const SEntityUpdateContext& ctx);
	void UpdateRay(uint64 objectPtrHash, const Matrix34_tpl<double>& rEntityTMInv_ws, const Vec3_tpl<double>& rObjectPos_ws, const Color_tpl<float>& objectColor, float objectRadius, float frameTime, int frameId);
	void TrimRayPrims(int frameId);
	void ClearRayPrims();
	void ClearExternalRays(eastl::vector<SGroundingEffectsZonePositionExternalRayData, eastl::allocator>& rBucket, TComponentPtr<const IComponent> pComponent, size_t startIndex);
	const SRTTTransform* GetOrCreateRTTTransform(const IBuildingBlocksRenderToTextureOwner* pRTTOwner);

	void HandleComponentEvent(const SCEvt_RegisterRuntimeImageSource& evt);
	void HandleComponentEvent(const SCEvt_UnregisterRuntimeImageSource& evt);
	void HandleComponentEvent(const SCEvt_AddZonePositionExternalRays& evt);

	TComponentPtr<IEntityComponentUIEntityService> m_pEntityService;
	TComponentPtr<IEntityComponentUIPrimitiveRenderNode> m_pPrimitiveService;
	unsigned int m_raysSlotId;
	cig::phmap_adapter::node_hash_map<uint64, SRayPrimData, cig::hash<uint64>, cig::equal_to<uint64>, eastl::allocator> m_rayPrims;
	cig::phmap_adapter::node_hash_map<int, SRTTTransform, cig::hash<int>, cig::equal_to<int>, eastl::allocator> m_rttTransforms;
	eastl::vector<SRegisteredRuntimeImage, eastl::allocator> m_registeredRuntimeImages;
	eastl::array<eastl::vector<SGroundingEffectsZonePositionExternalRayData, eastl::allocator>, 15> m_zonePositionExternalRayRTIBuckets;
	eastl::array<VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>, std::less<int>, std::allocator<std::pair<int, std::weak_ptr<SRenderToTextureObjectWrapper>>>>, 15> m_runtimeVolumes;
	DataCoreRecordObserver m_recordObserver;
	const SUIGroundingEffectsEntityComponentParams* m_pParams;
};
