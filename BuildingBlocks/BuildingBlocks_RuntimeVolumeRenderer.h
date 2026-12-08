#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsListenerBase.h>
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryCore/SmartPtr.h>
#include <CryString/CryString.h>
#include <CryThreading/CigCriticalSection.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <ICIGUI/RuntimeImageTypes.h>
#include <memory>

class CBuildingBlocks_RuntimeVolumeSceneNode;
class IBindingsVariable;
struct IHoloProjectorVolumeRenderNode;
struct IMaterial;
struct IPickableObject;
struct IUIEntityServiceWrapper;
struct IZone;
struct SRenderToTextureObjectWrapper;

class CBuildingBlocks_RuntimeVolumeRenderer
	: public CBuildingBlocks_BaseRenderer
	, public CBindingsListenerBase
	, public IMaterialCacheEntry
	, public IUIEntityServiceEventListener
{
public:
	CBuildingBlocks_RuntimeVolumeRenderer(
		CBuildingBlocks_RuntimeVolumeSceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService);
	virtual ~CBuildingBlocks_RuntimeVolumeRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1280726098u;
	}

	virtual uint32 GetType() const override
	{
		return 1280726098u;
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "RuntimeVolume";
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(0);
	}

	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr) override;
	virtual void OnLoadedMaterialFail() override;
	virtual void OnXForm(const QuatTS_tpl<double>& rZoneTransform) override;
	virtual void OnMoveToZone(IZone* pZone) override;

private:
	AABB_tpl<float> GetNormalizedVolumeLocalBounds() const;
	void AddTargetVolume();
	void RemoveTargetVolume();
	void CreateWrapper();
	void UpdateTransform();
	void UpdateSourceZoneHost();
	void UpdateSourceVolumeBindingsURLs();
	RuntimeImageSource::Enum GetRuntimeImageSource() const;

	CIGCriticalSection m_lock;
	CBuildingBlocks_RuntimeVolumeSceneNode* m_rRuntimeVolumeNode = nullptr;
	IEntityComponentUIEntityService* m_rEntityService = nullptr;
	std::shared_ptr<SRenderToTextureObjectWrapper> m_pRTTOWrapper;
	IHoloProjectorVolumeRenderNode* m_pRuntimeVolumeRenderNode = nullptr;
	IUIEntityServiceWrapper* m_pEntityWrapper = nullptr;
	IPickableObject* m_pPickableObject = nullptr;
	unsigned int m_spawnBatch = 0;
	CryStringT<char> m_cacheKey;
	QuatTS_tpl<double> m_parentTransform;
	_smart_ptr<IMaterial> m_pOverrideMaterial;
	uint64 m_locklessFlags = 0;
	RuntimeImageSource::Enum m_cachedImageSource = static_cast<RuntimeImageSource::Enum>(0);
	int m_renderNodeSlot = -1;
	int m_rttoId = -1;
	CryStringT<char> m_materialPath;
	bool m_materialLoaded = false;
	bool m_entitySpawned = false;
	uint16 m_updateRequested = 0;
	CBindingsURL m_sourceVolumeZoneIdURL;
	CBindingsURL m_sourceVolumeTransformURL;
	CBindingsURL m_sourceVolumeScaleURL;
	QuatTS_tpl<float> m_sourceVolumeTransform;
	ZoneID m_sourceVolumeZoneID = INVALID_ZONE_ID;
};
