#pragma once

#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "Defs/BindingsOperations_def.h"
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/ComponentPtr.h>
#include <CryRenderer/IRenderToTexture.h>

class CCamera;
struct IEntityComponentUIRenderToTexture;
struct IMaterial;
struct IPickableObject;
struct IRenderNode;
struct IRenderToTextureObject;

class CBuildingBlocks_EntityComponentRenderToTextureOwner : public CBuildingBlocks_RenderToTextureOwnerBase
{
public:
	CBuildingBlocks_EntityComponentRenderToTextureOwner(
		const TComponentPtr<IEntityComponentUIRenderToTexture>& componentPtr,
		UIRenderToTextureTarget::Enum targetId);
	virtual ~CBuildingBlocks_EntityComponentRenderToTextureOwner() override = default;

	virtual void AddRenderNode(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial, bool isLight) override;
	virtual void RemoveRenderNode(IRenderNode& rRenderNode, bool isLight) override;
	virtual void UpdateMaterial(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial) override;
	virtual CCamera* GetRenderCamera() const override;
	virtual float GetRenderAspectRatio() const override;
	virtual IPickableObject* QueryOrCreatePickableObject() override;
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const override;
	virtual const char* DebugGUI_GetRTTOName() const override;

	IRenderToTextureObject::ERenderType GetRenderType() const;

private:
	const UIRenderToTextureTarget::Enum m_renderDestination;
	TComponentPtr<IEntityComponentUIRenderToTexture> m_componentPtr;
	bool m_isGrabCameraGrabbableOutOfBounds = false;
	EGrabRotationMode::Enum m_grabRotationMode = static_cast<EGrabRotationMode::Enum>(0);
};
