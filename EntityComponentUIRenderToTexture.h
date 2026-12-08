#pragma once

#include <CryCore/Containers/CryTag.h>
#include <CryEntitySystem/IComponent.h>
#include <CryMath/Cry_Camera.h>
#include <CryMath/Cry_Geo.h>
#include <CryRenderer/IRenderToTextureObject.h>
#include <CrySystem/IFlashUI.h>
#include <ICIGUI/IEntityComponentUIRenderToTexture.h>
#include <ICIGUI/IPickableRenderToTextureOwner.h>
#include <array>
#include <list>
#include <memory>
#include <set>

class CGrabCameraController;
struct IFlashPlayerWrapper;
struct IMaterial;
struct IPickableObject;
struct IRenderNode;
struct SRenderToTextureObjectWrapper;
struct SCEventControl_RenderToTextureEnableEnhancedReality;
struct SCEventControl_RenderToTextureEnablePickable;
struct SCEventControl_RenderToTextureLinkRenderNode;
struct SCEventControl_RenderToTextureSetCameraParams;
struct SCEventControl_RenderToTextureSetRTTOParams;
struct SCEventControl_RenderToTextureSetTAA;
struct SCEventControl_RenderToTextureSetUseCamera;
struct SCEvtControl_RenderToTextureResetFlashBeforeCamera;
struct SCEvtControl_RenderToTextureSetFlashBeforeCamera;
struct SCEvtNotify_OnUIOwnerFlashReady;

