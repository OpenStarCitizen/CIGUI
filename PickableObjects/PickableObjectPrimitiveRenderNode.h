#pragma once

#include "PickableObjects/PickableObjectBase.h"
#include <CryEntitySystem/IEntity.h>
#include <vector>

struct IPrimitiveRenderNode;

class CPickableObjectPrimitiveRenderNode : public CPickableObjectBase
{
public:
	CPickableObjectPrimitiveRenderNode(const IPrimitiveRenderNode* rRenderNode, IEntityPtr hostPtr);
	~CPickableObjectPrimitiveRenderNode() override = default;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	void ClearPoint() override;
	bool TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult) override;
	Vec3d GetPosition() const override;
	bool HasChildren() const override;
	IPickableObject* GetPickedObjectToRotate() override;
	bool IsHolographic() const override;
	EPickableCollision GetCollisionType() const override { return EPickableCollision::Cutout; }
	void DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	IEntityPtr GetEntityHost() const override;
	bool ChildHasBlockable() const override;
	bool IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const override;

	virtual bool TraceLineChildren(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult, std::vector<IPickableObject*>& outIntersection);

protected:
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	void AddChild(IPickableObject* pPickable) override;
	void RemoveChild(IPickableObject* pPickable) override;
	Vec3d OnTransformObjectPosition(Vec3d objectPosition) const override;

private:
	const IPrimitiveRenderNode* m_rRenderNode;
	std::vector<IPickableObject*> m_pickableScratchStorage;
	IEntityPtr m_hostPtr;

	struct
	{
		uint32 m_hitTick;
	} m_debugInfo;
};
