#pragma once

#include "BuildingBlocks/BuildingBlocks_SceneOrderingProfile.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/SmartPtr.h>
#include <CryFlash/IFlashPlayer.h>
#include <memory>
#include <unordered_map>
#include <vector>

struct IPickableObject;

struct IBuildingBlocksFlashService
{
	virtual ~IBuildingBlocksFlashService() = default;
	virtual IFlashPlayer* GetFlashPlayer() const = 0;
	virtual const _smart_ptr<IFlashPlayerWrapper>& GetFlashPlayerWrapper() const = 0;
	virtual const SBuildingBlocks_ViewMetrics& GetViewMetrics() const = 0;
	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() const = 0;
	virtual void CreateObject(
		const std::shared_ptr<IFlashVariableObject>& varObjParams,
		int rttoId,
		SFlashVarValue& rParent,
		const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
		SFlashVarValue& rResult) = 0;
	virtual void CreateSubObject(
		SFlashVarValue& rParent,
		int rttoId,
		const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
		SFlashVarValue& rResult) = 0;
	virtual void DestroyObject(
		const std::shared_ptr<IFlashVariableObject>& pVarObj,
		int rttoId) = 0;
	virtual void DestroyAllObjects() = 0;
	virtual void FlushDestroyList() = 0;
	virtual IPickableObject* GetPickableObject() const = 0;
	virtual void SetCanvasPickable(IPickableObject* pPickable) = 0;
	virtual int DebugGUI_GetObjectCount() const = 0;
	virtual void DebugGUI_DumpObjects() = 0;
};

struct SBuildingBlocks_FlashService : public IBuildingBlocksFlashService
{
public:
	SBuildingBlocks_FlashService(
		IFlashPlayer* rFlashPlayer,
		IFlashVariableObject* rViewController);
	virtual ~SBuildingBlocks_FlashService() override;

	virtual IFlashPlayer* GetFlashPlayer() const override
	{
		return m_rFlashPlayer;
	}

	virtual const _smart_ptr<IFlashPlayerWrapper>& GetFlashPlayerWrapper() const override;

	virtual const SBuildingBlocks_ViewMetrics& GetViewMetrics() const override
	{
		return m_rViewMetrics;
	}

	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() const override;
	virtual void CreateObject(
		const std::shared_ptr<IFlashVariableObject>& varObjParams,
		int rttoId,
		SFlashVarValue& rParent,
		const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
		SFlashVarValue& rResult) override;
	virtual void CreateSubObject(
		SFlashVarValue& rParent,
		int rttoId,
		const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
		SFlashVarValue& rResult) override;
	virtual void DestroyObject(
		const std::shared_ptr<IFlashVariableObject>& pVarObj,
		int rttoId) override;
	virtual void DestroyAllObjects() override;
	virtual void FlushDestroyList() override;

	virtual IPickableObject* GetPickableObject() const override
	{
		return m_pickableCanvas2D;
	}

	virtual void SetCanvasPickable(IPickableObject* pPickable) override;

	virtual int DebugGUI_GetObjectCount() const override
	{
		return m_debugGUI_objectCount;
	}

	virtual void DebugGUI_DumpObjects() override;

	void EnableDestroy(bool enable);
	void DestroyAll();
	void ReleaseDestroyList();

private:
	void DecrementRTTOIDObjectCount(int rttoId);

public:
	IPickableObject* m_pickableCanvas2D = nullptr;
	int m_debugGUI_objectCount = 0;
	std::vector<std::shared_ptr<IFlashVariableObject>> m_destroyList;
	_smart_ptr<IFlashPlayerWrapper> m_flashPlayerWrapper;
	std::unordered_map<int, uint16> m_rttoIdObjectCounts;
	SBuildingBlocks_ViewMetrics m_rViewMetrics;
	IFlashPlayer* m_rFlashPlayer = nullptr;
	IFlashVariableObject* m_rViewController = nullptr;
	std::unique_ptr<IBuildingBlocks_SceneOrderingProfile> m_pSceneOrderingProfile;
	bool m_enableDestroy = true;
};
