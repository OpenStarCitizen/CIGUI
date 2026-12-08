#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEntityRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <CryCore/BaseTypes.h>
#include <CryString/CryString.h>

class CBuildingBlocks_VehicleEntitySceneNode;
struct IEntity;
struct IEntityComponentUIEntityService;
struct IUIEntityServiceSpawner;

class CBuildingBlocks_VehicleEntityRenderer : public CBuildingBlocks_BaseEntityRenderer
{
public:
	CBuildingBlocks_VehicleEntityRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIEntityService& rEntityService)
		: CBuildingBlocks_BaseEntityRenderer(rSceneNode, rEntityService)
		, m_className(rSceneNode.GetField(EBuildingBlocksStringField::VehicleEntityClassName))
		, m_loadoutName(rSceneNode.GetField(EBuildingBlocksStringField::VehicleEntityLoadoutName))
	{
	}

	virtual ~CBuildingBlocks_VehicleEntityRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1313163350u;
	}

	virtual uint32 GetType() const override
	{
		return 1313163350u;
	}

protected:
	virtual IUIEntityServiceSpawner* CreateEntitySpawner() const override;
	virtual void OnSpawned(IEntity& rEntity) override;
	virtual void OnUpdate() override;
	virtual CryStringT<char> OnCalculateCacheKey() const override;
	virtual bool GetShouldCreateWrapper() const override;

private:
	CryStringT<char> m_className;
	CryStringT<char> m_loadoutName;
};
