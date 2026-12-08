#pragma once

#include "BuildingBlocks/BuildingBlocks_AugmentedRealityRenderToTextureOwner.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/ComponentPtr.h>

struct IEntityComponentUIRenderToTexture;
struct IMaterial;
struct IRenderNode;
struct IRenderToTextureObject;

class CBuildingBlocks_EnhancedRealityRenderToTextureOwner : public CBuildingBlocks_AugmentedRealityRenderToTextureOwner
{
public:
	explicit CBuildingBlocks_EnhancedRealityRenderToTextureOwner(const TComponentPtr<IEntityComponentUIRenderToTexture>& componentPtr);
	virtual ~CBuildingBlocks_EnhancedRealityRenderToTextureOwner() override = default;

	virtual void AddRenderNode(IRenderNode& rRenderNode, const _smart_ptr<IMaterial>& overrideMaterial, bool isLight) override;
	virtual void RemoveRenderNode(IRenderNode& rRenderNode, bool isLight) override;
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const override;
	virtual const char* DebugGUI_GetRTTOName() const override;

private:
	TComponentPtr<IEntityComponentUIRenderToTexture> m_componentPtr;
};
