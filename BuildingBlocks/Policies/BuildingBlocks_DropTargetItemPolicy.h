#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_DraggableBasePolicy.h"
#include <Bindings/BindingsURL.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Matrix34.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryEntitySystem/IEntity.h>
#include <vector>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_DropTargetItem;
struct SBuildingBlocks_WidgetBaseDef;

class CBuildingBlocks_DropTargetItemPolicy : public CBuildingBlocks_DraggableBasePolicy
{
public:
	CBuildingBlocks_DropTargetItemPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_DropTargetItemPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_DropTargetItem& rWidgetDef);
	virtual ~CBuildingBlocks_DropTargetItemPolicy() override = default;

	virtual bool PrepareUpdate() override;

	virtual uint32 GetType() const override
	{
		return 1230000708u;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual void OnMoveDrag(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void OnPreStartDrag(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void OnPreStopDrag(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void OnPostStopDrag(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void OnCancelDrag() override;

private:
	Vec3 GetTransformedDragPos() const;
	void CreateDragProxy(const SBuildingBlocks_WidgetBaseDef& rDragProxyDef);
	void SetCurrentDropTargetId(uint16 dropTargetId, IEntityPtr userPtr);
	void SetCurrentOrderIndex(uint16 orderIndex, IEntityPtr userPtr);
	void EvaluateDropTargets(
		const std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& allTargets,
		const Vec3& cursorPos,
		IEntityPtr userPtr);

	const SBuildingBlocks_DropTargetItem* const m_pDropTargetItemDef;
	Matrix34 m_currentDropTargetTransform;
	CBindingsURL m_currentDropTargetIdURL;
	CBindingsURL m_currentOrderIndexURL;
	CBindingsURL m_currentDragXPosURL;
	CBindingsURL m_currentDragYPosURL;
	CBuildingBlocks_SceneNode* m_pDragProxy;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_pDragProxyDef;
	uint16 m_currentDropTargetId;
	uint16 m_originalDropTargetId;
	uint16 m_currentOrderIndex;
	uint16 m_originalOrderIndex;
	bool m_deleteProxy;
	bool m_transformIsRelative;
};
