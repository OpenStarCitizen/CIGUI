#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEntityRenderer.h"
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryEntitySystem/IComponent.h>
#include <CryString/CryString.h>

class CBuildingBlocks_SceneNode;
struct IEntity;
struct IEntityComponentUIEntityService;
struct IItemPortContainer;
struct IUIEntityServiceSpawner;
struct SItemPreview_Config;

class CBuildingBlocks_GeneralEntityRenderer : public CBuildingBlocks_BaseEntityRenderer
{
public:
	CBuildingBlocks_GeneralEntityRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService,
		const DataCoreRecordRef<SItemPreview_Config>& rPreviewConfigDef,
		const char* szSpawnerType)
		: CBuildingBlocks_BaseEntityRenderer(rSceneNode, rEntityService)
		, m_previewConfigDef(rPreviewConfigDef)
		, m_spawnerType(szSpawnerType)
	{
		RefreshEntityClassName();
		m_cacheFlags |= 0x81000uLL;
	}

	virtual ~CBuildingBlocks_GeneralEntityRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1313164871u;
	}

	virtual uint32 GetType() const override
	{
		return 1313164871u;
	}

	virtual void Deactivate() override;

protected:
	virtual IUIEntityServiceSpawner* CreateEntitySpawner() const override;
	virtual CryStringT<char> OnCalculateCacheKey() const override;
	virtual bool GetShouldCreateWrapper() const override;
	virtual void OnSpawned(IEntity& rEntity) override;
	virtual void OnUpdate() override;
	virtual bool GetIsActive() const override;

private:
	void RefreshGeneralLoadout(const TComponentPtr<IItemPortContainer> itemPortContainer);
	void RefreshEntityClassName();

	const DataCoreRecordRef<SItemPreview_Config> m_previewConfigDef;
	const CryStringT<char> m_spawnerType;
	CryStringT<char> m_className;
};
