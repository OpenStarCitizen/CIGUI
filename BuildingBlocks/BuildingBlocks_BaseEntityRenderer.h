#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsListenerBase.h>
#include <CryCore/CryString.h>
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/IEntityGeometryResource.h>
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Math.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/IBuildingBlocksRenderer.h>
#include <memory>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
class IBindingsVariable;
struct IBuildingBlocksPreviewScene;
struct IBuildingBlocks_SceneOrderingProfile;
struct IDebugGUI;
struct IEntity;
struct IEntityComponentUIEntityService;
struct IEntityRenderProxy;
struct IEntitySpawnBatch;
struct IMaterial;
struct IPickableObject;
struct IUIEntityServiceSpawner;
struct IUIEntityServiceWrapper;
struct SItemPortLoadoutParams;
struct SRenderToTextureObjectWrapper;

class CBuildingBlocks_BaseEntityRenderer
	: public CBindingsListenerBase
	, public IBuildingBlocksRenderer
	, public IEntityGeometryResourceListener
	, public IMaterialCacheEntry
{
public:
	CBuildingBlocks_BaseEntityRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService);
	virtual ~CBuildingBlocks_BaseEntityRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1313161538u;
	}

	const AABB_tpl<float>& GetBounds() const
	{
		return m_orientatedBounds;
	}

	virtual uint32 GetType() const override
	{
		return 1313161538u;
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "Entity";
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(1);
	}

	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() const override
	{
		return nullptr;
	}

	virtual void Register() override {}
	virtual void Unregister() override {}
	virtual void Activate(IBuildingBlocksPreviewScene& rPreviewScene) override;
	virtual void Deactivate() override;
	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual bool OptimizedBaseResize(const Vec3_tpl<float>& rPrevSize, const Vec3_tpl<float>& rNewSize) override
	{
		return true;
	}
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) const override;

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override;

	virtual void OnPreGeometryChange(
		const IEntityGeometryResource* pResource,
		int targetSlot,
		uint32 nLoadingFlags,
		std::shared_ptr<IEntitySpawnBatch> pSpawnBatch) override
	{
	}

	virtual void OnPostGeometryChange(
		const IEntityGeometryResource* pResource,
		int targetSlot,
		const char* tags,
		uint32 nLoadingFlags,
		std::shared_ptr<IEntitySpawnBatch> pSpawnBatch) override;

	virtual void OnGeometryTagChange(const IEntityGeometryResource* pResource, int targetSlot, const char* tags) override {}

protected:
	virtual IUIEntityServiceSpawner* CreateEntitySpawner() const = 0;
	virtual void OnSpawned(IEntity& rEntity) = 0;
	virtual void OnUpdate() = 0;
	virtual CryStringT<char> OnCalculateCacheKey() const = 0;
	virtual bool GetShouldCreateWrapper() const = 0;

	virtual bool GetIsActive() const
	{
		return true;
	}

	IBuildingBlocksPreviewScene& GetPreviewScene();
	void RequestUpdateBounds();
	void RefreshLoadout();

private:
	virtual void OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr) override;
	virtual void OnLoadedMaterialFail() override;

	void CreateWrapper();
	void DestroyWrapper();
	void UpdateLocalBounds(IEntity& rEntity);
	void OnEntitySpawned(IEntityPtr entityPtr);
	void RefreshSilhouette(IEntityRenderProxy& rRenderProxy);
	void RefreshTint(IEntityRenderProxy& rRenderProxy);
	void RefreshGlow(IEntityRenderProxy& rRenderProxy);
	void RefreshInterference(IEntityRenderProxy& rRenderProxy);
	void RefreshTintPalette(IEntityRenderProxy& rRenderProxy);
	void LinkRenderNode(IEntityRenderProxy& rRenderProxy);
	void UnlinkRenderNode(IEntityRenderProxy& rRenderProxy);
	void RefreshGeometryTag();
	void GetLoadoutParams(const CryStringT<char>& rLoadoutName, SItemPortLoadoutParams& rParams);
	Quat_tpl<float> CalculateContentOrientation() const;
	void RenderDebugHelpers() const;

protected:
	CBuildingBlocks_SceneNode* m_rSceneNode;
	IEntityComponentUIEntityService* m_rEntityService;
	IUIEntityServiceWrapper* m_pEntityWrapper;
	std::weak_ptr<SRenderToTextureObjectWrapper> m_imageSourcePtr;
	RuntimeImageSource::Enum m_runtimeImageSource;
	uint32 m_spawnBatch;
	CryStringT<char> m_materialPath;
	uint64 m_cacheFlags;
	bool m_isLightGroup;
	_smart_ptr<IMaterial> m_materialPtr;
	CIGCriticalSection m_lock;
	AABB_tpl<float> m_alignedBounds;
	AABB_tpl<float> m_orientatedBounds;
	Quat_tpl<double> m_initialEntityRotation;
	CryStringT<char> m_geometryTagName;
	IPickableObject* m_pPickableObject;
	IBuildingBlocksPreviewScene* m_pPreviewScene;
	CryStringT<char> m_cacheKey;
	uint16 m_locklessFlags;
	bool m_showEntity;
	bool m_hasCachedInitialRotation;
	bool m_materialLoaded;
	float m_opacity;
};
