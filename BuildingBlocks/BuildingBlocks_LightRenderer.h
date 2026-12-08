#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Math.h>
#include <CryRenderer/ITexture.h>
#include <CryString/CryString.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>

class CBuildingBlocks_LightSceneNode;
struct ILightRenderNode;
struct IZone;
struct SRenderDebugContext;

class CBuildingBlocks_LightRenderer
	: public CBuildingBlocks_BaseRenderer
	, public ITextureCacheEntry
	, public IUIEntityServiceEventListener
{
public:
	static const Quat_tpl<double> s_kDefaultOrientation;

	CBuildingBlocks_LightRenderer(
		CBuildingBlocks_LightSceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService);
	virtual ~CBuildingBlocks_LightRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1414022988u;
	}

	virtual uint32 GetType() const override
	{
		return 1414022988u;
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "Light";
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual void RenderDebugHelpers(const SRenderDebugContext& rContext) const override;

protected:
	virtual bool KeepCPUVersion() const override
	{
		return false;
	}

	virtual void OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr) override;
	virtual void OnXForm(const QuatTS_tpl<double>& rZoneTM) override;
	virtual void OnMoveToZone(IZone* pZone) override {}

private:
	void UpdateTexturePtr();
	void UpdateActive();
	void UpdateTransform();
	void UpdateImagePath();
	void UpdateLightParams();
	Vec3 GetCalculatedScale() const;

	CBuildingBlocks_LightSceneNode* m_rSceneNode;
	CIGCriticalSection m_lock;
	_smart_ptr<ITexture> m_imageTexturePtr;
	IEntityComponentUIEntityService* m_rEntityService;
	ILightRenderNode* m_pLight;
	QuatTS_tpl<double> m_parentTransform;
	CryStringT<char> m_lightImageFilename;
	uint16 m_updateRequested;
	bool m_addedToRtt;
};
