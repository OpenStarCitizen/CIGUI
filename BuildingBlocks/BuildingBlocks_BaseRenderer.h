#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Vector3.h>
#include <ICIGUI/IBuildingBlocksRenderer.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksPreviewScene;
struct IBuildingBlocks_SceneOrderingProfile;
struct IDebugGUI;

class CBuildingBlocks_BaseRenderer : public IBuildingBlocksRenderer
{
public:
	CBuildingBlocks_BaseRenderer()
		: m_pPreviewScene(nullptr)
	{
	}

	explicit CBuildingBlocks_BaseRenderer(CBuildingBlocks_SceneNode&)
		: m_pPreviewScene(nullptr)
	{
	}

	virtual ~CBuildingBlocks_BaseRenderer() override;

	virtual void Register() override {}
	virtual void Unregister() override {}
	virtual void Activate(IBuildingBlocksPreviewScene& rPreviewScene) override;
	virtual void Deactivate() override;
	virtual void PrepareUpdate() override {}
	virtual void Update() override {}
	virtual bool OptimizedBaseResize(const Vec3_tpl<float>& rPrevSize, const Vec3_tpl<float>& rNewSize) override
	{
		return false;
	}
	virtual const char* DebugGUI_GetName() const override = 0;
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) override {}
	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override = 0;
	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() override
	{
		return nullptr;
	}
	virtual uint32 GetType() const override
	{
		return 0u;
	}

	IBuildingBlocksPreviewScene* GetPreviewScene() const;

protected:
	virtual void OnActivate() = 0;
	virtual void OnDeactivate() = 0;

	bool DebugGUI_ShouldDebugDrawEntity(IEntityPtr entity) const;

	IBuildingBlocksPreviewScene* m_pPreviewScene;
};
