#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <CryCore/Math/Cry_Geo.h>
#include <CryEntitySystem/IEntity.h>
#include <ICIGUI/IBuildingBlocksDraggablePolicy.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_DraggablePolicyBase;

class CBuildingBlocks_DraggableBasePolicy
	: public CBuildingBlocks_PolicyBase
	, public IBuildingBlocksDraggablePolicy
{
public:
	CBuildingBlocks_DraggableBasePolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment)
		: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
		, m_originCursorPos(0.0f, 0.0f, 0.0f)
		, m_dragPosition(0.0f, 0.0f, 0.0f)
		, m_dragOffset(0.0f, 0.0f, 0.0f)
		, m_dragCenterOffset(0.0f, 0.0f, 0.0f)
		, m_isDragging(false)
		, m_pDraggableBaseDef(nullptr)
	{
	}

	CBuildingBlocks_DraggableBasePolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_DraggablePolicyBase& rDef)
		: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
		, m_originCursorPos(0.0f, 0.0f, 0.0f)
		, m_dragPosition(0.0f, 0.0f, 0.0f)
		, m_dragOffset(0.0f, 0.0f, 0.0f)
		, m_dragCenterOffset(0.0f, 0.0f, 0.0f)
		, m_isDragging(false)
		, m_pDraggableBaseDef(&rDef)
	{
	}

	virtual ~CBuildingBlocks_DraggableBasePolicy() override = default;

	virtual Vec3 GetDragPosition() const override;
	virtual bool GetIsDragging() const override;
	virtual void HandleButtonDown(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void HandleCursorMove(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void HandleButtonUp(const Vec3& cursorPos, IEntityPtr userPtr) override;
	virtual void HandleClearCursor(IEntityPtr userPtr) override;

protected:
	virtual void OnMoveDrag(const Vec3& cursorPos, IEntityPtr userPtr) {}
	virtual void OnPreStartDrag(const Vec3& cursorPos, IEntityPtr userPtr) {}
	virtual void OnPostStartDrag(const Vec3& cursorPos, IEntityPtr userPtr) {}
	virtual void OnPreStopDrag(const Vec3& cursorPos, IEntityPtr userPtr) {}
	virtual void OnPostStopDrag(const Vec3& cursorPos, IEntityPtr userPtr) {}
	virtual void OnCancelDrag() {}

	void StartDrag(const Vec3& cursorPos, IEntityPtr userPtr);
	void DragTerminatedImpl(IEntityPtr userPtr);

	Vec3 m_originCursorPos;
	Vec3 m_dragPosition;
	Vec3 m_dragOffset;
	Vec3 m_dragCenterOffset;
	bool m_isDragging;
	const SBuildingBlocks_DraggablePolicyBase* m_pDraggableBaseDef;
};
