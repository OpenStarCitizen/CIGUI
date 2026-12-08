#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Math.h>
#include <CryRenderer/ITexture.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>

class CBuildingBlocks_EnvironmentProbeSceneNode;
struct ILightRenderNode;
struct IZone;

class CBuildingBlocks_EnvironmentProbeRenderer
	: public CBuildingBlocks_BaseRenderer
	, public ITextureCacheEntry
	, public IUIEntityServiceEventListener
{
public:
	CBuildingBlocks_EnvironmentProbeRenderer(
		const CBuildingBlocks_EnvironmentProbeSceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService);
	virtual ~CBuildingBlocks_EnvironmentProbeRenderer() override = default;

	virtual void PrepareUpdate() override;
	virtual void Update() override;

	virtual const char* DebugGUI_GetName() const override
	{
		return "Environment Probe";
	}

	virtual uint32 GetType() const override
	{
		return 1347833413u;
	}

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;

private:
	virtual bool KeepCPUVersion() const override
	{
		return false;
	}

	virtual void OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr) override;
	virtual void OnXForm(const QuatTS_tpl<double>& rZoneTransform) override;
	virtual void OnMoveToZone(IZone* pZone) override;

	void UpdateActive();
	void UpdateTransform();
	void UpdateLightParams();
	float GetCalculatedScale() const;
	void RenderDebugHelpers() const;

	const CBuildingBlocks_EnvironmentProbeSceneNode* m_rSceneNode = nullptr;
	CIGCriticalSection m_lock;
	_smart_ptr<ITexture> m_diffuseTexturePtr;
	_smart_ptr<ITexture> m_specularTexturePtr;
	IEntityComponentUIEntityService* m_rEntityService = nullptr;
	ILightRenderNode* m_pLight = nullptr;
	QuatTS_tpl<double> m_parentTransform = QuatTS_tpl<double>(IDENTITY);
	uint16 m_updateRequested = 0;
	bool m_addedToRtt = false;
};
