#pragma once

#include "PickableObjects/PickableObjectBase.h"
#include <CryMath/Cry_Matrix34.h>
#include <CryString/CryString.h>
#include <vector>

class CPickableObjectAspectConstraint : public CPickableObjectBase
{
public:
	explicit CPickableObjectAspectConstraint(const char* debugName);
	~CPickableObjectAspectConstraint() override = default;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	bool TracePoint(const Vec2& uvPos) override;
	void DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	bool IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;

	void SetParams(float contentAspect, int priority);

protected:
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	void AddChild(IPickableObject* pPickable) override;
	void RemoveChild(IPickableObject* pPickable) override;
	Vec3d OnTransformObjectPosition(Vec3d objectPosition) const override;

private:
	Matrix34 m_matTransform;
	std::vector<IPickableObject*> m_pickableScratchStorage;
	float m_contentAspect;
	float m_sourceAspect;

	struct
	{
		string m_name;
		Vec2 m_cursorPos;
	} m_debugInfo;
};
