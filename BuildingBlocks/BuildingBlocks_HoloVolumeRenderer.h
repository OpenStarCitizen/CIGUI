#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsListenerBase.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/IEntity.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryString/CryString.h>
#include <CrySystem/TimeValue.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <ICIGUI/IPickableRenderToTextureOwner.h>
#include <vector>

class CBindingsURL;
class CBuildingBlocks_HoloVolumeSceneNode;
class CCamera;
class IBindingsVariable;
struct IHoloProjectorVolumeRenderNode;
struct IMaterial;
struct IPickableObject;
struct IRenderNode;
struct IRenderToTextureObject;
struct IUIEntityServiceWrapper;
struct IZone;

class CBuildingBlocks_HoloVolumeRendererRTTOwner
	: public CBuildingBlocks_RenderToTextureOwnerBase
	, public IPickableRenderToTextureOwner
{
public:
	CBuildingBlocks_HoloVolumeRendererRTTOwner(
		const IEntityPtr pHoloVolumeRenderNodeEntity,
		int holoVolumeRenderNodeSlot,
		CBuildingBlocks_HoloVolumeSceneNode* rHoloVolumeNode);

	virtual ~CBuildingBlocks_HoloVolumeRendererRTTOwner() override
	{
		if (m_pPickableObject != nullptr)
		{
			delete m_pPickableObject;
			m_pPickableObject = nullptr;
		}
	}

	virtual void AddRenderNode(
		IRenderNode& rRenderNode,
		const _smart_ptr<IMaterial>& overrideMaterial,
		bool isLight) override;
	virtual void RemoveRenderNode(IRenderNode& rRenderNode, bool isLight) override;
	virtual void UpdateMaterial(
		IRenderNode& rRenderNode,
		const _smart_ptr<IMaterial>& overrideMaterial) override;
	virtual const CCamera* GetRenderCamera() const override
	{
		return nullptr;
	}
	virtual float GetRenderAspectRatio() const override
	{
		return 0.0f;
	}
	virtual bool IsHolographic() const override
	{
		return true;
	}
	virtual bool InheritHostTransform() const override
	{
		return false;
	}
	virtual IPickableObject* QueryOrCreatePickableObject() override;
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const override
	{
		return m_pRTTObject;
	}
	virtual const char* DebugGUI_GetRTTOName() const override;

	virtual bool GetPickableIsActive() const override;
	virtual const CCamera* GetPickableCamera() const override
	{
		return nullptr;
	}
	virtual float GetPickableAspectRatio() const override
	{
		return 0.0f;
	}
	virtual void ApplyCameraRotation(const Quat_tpl<double>& modRot) override {}
	virtual void SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance) override {}
	virtual void ApplyCameraZoom(float zoomDelta) override {}
	virtual bool IsGrabCameraEnabled(float& responsiveness) const override
	{
		return false;
	}
	virtual bool IsGrabCameraGrabbableOutOfBounds() const override
	{
		return false;
	}
	virtual EGrabRotationMode::Enum GetGrabRotationMode() const override
	{
		return static_cast<EGrabRotationMode::Enum>(0);
	}

	IHoloProjectorVolumeRenderNode* GetHoloVolumeRenderNode() const;

public:
	CBuildingBlocks_HoloVolumeSceneNode* m_rHoloVolumeNode = nullptr;
	const STag m_tag;
	const IEntityPtr m_pHoloVolumeRenderNodeEntity;
	const int m_holoVolumeRenderNodeSlot = -1;
	IRenderToTextureObject* m_pRTTObject = nullptr;
	std::vector<IRenderNode*> m_renderNodes;
	IPickableObject* m_pPickableObject = nullptr;
	CTimeValue m_renderNodeAddedTimestamp;
	EHoloVolumeType m_volumeType = eHV_Invalid;
};

class CBuildingBlocks_HoloVolumeRenderer
	: public CBuildingBlocks_BaseRenderer
	, public CBindingsListenerBase
	, public IMaterialCacheEntry
	, public IUIEntityServiceEventListener
{
public:
	CBuildingBlocks_HoloVolumeRenderer(
		CBuildingBlocks_HoloVolumeSceneNode& rHoloVolumeNode,
		IEntityComponentUIEntityService& rEntityService);
	virtual ~CBuildingBlocks_HoloVolumeRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1280724040u;
	}

	virtual uint32 GetType() const override
	{
		return 1280724040u;
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(0);
	}

	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual const char* DebugGUI_GetName() const override;

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;

	CBuildingBlocks_HoloVolumeRendererRTTOwner* GetRTTOwner() const
	{
		return m_pRTTOwner;
	}

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;

private:
	virtual void OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr) override;
	virtual void OnLoadedMaterialFail() override;
	virtual void OnXForm(const QuatTS_tpl<double>& rZoneTransform) override;
	virtual void OnMoveToZone(IZone* pZone) override;

	void CreateWrapper();
	void OnEntitySpawned(IEntityPtr entityPtr);
	void UpdateTransform();
	void UpdatePreviewSceneTransform();

private:
	CIGCriticalSection m_lock;
	CBuildingBlocks_HoloVolumeSceneNode* m_rHoloVolumeNode = nullptr;
	IEntityComponentUIEntityService* m_rEntityService = nullptr;
	CBuildingBlocks_HoloVolumeRendererRTTOwner* m_pRTTOwner = nullptr;
	IHoloProjectorVolumeRenderNode* m_pHoloVolumeRenderNode = nullptr;
	IPickableObject* m_pPickableObject = nullptr;
	IUIEntityServiceWrapper* m_pEntityWrapper = nullptr;
	uint32 m_spawnBatch = 0;
	CryStringT<char> m_cacheKey;
	_smart_ptr<IMaterial> m_pOverrideMaterial;
	uint64 m_locklessFlags = 0;
	int m_renderNodeSlot = -1;
	CryStringT<char> m_materialPath;
	bool m_materialLoaded = false;
	uint16 m_updateRequested = 0;
};
