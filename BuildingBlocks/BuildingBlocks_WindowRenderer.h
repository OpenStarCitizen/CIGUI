#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "GrabCameraController.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Camera.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryCore/Math/Cry_Vector2.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/SmartPtr.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CrySystem/TimeValue.h>
#include <ICIGUI/IEntityComponentUIRenderToTexture.h>
#include <ICIGUI/IPickableRenderToTextureOwner.h>
#include <memory>
#include <vector>

class CBuildingBlocks_WindowSceneNode;
struct IBuildingBlocksFlashService;
struct IDebugGUI;
struct IEntityComponentUIPrimitiveRenderNode;
struct IFlashPlayerWrapper;
struct IMaterial;
struct IPickableObject;
struct IRenderNode;
struct IRenderToTextureObject;
struct SGrabCameraControlParams;
struct SPrimitiveSegmentedQuad;

class CBuildingBlocks_WindowRendererRTTOwner
	: public CBuildingBlocks_RenderToTextureOwnerBase
	, public IPickableRenderToTextureOwner
{
public:
	CBuildingBlocks_WindowRendererRTTOwner(
		IEntityComponentUIRenderToTexture* rService,
		float fov,
		bool isStatic,
		IRenderToTextureObject::ERenderType renderType,
		const DataCoreRecordRef<SGrabCameraControlParams>& pGrabCameraControlParams,
		IBuildingBlocksFlashService* pFlashService,
		const STag* pickableTag,
		const char* pName);

	virtual ~CBuildingBlocks_WindowRendererRTTOwner() override
	{
		if (m_rService != nullptr)
		{
			m_rService->ReleasePooledRTTObject(&m_pRTTObject);
		}
		if (m_pPickableObject != nullptr)
		{
			delete m_pPickableObject;
			m_pPickableObject = nullptr;
		}
		m_pCachedFlashPlayerWrapper = nullptr;
	}

	virtual void AddRenderNode(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial, bool isLight) override;
	virtual void RemoveRenderNode(IRenderNode& rRenderNode, bool isLight) override;
	virtual void UpdateMaterial(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial) override;
	virtual const CCamera& GetRenderCamera() const override
	{
		return m_rttCamera;
	}
	virtual float GetRenderAspectRatio() const override;
	virtual IPickableObject* QueryOrCreatePickableObject() override;
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const override;
	virtual const char* DebugGUI_GetRTTOName() const override;

	virtual bool GetPickableIsActive() const override;
	virtual const CCamera& GetPickableCamera() const override
	{
		return m_rttCamera;
	}
	virtual float GetPickableAspectRatio() const override;
	virtual void ApplyCameraRotation(const Quat_tpl<double>& modRot) override;
	virtual void SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance) override;
	virtual void ApplyCameraZoom(float zoomDelta) override;
	virtual bool IsGrabCameraEnabled(float& responsiveness) const override;
	virtual bool IsGrabCameraGrabbableOutOfBounds() const override;
	virtual EGrabRotationMode::Enum GetGrabRotationMode() const override;

	void SetCameraParams(float fovRad);
	void UpdateCameraForGrabControls(const Vec3_tpl<double>& focusPoint);

public:
	CCamera m_rttCamera;
	IRenderToTextureObject* m_pRTTObject = nullptr;
	std::vector<IRenderNode*> m_renderNodes;
	IEntityComponentUIRenderToTexture* m_rService = nullptr;
	std::unique_ptr<CGrabCameraController> m_pGrabCameraController;
	IPickableObject* m_pPickableObject = nullptr;
	_smart_ptr<IFlashPlayerWrapper> m_pCachedFlashPlayerWrapper;
	STag m_pickableTag;
	CTimeValue m_cachedFrameTime;
	CTimeValue m_renderNodeAddedTimestamp;
	float m_aspectRatio = 1.0f;
	const bool m_isStatic = false;
	float m_grabCameraResponsiveness = 1.0f;
	float m_fov = 0.0f;
	float m_minimumDistance = 0.0f;
	int m_rttID = -1;
	bool m_grabCameraRotate = false;
	bool m_isGrabbableOutOfBounds = false;
	bool m_isUpdatingForCameraRotation = false;
	EGrabRotationMode::Enum m_grabRotationMode = static_cast<EGrabRotationMode::Enum>(0);

	struct
	{
		bool m_isLinked = false;
	} m_debugGUI;
};

class CBuildingBlocks_WindowRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	CBuildingBlocks_WindowRenderer(
		CBuildingBlocks_WindowSceneNode& rWindowNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
		: CBuildingBlocks_BasePrimitiveRenderer(rWindowNode, rPrimitiveService, true)
		, m_rWindowNode(&rWindowNode)
	{
	}

	virtual ~CBuildingBlocks_WindowRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1297108567u;
	}

	virtual uint32 GetType() const override
	{
		return 1297108567u;
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(4);
	}

	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) override;

	CBuildingBlocks_WindowRendererRTTOwner* GetRTTOwner() const
	{
		return m_pRTTOwner;
	}

protected:
	virtual void Unregister() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;

private:
	void AddPrimToService();
	void RemovePrimFromService();
	void UpdatePreviewSceneTransform();

	CBuildingBlocks_WindowSceneNode* m_rWindowNode = nullptr;
	CBuildingBlocks_WindowRendererRTTOwner* m_pRTTOwner = nullptr;
	SPrimitiveSegmentedQuad* m_pPrim = nullptr;
	IPickableObject* m_pPickableObject = nullptr;
	Vec2_tpl<float> m_size = Vec2_tpl<float>(0.0f, 0.0f);
	bool m_addedToService = false;
	float m_alphaMultiplier = 1.0f;
	CTimeValue m_lastRenderNodeAddedTimestamp;

	struct
	{
		bool m_didTrigger = false;
	} m_debugGUI;
};