class CEntityComponentUIRenderToTexture
	: public IEntityComponentUIRenderToTexture
	, public IPickableRenderToTextureOwner
	, public IUIResolutionChangeListener
{
public:
	struct SEnhancedReality
	{
		struct SRenderObject
		{
			CigPODWeakPtr<SWeakPtrWrapper<IRenderNode>> m_renderNode;
			_smart_ptr<IMaterial> m_overrideMaterial;
			const bool m_isLight;

			SRenderObject(CigPODWeakPtr<SWeakPtrWrapper<IRenderNode>> renderNode, const _smart_ptr<IMaterial>& overrideMaterial, bool isLight)
				: m_renderNode(renderNode)
				, m_overrideMaterial(overrideMaterial)
				, m_isLight(isLight)
			{
			}
		};

		std::list<SRenderObject> m_renderObjects;
		bool m_isEnabled = false;
	};

	template<typename T>
	struct SComponentThunk__RegisterUpdate0__
	{
		static void Invoke(IComponent* pThis, const SEntityUpdateContext& rContext)
		{
			static_cast<T*>(pThis)->Update(rContext);
		}
	};

	template<typename T>
	struct SComponentDebugThunk__RegisterDebugUpdate__
	{
		static void Invoke(IComponent* pThis, Vec2_tpl<float>& rScreenPos, const SEntityUpdateContext& rContext)
		{
			static_cast<T*>(pThis)->DebugUpdate(rScreenPos, rContext);
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEvtNotify_OnUIOwnerFlashReady
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			static_cast<CEntityComponentUIRenderToTexture*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvtNotify_OnUIOwnerFlashReady*>(pEvent));
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEvtControl_RenderToTextureSetFlashBeforeCamera
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			static_cast<CEntityComponentUIRenderToTexture*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvtControl_RenderToTextureSetFlashBeforeCamera*>(pEvent));
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEvtControl_RenderToTextureResetFlashBeforeCamera
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			static_cast<CEntityComponentUIRenderToTexture*>(pComponent)->HandleComponentEvent(*static_cast<const SCEvtControl_RenderToTextureResetFlashBeforeCamera*>(pEvent));
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureSetUseCamera
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
			const SCEventControl_RenderToTextureSetUseCamera* pTypedEvent = static_cast<const SCEventControl_RenderToTextureSetUseCamera*>(pEvent);
			pSelf->m_useRTTCamera = pTypedEvent->m_useCamera;
			if (pSelf->m_pRTTObjects[0] != nullptr)
			{
				pSelf->m_pRTTObjects[0]->MT_UpdateCamera(pSelf->m_useRTTCamera ? &pSelf->m_rttCamera : nullptr);
			}
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureSetRTTOParams
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
			const SCEventControl_RenderToTextureSetRTTOParams* pTypedEvent = static_cast<const SCEventControl_RenderToTextureSetRTTOParams*>(pEvent);
			if (pSelf->m_pRTTObjects[0] != nullptr)
			{
				pSelf->m_pRTTObjects[0]->MT_UpdateRenderType(pTypedEvent->m_renderType);
				pSelf->m_pRTTObjects[0]->MT_SetFlags(static_cast<IRenderToTextureObject::EFlags>(4), pTypedEvent->m_enableCubemap);
				pSelf->m_pRTTObjects[0]->MT_SetFlags(static_cast<IRenderToTextureObject::EFlags>(16), pTypedEvent->m_enableSunlight);
			}
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureSetCameraParams
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
			const SCEventControl_RenderToTextureSetCameraParams* pTypedEvent = static_cast<const SCEventControl_RenderToTextureSetCameraParams*>(pEvent);
			pSelf->SetCameraParams(pTypedEvent->m_transform, pTypedEvent->m_fov, pTypedEvent->m_nearClip, pTypedEvent->m_farClip);
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureEnablePickable
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
			const SCEventControl_RenderToTextureEnablePickable* pTypedEvent = static_cast<const SCEventControl_RenderToTextureEnablePickable*>(pEvent);
			if (pSelf->m_pickableObjectPtr != nullptr)
			{
				if (pTypedEvent->m_enable)
				{
					IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
					pSelf->m_pickableObjectPtr->SetParent(pInputFocusManager->GetRootPickableObject());
				}
				else
				{
					pSelf->m_pickableObjectPtr->SetParent(nullptr);
				}
			}
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureLinkRenderNode
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
			const SCEventControl_RenderToTextureLinkRenderNode* pTypedEvent = static_cast<const SCEventControl_RenderToTextureLinkRenderNode*>(pEvent);
			if (pTypedEvent->m_link)
			{
				pSelf->LinkRenderNode(pTypedEvent->m_pRenderNode);
			}
			else
			{
				pSelf->UnlinkRenderNode(pTypedEvent->m_pRenderNode);
			}
		}
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureEnableEnhancedReality
	{
		static void Invoke(IComponent* pComponent, const void* pEvent);
	};

	template<typename T>
	struct CreateEventHandlerThunkSCEventControl_RenderToTextureSetTAA
	{
		static void Invoke(IComponent* pComponent, const void* pEvent)
		{
			CEntityComponentUIRenderToTexture* pSelf = static_cast<CEntityComponentUIRenderToTexture*>(pComponent);
			const SCEventControl_RenderToTextureSetTAA* pTypedEvent = static_cast<const SCEventControl_RenderToTextureSetTAA*>(pEvent);
			if (pSelf->m_pRTTObjects[0] != nullptr)
			{
				pSelf->m_pRTTObjects[0]->MT_SetFlags(static_cast<IRenderToTextureObject::EFlags>(512), pTypedEvent->m_enable);
			}
		}
	};

	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIRenderToTexture");
		return s_componentTypeIndex;
	}

	CEntityComponentUIRenderToTexture()
		: IEntityComponentUIRenderToTexture()
		, IPickableRenderToTextureOwner()
		, IUIResolutionChangeListener()
		, m_enhancedReality(nullptr)
		, m_retainedRTTO()
		, m_releasedRTTO()
		, m_rttWrapperPtr(nullptr)
		, m_pRTTObjects()
		, m_pickableObjectPtr(nullptr)
		, m_renderToTextureOwnerPickableObjectPtr(nullptr)
		, m_rttCamera()
		, m_geomResourceType(static_cast<SGeometryTypes::Enum>(3))
		, m_hostBounds(0.0f)
		, m_flashSlot(static_cast<unsigned int>(-1))
		, m_renderNodeIncludeCount(0)
		, m_aspectRatio(0.0f)
		, m_offset(IDENTITY)
		, m_pickableTag()
		, m_pGrabCameraController(nullptr)
		, m_grabCameraResponsiveness(1.0f)
		, m_fov(1.57f)
		, m_nearClip(0.02f)
		, m_farClip(65536.0f)
		, m_minimumDistance(0.0f)
		, m_hasGeometryComponent(false)
		, m_forceShowRTT(false)
		, m_useRTTCamera(false)
		, m_bindUIOwner(true)
		, m_renderFlashBeforeCamera(false)
		, m_grabCameraRotate(false)
		, m_isUpdatingForAspectChange(false)
		, m_isUpdatingForCameraRotation(false)
		, m_calculateOffset(true)
	{
	}

	virtual ~CEntityComponentUIRenderToTexture() override = default;

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == CEntityComponentUIRenderToTexture::GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == IEntityComponentUIRenderToTexture::GetUniqueComponentId())
		{
			return true;
		}
		return IEntityComponentUIRenderToTexture::IsCompatible(componentId);
	}

	virtual void ProcessEvent(SEntityEvent& evt) override;
	virtual uint64 GetEventSubscriptions() const override;
	virtual float GetStreamingAndUpdateRadius() const override;

	virtual SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction fn;
		fn.eActivatePolicy = SComponentUpdateFunction::EActivatePolicy::Manual;
		fn.pThunk = &SComponentThunk__RegisterUpdate0__<CEntityComponentUIRenderToTexture>::Invoke;
		fn.eAuthority = 0;
		fn.nEnvironment = 0xFF;
		fn.bIsAsyncLowPriorityLeafUpdate = false;
		fn.nPass = EComponentUpdate_Update;
		return fn;
	}

	virtual void __RegisterDebugUpdate__(SComponentDebugUpdateFunction& rFunction) const override
	{
		rFunction.pThunk = &SComponentDebugThunk__RegisterDebugUpdate__<CEntityComponentUIRenderToTexture>::Invoke;
		rFunction.Apply(SComponentDebugCvar("ui_rtt.debug"));
	}

	virtual bool NeedLegacyEventHandler() const override { return true; }
	virtual void UnregisterFromExternalSystems() override;
	virtual void Done() override;
	virtual bool ListenToAggregateRootChange() const override { return false; }

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIRenderToTexture");
		return s_profileMarker;
	}

	virtual void Initialize() override;
	virtual void PostInitialize() override;
	virtual void RegisterWithExternalSystems() override;

	virtual IRenderToTextureObject* RequestPooledRTTObject(const char* pName) override;
	virtual void ReleasePooledRTTObject(IRenderToTextureObject*& pRTTO) override;
	virtual float GetHostAspectRatio(UIRenderToTextureTarget::Enum targetId) const override;
	virtual QuatT_tpl<float> GetHostOffset() override;
	virtual AABB_tpl<float> GetHostBounds(UIRenderToTextureTarget::Enum renderDestinationId) const override;
	virtual bool GetIsDirectRenderStage(UIRenderToTextureTarget::Enum renderDestinationId) const override;
	virtual IRenderToTextureObject* GetRTTObject(UIRenderToTextureTarget::Enum targetId) const override;
	virtual IPickableObject* GetPickableObject() const override;
	virtual IPickableObject* GetRenderToTextureOwnerPickableObject() const override { return m_renderToTextureOwnerPickableObjectPtr.get(); }
	virtual bool GetUseCamera() const override;
	virtual void SetUseCamera(bool enable) override;
	virtual CCamera& GetCamera() override;
	virtual const STag& GetPickableTag() const override;
	virtual void LinkRenderNode(IRenderNode* pRenderNode) override;
	virtual void UnlinkRenderNode(IRenderNode* pRenderNode) override;
	virtual void AddToIncludeList(IRenderNode& rRenderNode, IRenderToTextureObject::SOverrideParams& overrideParams) override;
	virtual void UpdateIncludeList(IRenderNode& rRenderNode, IRenderToTextureObject::SOverrideParams& overrideParams) override;
	virtual void RemoveFromIncludeList(IRenderNode& rRenderNode) override;
	virtual ECalculateAspectRatioResult CalculateGeometryAspectRatio(float& aspectRatio, AABB_tpl<float>& bounds, QuatT_tpl<float>& offset) const override;
	virtual void EnhancedReality_AddToList(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& materialPtr, bool isLight) override;
	virtual void EnhancedReality_RemoveFromList(IRenderNode& rRenderNode, bool isLight) override;
	virtual bool EnhancedReality_IsEnabled() const override;
	virtual void SetCameraOffset(const QuatT_tpl<float> offset) override;
	virtual void ApplyCameraRotation(const Quat_tpl<double>& modRot) override;
	virtual void SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance) override;
	virtual void ApplyCameraZoom(float zoomDelta) override;
	virtual bool IsGrabCameraEnabled(float& rOUT_responsiveness) const override;
	virtual bool IsGrabCameraGrabbableOutOfBounds() const override;
	virtual EGrabRotationMode::Enum GetGrabRotationMode() const override;
	virtual void SetForceShowRenderToTexture(const bool forceShowRTT) override;

	virtual bool GetPickableIsActive() const override;
	virtual const CCamera* GetPickableCamera() const override { return &m_rttCamera; }
	virtual float GetPickableAspectRatio() const override;

