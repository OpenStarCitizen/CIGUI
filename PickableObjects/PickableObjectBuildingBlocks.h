#pragma once

#include "PickableObjects/PickableObjectBase.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryString/CryString.h>
#include <memory>
#include <vector>

class CBuildingBlocks_CardSceneNode;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_SceneNodeWrapper;

class CPickableObjectBuildingBlocksCanvas2D : public CPickableObjectBase
{
public:
	CPickableObjectBuildingBlocksCanvas2D(IBuildingBlocksCanvasEnvironment* rInstance, CBuildingBlocks_SceneNode* rRootNode, int priority, EPickableCollision collisionType, const char* debugName);
	~CPickableObjectBuildingBlocksCanvas2D() override;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	ECursor GetCursor() const override;
	bool IsHeld() const override;
	void ClearPoint() override;
	void ClearCursorDown() override;
	bool TracePoint(const Vec2& uvPos) override;
	bool GetHasPickedObjects() const override;
	bool CanInteractWith() const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	bool HasHoverFriction(Vec3& rOUT_elementSize, bool& rOUT_bHoverStateEnabled) const override;
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	bool IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;
	bool GetCursorOver() const override { return m_cursorOver; }
	Vec3d OnTransformObjectPosition(Vec3d objectPosition) const override;

	void SetHasFocus(bool hasFocus);
	Vec2 GetCursorPos() const;
	void RequestCursorUpdate();
	void FlushCursorUpdate();

protected:
	virtual bool DoCursorUpdate(bool doUpdate);

	void SendCursorEventImpl(const SPickableCursorEvent& cursorEvent, CBuildingBlocks_SceneNode* rRootNode);
	void ClearPointImpl(CBuildingBlocks_SceneNode* rRootNode);
	bool DoCursorUpdateImpl(CBuildingBlocks_SceneNode* rRootNode, bool doUpdate);
	bool InterectsCanvasElement(CBuildingBlocks_SceneNode* rRootNode, const Vec2& pos) const;
	void GetNodeList(CBuildingBlocks_SceneNode* rRootNode, std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rOUT_nodes, int mask, bool activeOnly, bool sortByLayer) const;

	const EPickableCollision m_collisionType;
	Vec2 m_cursorPos;
	Vec2 m_focusedCursorPos;
	bool m_cursorOver;
	std::weak_ptr<SBuildingBlocks_SceneNodeWrapper> m_pLastPickedNode;
	std::weak_ptr<SBuildingBlocks_SceneNodeWrapper> m_pLastCursorDownNode;
	bool m_hasFocus;
	IBuildingBlocksCanvasEnvironment* m_rInstance;
	CBuildingBlocks_SceneNode* m_rRootNode;
	IPickableObject* m_pPickedObject;
	bool m_requestCursorUpdate;

	struct
	{
		string m_name;
		bool m_isOver;
		Vec3d m_position;
	} m_debugInfo;
};

class CPickableObjectBuildingBlocksCard : public CPickableObjectBuildingBlocksCanvas2D
{
public:
	CPickableObjectBuildingBlocksCard(IBuildingBlocksCanvasEnvironment* rInstance, CBuildingBlocks_CardSceneNode* rCardNode, int priority, EPickableCollision collisionType, const char* debugName);
	~CPickableObjectBuildingBlocksCard() override = default;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	void ClearPoint() override;
	bool TracePoint(const Vec2& uvPos) override;
	IPickableObject* GetPickedObjectToRotate() override { return this; }
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	bool IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;
	Vec3d OnTransformObjectPosition(Vec3d objectPosition) const override;

protected:
	bool DoCursorUpdate(bool updateNodes) override;

private:
	CBuildingBlocks_CardSceneNode* m_rCardNode;
};

class CPickableObjectBuildingBlocksSceneNode : public CPickableObjectBase
{
public:
	explicit CPickableObjectBuildingBlocksSceneNode(CBuildingBlocks_SceneNode* rSceneNode);
	~CPickableObjectBuildingBlocksSceneNode() override = default;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	ECursor GetCursor() const override;
	void ClearPoint() override;
	bool TracePoint(const Vec2& uvPos) override;
	bool CanInteractWith() const override;
	bool IsHolographic() const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	bool HasHoverFriction(Vec3& rOUT_elementSize, bool& rOUT_bHoverStateEnabled) const override;
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	bool IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;
	Vec3d OnTransformObjectPosition(Vec3d objectPosition) const override;

private:
	CBuildingBlocks_SceneNode* m_rSceneNode;
	Vec3 m_cursorPos;
};
