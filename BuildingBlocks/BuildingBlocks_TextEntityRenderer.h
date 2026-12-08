#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEntityRenderer.h"
#include <CryCore/CryString.h>
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Math.h>
#include <cstdint>
#include <vector>

class CBuildingBlocks_TextSceneNode;
struct IEntity;
struct IEntityComponentUIAttachmentCluster;
struct IEntityComponentUIEntityService;
struct IFontMetrics;
struct IUIEntityServiceSpawner;
struct SGeomFont_ConfigDef;

class CBuildingBlocks_TextEntityRenderer : public CBuildingBlocks_BaseEntityRenderer
{
public:
	struct SGlyph
	{
		int m_handle;
		float m_fPosition;
		wchar_t m_character;
	};

	CBuildingBlocks_TextEntityRenderer(
		CBuildingBlocks_TextSceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService);
	virtual ~CBuildingBlocks_TextEntityRenderer() override = default;

	virtual uint32 GetType() const override
	{
		return 1313167444u;
	}

protected:
	virtual IUIEntityServiceSpawner* CreateEntitySpawner() const override;
	virtual void OnSpawned(IEntity& rEntity) override;
	virtual void OnUpdate() override;
	virtual CryStringT<char> OnCalculateCacheKey() const override;
	virtual bool GetShouldCreateWrapper() const override;
	virtual bool GetIsActive() const override;

private:
	void RefreshMaterialPath(IEntity& rEntity, IEntityComponentUIAttachmentCluster& rClusterComponent);
	void RefreshTextContent(IEntity& rEntity, IEntityComponentUIAttachmentCluster& rClusterComponent);
	void RefreshFormatProperties(IEntity& rEntity, IEntityComponentUIAttachmentCluster& rClusterComponent);

	std::vector<SGlyph> m_glyphs;
	const IFontMetrics* m_pFontMetrics;
	const SGeomFont_ConfigDef* m_pGeomFontConfig;
	AABB_tpl<float> m_calulatedBounds;
};
