#pragma once

#include "BuildingBlocks/BuildingBlocks_Base2DRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneOrderingProfile.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <memory>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksFlashService;
struct IBuildingBlocks_SceneOrderingProfile;
struct IDebugGUI;
struct IFlashVariableObject;

class CBuildingBlocks_BaseFlashRenderer : public CBuildingBlocks_Base2DRenderer
{
public:
	CBuildingBlocks_BaseFlashRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksFlashService& rFlashService);
	virtual ~CBuildingBlocks_BaseFlashRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1279672642u;
	}

	virtual uint32 GetType() const override
	{
		return 1279672642u;
	}

	virtual void Register() override;
	virtual void Unregister() override;
	virtual void Update() override;

	virtual const char* DebugGUI_GetName() const override
	{
		return "Flash";
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return EBuildingBlocks_RendererType::Flash;
	}

	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() override;

protected:
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;

	virtual const char* GetFlashClassName() const;
	virtual void DrawShape(IFlashVariableObject& rVarObject);
	virtual void OnSetFlashObject(IFlashVariableObject* pFlashObject) {}
	virtual void OnAddDebugHelpers(IFlashVariableObject& rVarObject) {}
	virtual void PopulateFlashObject(IFlashVariableObject& rParams);

	float GetStrokeAlignmentOffset() const;

	IBuildingBlocksFlashService* m_rFlashService;
	std::shared_ptr<IFlashVariableObject> m_flashObject;
	std::shared_ptr<IFlashVariableObject> m_clipMask;
	std::shared_ptr<IFlashVariableObject> m_fillMask;
	std::shared_ptr<IFlashVariableObject> m_subRootObject;
	std::shared_ptr<IFlashVariableObject> m_pDebugDrawObject;
	SBuildingBlocks_SceneOrderingProfileKey m_objectOrderKey;
	SBuildingBlocks_SceneOrderingProfileKey m_subObjectOrderKey;
	std::unique_ptr<IBuildingBlocks_SceneOrderingProfile> m_pSceneOrderingProfile;

private:
	void Draw();
	void UpdateMaskState();
	void AddDebugHelpers(IFlashVariableObject& rVarObject);
};
