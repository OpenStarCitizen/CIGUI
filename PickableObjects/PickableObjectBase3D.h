#pragma once

#include "PickableObjects/PickableObjectBase.h"
#include <vector>

class CPickableObjectBase3D : public CPickableObjectBase
{
public:
	CPickableObjectBase3D(EPickableSolid solidType, EPickableCollision collisionType, bool linkToRoot = true)
		: m_linkToRoot(linkToRoot)
		, m_solidType(solidType)
		, m_collisionType(collisionType)
	{
		m_is3D = true;
	}
	~CPickableObjectBase3D() override;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	void ClearPoint() override;
	EPickableSolid GetInteractionRayType() const override;
	IPickableObject* GetPickedObjectToRotate() override;
	EPickableCollision GetCollisionType() const override;
	void DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const override;
	bool ChildHasBlockable() const override;

protected:
	void AddChild(IPickableObject* pPickable) override;
	void RemoveChild(IPickableObject* pPickable) override;
	void ClearPickedObject();

	const bool m_linkToRoot;
	const EPickableSolid m_solidType;
	const EPickableCollision m_collisionType;
	std::vector<IPickableObject*> m_pickableScratchStorage;
};