protected:
	void Update(const SEntityUpdateContext& ctx);
	void DebugUpdate(Vec2_tpl<float>& rScreenPos, const SEntityUpdateContext& rContext);

private:
	virtual SComponentEventHandlerFunction __RegisterEventHandler0__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEvtNotify_OnUIOwnerFlashReady<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_Update;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEvtNotify_OnUIOwnerFlashReady::GetEventUniqueID();
		fn.sEventType = "SCEvtNotify_OnUIOwnerFlashReady";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler1__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEvtControl_RenderToTextureSetFlashBeforeCamera<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_Update;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEvtControl_RenderToTextureSetFlashBeforeCamera::GetEventUniqueID();
		fn.sEventType = "SCEvtControl_RenderToTextureSetFlashBeforeCamera";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler2__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEvtControl_RenderToTextureResetFlashBeforeCamera<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_Update;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEvtControl_RenderToTextureResetFlashBeforeCamera::GetEventUniqueID();
		fn.sEventType = "SCEvtControl_RenderToTextureResetFlashBeforeCamera";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler3__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureSetUseCamera<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PostUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureSetUseCamera::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureSetUseCamera";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler4__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureSetRTTOParams<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PostUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureSetRTTOParams::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureSetRTTOParams";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler5__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureSetCameraParams<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PostUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureSetCameraParams::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureSetCameraParams";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler6__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureEnablePickable<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PreUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureEnablePickable::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureEnablePickable";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler7__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureLinkRenderNode<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PreRenderUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureLinkRenderNode::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureLinkRenderNode";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler8__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureEnableEnhancedReality<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PostUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureEnableEnhancedReality::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureEnableEnhancedReality";
		return fn;
	}

	virtual SComponentEventHandlerFunction __RegisterEventHandler9__() const override
	{
		SComponentEventHandlerFunction fn;
		fn.eViewRatio = SComponentEventHandlerFunction::EViewRatio::ECUS;
		fn.eAuthority = 0;
		fn.pThunk = &CreateEventHandlerThunkSCEventControl_RenderToTextureSetTAA<const CEntityComponentUIRenderToTexture&>::Invoke;
		fn.nEnvironment = 0xFF;
		fn.nPass = EComponentUpdate_PostUpdate;
		fn.nPolicy = SComponentEventHandlerFunction::EPolicy::ALWAYS;
		fn.nEventId = SCEventControl_RenderToTextureSetTAA::GetEventUniqueID();
		fn.sEventType = "SCEventControl_RenderToTextureSetTAA";
		return fn;
	}

	virtual void OnResolutionChange(int width, int height) override;

	void HandleComponentEvent(const SCEvtNotify_OnUIOwnerFlashReady& evt);
	void HandleComponentEvent(const SCEvtControl_RenderToTextureSetFlashBeforeCamera& evt);
	void HandleComponentEvent(const SCEvtControl_RenderToTextureResetFlashBeforeCamera& evt);

	void CreateRTTO();
	void DestroyRTTO();
	void ClearPool();
	void UpdateFlashPlayer(const _smart_ptr<IFlashPlayerWrapper>& pWrapper, bool bEnableFlashColourCorrection);
	void SetCameraParams(const QuatT_tpl<double>& transform, float fov, float nearClip, float farClip);
	void SetRenderFlashBeforeCamera(const _smart_ptr<IFlashPlayerWrapper>& pWrapper, bool bEnableFlashColourCorrection, bool bRenderFlashBeforeCamera);
	void HideRenderNode(bool hide);
	SEnhancedReality* AcquireEnhancedReality();

	std::unique_ptr<SEnhancedReality> m_enhancedReality;
	std::set<_smart_ptr<IRenderToTextureObject>> m_retainedRTTO;
	std::set<_smart_ptr<IRenderToTextureObject>> m_releasedRTTO;
	std::shared_ptr<SRenderToTextureObjectWrapper> m_rttWrapperPtr;
	std::array<_smart_ptr<IRenderToTextureObject>, 2> m_pRTTObjects;
	std::unique_ptr<IPickableObject> m_pickableObjectPtr;
	std::unique_ptr<IPickableObject> m_renderToTextureOwnerPickableObjectPtr;
	CCamera m_rttCamera;
	SGeometryTypes::Enum m_geomResourceType;
	AABB_tpl<float> m_hostBounds;
	unsigned int m_flashSlot;
	unsigned int m_renderNodeIncludeCount;
	float m_aspectRatio;
	QuatT_tpl<float> m_offset;
	STag m_pickableTag;
	std::unique_ptr<CGrabCameraController> m_pGrabCameraController;
	float m_grabCameraResponsiveness;
	float m_fov;
	float m_nearClip;
	float m_farClip;
	float m_minimumDistance;
	bool m_hasGeometryComponent;
	bool m_forceShowRTT;
	bool m_useRTTCamera;
	bool m_bindUIOwner;
	bool m_renderFlashBeforeCamera;
	bool m_grabCameraRotate;
	bool m_isUpdatingForAspectChange;
	bool m_isUpdatingForCameraRotation;
	bool m_calculateOffset;
	Matrix34_tpl<float> m_cameraMT;
};
