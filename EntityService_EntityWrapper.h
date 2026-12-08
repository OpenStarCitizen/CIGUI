#pragma once


#include <Bindings/BindingsURL.h>
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/IEntity.h>
#include <CryGame/Items/IItemPort.h>
#include <CryString/CryString.h>
#include <memory>
#include <vector>

struct IBuildingBlocksPreviewScene;
struct IBuildingBlocksRenderToTextureOwner;
struct ILocalEntitySpawnBatch;
struct IMaterial;
struct IUIEntityServiceSpawner;

class CUIEntityService_EntityWrapper
	: public IUIEntityServiceWrapper
	, public IItemPortListener
{
public:
	CUIEntityService_EntityWrapper(int uid, const IUIEntityServiceSpawner* rSpawner, IBuildingBlocksPreviewScene* rPreviewScene, IEntityPtr hostPtr);
	virtual ~CUIEntityService_EntityWrapper() override;

	virtual bool SpawnEntity(std::unique_ptr<ILocalEntitySpawnBatch>& rSpawnBatch) const override;
	virtual void SetSpawner(const IUIEntityServiceSpawner* pSpawner) override;
	virtual void SetPreviewScene(IBuildingBlocksPreviewScene* pPreviewScene) override;
	virtual void SetEntity(IEntityPtr entityPtr) override;
	virtual void SetStatusURL(const CBindingsURL& rStatusURL) override;
	virtual void SetOverrideMaterial(const _smart_ptr<IMaterial>& overrideMaterial) override;
	virtual const char* GetOverrideMaterialName() override;
	virtual void AddDependency(IEntityPtr entityPtr) override;
	virtual void RemoveDependency(IEntityPtr entityPtr) override;
	virtual void Hide(bool hide) override;
	virtual void UpdateCacheKey(const CryStringT<char>& rCachedKey) override;
	virtual int GetID() const override;
	virtual const CryStringT<char>& GetCacheKey() const override;
	virtual CryStringT<char> GetSpawnerCacheKey() const override;
	virtual IEntityPtr GetEntity() const override;
	virtual IBuildingBlocksRenderToTextureOwner* GetRenderToTextureOwner() const override;
	virtual IBuildingBlocksPreviewScene* GetPreviewScene() const override;
	virtual const CBindingsURL& GetStatusURL() const override;
	virtual bool GetIsIncludedInGroundingEffects() const override;
	virtual void SetIsIncludedInGroundingEffects(bool include) override;
	virtual void DebugGUI_ForEachDependency(const CigFunction<void(IEntityPtr)>& cb) const override;

private:
	virtual void OnEntityAttached(IItemPort* pPort) override;
	virtual void OnEntityDetached(IItemPort* pPort) override;
	virtual void OnPortDestroyed(IItemPort* pPort) override;

	std::vector<IEntityPtr> m_entDependencies;
	std::unique_ptr<const IUIEntityServiceSpawner> m_spawnerPtr;
	CBindingsURL m_statusURL;
	IEntityPtr m_entityPtr;
	IEntityPtr m_hostPtr;
	_smart_ptr<IMaterial> m_overrideMaterial;
	IBuildingBlocksPreviewScene* m_pPreviewScene;
	int m_uid;
	CryStringT<char> m_cacheKey;
	bool m_isHidden;
	bool m_isIncludedInGroundingEffects;
};
