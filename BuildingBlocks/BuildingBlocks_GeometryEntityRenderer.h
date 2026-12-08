#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEntityRenderer.h"
#include "BuildingBlocks/BuildingBlocks_GeometryEntitySceneNode.h"
#include <CryString/CryString.h>

struct IEntity;
struct IEntityComponentUIEntityService;
struct IUIEntityServiceSpawner;

class CBuildingBlocks_GeometryEntityRenderer : public CBuildingBlocks_BaseEntityRenderer
{
public:
	CBuildingBlocks_GeometryEntityRenderer(
		CBuildingBlocks_GeometryEntitySceneNode& rGeometryNode,
		IEntityComponentUIEntityService& rEntityService)
		: CBuildingBlocks_BaseEntityRenderer(rGeometryNode, rEntityService)
		, m_rGeometryNode(&rGeometryNode)
	{
	}

	virtual ~CBuildingBlocks_GeometryEntityRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1313164615u;
	}

	virtual uint32 GetType() const override
	{
		return 1313164615u;
	}

protected:
	virtual IUIEntityServiceSpawner* CreateEntitySpawner() const override;
	virtual CryStringT<char> OnCalculateCacheKey() const override;
	virtual bool GetShouldCreateWrapper() const override;
	virtual void OnSpawned(IEntity& rEntity) override;
	virtual void OnUpdate() override;

private:
	void RefreshAnimationPath(IEntity& rEntity);
	void RefreshGeometryPath(IEntity& rEntity);
	void RefreshAnimationTime(IEntity& rEntity);

	const CBuildingBlocks_GeometryEntitySceneNode* m_rGeometryNode = nullptr;
	CryStringT<char> m_geometryPath;
	float m_animationDuration = 1.0f;

	friend class CBuildingBlocks_GeometryEntitySceneNode;
};
