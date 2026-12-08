#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEntityRenderer.h"
#include <CryString/CryString.h>

class CBuildingBlocks_SceneNode;
struct IEntity;
struct IEntityComponentUIEntityService;
struct ISkeletonAnim;
struct IUIEntityServiceSpawner;

class CBuildingBlocks_ActorEntityRenderer : public CBuildingBlocks_BaseEntityRenderer
{
public:
	CBuildingBlocks_ActorEntityRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService)
		: CBuildingBlocks_BaseEntityRenderer(rSceneNode, rEntityService)
	{
	}

	virtual ~CBuildingBlocks_ActorEntityRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1313162049u;
	}

	virtual uint32 GetType() const override
	{
		return 1313162049u;
	}

protected:
	virtual IUIEntityServiceSpawner* CreateEntitySpawner() const override;
	virtual void OnSpawned(IEntity& rEntity) override;
	virtual void OnUpdate() override;
	virtual CryStringT<char> OnCalculateCacheKey() const override;
	virtual bool GetShouldCreateWrapper() const override;

private:
	void RefreshIdleAnim(ISkeletonAnim& rSkeletonAnim);
	void RefreshActorDNA();
};
