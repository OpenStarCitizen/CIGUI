#pragma once

#include "PickableObjects/PickableObjectBase.h"

#include <memory>

struct IFlashVariableObject;
struct IUIElement;
struct SPickableCreate_UIElement;

class CPickableObjectUIElement : public CPickableObjectBase
{
public:
	explicit CPickableObjectUIElement(const SPickableCreate_UIElement& rCreateParams);
	virtual ~CPickableObjectUIElement() override = default;

	virtual void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	virtual void ClearPoint() override;
	virtual bool TracePoint(const Vec2_tpl<float>& uvPos) override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual bool IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;

private:
	void SetDidHit(bool didHit);

	bool m_didHit;
	int m_cursorPressedMask;
	Vec2_tpl<int> m_cursorPos;
	IUIElement* m_rElement;
	std::shared_ptr<IFlashVariableObject> m_layerPtr;
};
