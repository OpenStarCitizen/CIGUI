#pragma once

#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Math.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <map>
#include <memory>

struct IBuildingBlocksRenderToTextureOwner;
struct IPickableStorageNotifier;

class CBuildingBlocks_PreviewSceneService : public IBuildingBlocksPreviewSceneService
{
public:
	struct SPreviewScene
	{
		uint32 m_refCount = 0;
		std::unique_ptr<IBuildingBlocksPreviewScene> m_scene;
	};

	CBuildingBlocks_PreviewSceneService(
		IPickableStorageNotifier* pPickableNotifier,
		const SBuildingBlocks_PreviewSceneBaseDef* pDefaultPreviewScene,
		IBuildingBlocksRenderToTextureOwner* pDefaultPreviewSceneRttOwner);
	virtual ~CBuildingBlocks_PreviewSceneService() override = default;

	virtual void SetRootParams(
		const AABB_tpl<float>& bounds,
		const QuatT_tpl<float>& offset,
		float scale,
		float sizeX,
		float sizeY,
		float cardStageRadius,
		const char* callerName) override;
	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(const SBuildingBlocksPreviewSceneID& rUid) override;
	virtual void DestroyPreviewScene(const SBuildingBlocksPreviewSceneID& rUid) override;
	virtual IBuildingBlocksPreviewScene* FindPreviewScene(const SBuildingBlocksPreviewSceneID& rUid) const override;
	virtual const SBuildingBlocksPreviewSceneID GetDefaultPreviewSceneID() const override;

private:
	static unsigned int s_uniqueIdCount;

	const SBuildingBlocksPreviewSceneID m_defaultPreviewSceneID;
	std::map<SBuildingBlocksPreviewSceneID, SPreviewScene> m_previewScenes;
	IPickableStorageNotifier* m_pPickableNotifier = nullptr;
	QuatTS_tpl<float> m_entityRootTransform;
	QuatTS_tpl<float> m_rttRootTransform;
	QuatTS_tpl<float> m_scaledRootTransform;
};
