#pragma once

#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "Defs/BindingsOperations_def.h"
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Geo.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/IPickableRenderToTextureOwner.h>

class CCamera;
struct IMaterial;
struct IPickableObject;
struct IRenderNode;
struct IRenderToTextureObject;

class CBuildingBlocks_AugmentedRealityRenderToTextureOwner
	: public CBuildingBlocks_RenderToTextureOwnerBase
	, public IPickableRenderToTextureOwner
{
public:
	static CBuildingBlocks_AugmentedRealityRenderToTextureOwner s_instance;

	virtual ~CBuildingBlocks_AugmentedRealityRenderToTextureOwner() override = default;

	virtual void AddRenderNode(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial, bool isLight) override;
	virtual void RemoveRenderNode(IRenderNode& rRenderNode, bool isLight) override;
	virtual void UpdateMaterial(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial) override;
	virtual CCamera* GetRenderCamera() const override;
	virtual float GetRenderAspectRatio() const override;
	virtual IPickableObject* QueryOrCreatePickableObject() override;
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const override;
	virtual const char* DebugGUI_GetRTTOName() const override;

	virtual bool GetPickableIsActive() const override;
	virtual const CCamera* GetPickableCamera() const override;
	virtual float GetPickableAspectRatio() const override;
	virtual void ApplyCameraRotation(const Quat_tpl<double>& modRot) override {}
	virtual void ApplyCameraZoom(float zoomDelta) override {}
	virtual void SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance) override {}
	virtual bool IsGrabCameraEnabled(float& rOUT_responsiveness) const override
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

private:
	CIGCriticalSection m_lock;
};
