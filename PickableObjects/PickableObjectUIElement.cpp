#include "StdAfx.h"
#include "PickableObjects/PickableObjectUIElement.h"

CPickableObjectUIElement::CPickableObjectUIElement(const SPickableCreate_UIElement& rCreateParams)
	: CPickableObjectBase()
	, m_didHit(false)
	, m_cursorPressedMask(0)
	, m_cursorPos(0, 0)
	, m_rElement(rCreateParams.m_rElement)
	, m_layerPtr(rCreateParams.m_layerPtr)
{
	m_priority = 2 * (5 * m_rElement->GetLayer()) + 1;
}

void CPickableObjectUIElement::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	IUIElement::ECursorInputEvent eventType = IUIElement::eCIE_Action;
	switch (cursorEvent.m_state)
	{
	case SPickableCursorEvent::eCursorMoved:
		eventType = IUIElement::eCIE_MouseMove;
		break;
	case SPickableCursorEvent::eCursorPressed:
		eventType = IUIElement::eCIE_Button;
		break;
	case SPickableCursorEvent::eCursorReleased:
		eventType = IUIElement::eCIE_ButtonRelease;
		break;
	case SPickableCursorEvent::eWheel:
		eventType = IUIElement::eCIE_Wheel;
		break;
	default:
		eventType = IUIElement::eCIE_Action;
		break;
	}

	int buttonIndex = 0;
	if (cursorEvent.m_button == SPickableCursorEvent::eRight)
	{
		buttonIndex = 1;
	}
	else if (cursorEvent.m_button == SPickableCursorEvent::eMiddle)
	{
		buttonIndex = 2;
	}

	if (eventType == IUIElement::eCIE_Button)
	{
		m_cursorPressedMask |= (1 << buttonIndex);
	}
	else if (eventType == IUIElement::eCIE_ButtonRelease)
	{
		m_cursorPressedMask &= ~(1 << buttonIndex);
	}

	m_rElement->SendCursorEvent(eventType, m_cursorPos.x, m_cursorPos.y, buttonIndex, cursorEvent.m_wheelDelta);
}

void CPickableObjectUIElement::ClearPoint()
{
	if (m_cursorPressedMask != 0)
	{
		if ((m_cursorPressedMask & 1) != 0)
		{
			m_rElement->SendCursorEvent(IUIElement::eCIE_ButtonRelease, m_cursorPos.x, m_cursorPos.y, 0, 0.0f);
		}
		if ((m_cursorPressedMask & 2) != 0)
		{
			m_rElement->SendCursorEvent(IUIElement::eCIE_ButtonRelease, m_cursorPos.x, m_cursorPos.y, 1, 0.0f);
		}
		if ((m_cursorPressedMask & 4) != 0)
		{
			m_rElement->SendCursorEvent(IUIElement::eCIE_ButtonRelease, m_cursorPos.x, m_cursorPos.y, 2, 0.0f);
		}
		m_cursorPressedMask = 0;
	}

	if (m_didHit)
	{
		if (m_layerPtr != nullptr)
		{
			m_layerPtr->SetMember("hitTestDisable", SFlashVarValue(true));
		}
		m_didHit = false;
	}
}

bool CPickableObjectUIElement::IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	return m_rElement->HasFlag(IUIElement::eFUI_MOUSEEVENTS)
		&& !m_rElement->IsHiding()
		&& m_rElement->IsVisible()
		&& m_rElement->IsInit()
		&& m_rElement->GetLegacyViewCount() != 0
		&& m_rElement->GetFlashPlayer() != nullptr;
}

bool CPickableObjectUIElement::TracePoint(const Vec2_tpl<float>& uvPos)
{
	if (!m_rElement->HasFlag(IUIElement::eFUI_MOUSEEVENTS)
		|| m_rElement->IsHiding()
		|| !m_rElement->IsVisible()
		|| !m_rElement->IsInit()
		|| m_rElement->GetLegacyViewCount() == 0
		|| m_rElement->GetFlashPlayer() == nullptr)
	{
		return false;
	}

	int x = 0;
	int y = 0;
	int width = 0;
	int height = 0;
	float aspect = 0.0f;
	m_rElement->GetFlashPlayer()->GetViewport(x, y, width, height, aspect);

	const float scaledX = static_cast<float>(width) * uvPos.x;
	const float scaledY = static_cast<float>(height) * uvPos.y;
	m_cursorPos.x = static_cast<int>(scaledX >= 0.0f ? (scaledX + 0.5f) : (scaledX - 0.5f));
	m_cursorPos.y = static_cast<int>(scaledY >= 0.0f ? (scaledY + 0.5f) : (scaledY - 0.5f));
	SetDidHit(true);
	return true;
}

void CPickableObjectUIElement::SetDidHit(bool didHit)
{
	if (m_didHit != didHit)
	{
		if (m_layerPtr != nullptr)
		{
			m_layerPtr->SetMember("hitTestDisable", SFlashVarValue(!didHit));
		}
		m_didHit = didHit;
	}
}

void CPickableObjectUIElement::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_type = "Element";
	rResult.m_name.Format("%d %s", m_priority, m_rElement->GetName());
	rResult.m_isOver = m_didHit;

	const int legacyViewCount = m_rElement->GetLegacyViewCount();
	if (legacyViewCount > 0)
	{
		CryStackStringT<char, 512> legacyText;
		legacyText.Format(" (Legacy=%d)", legacyViewCount);
		rResult.m_name.append(legacyText);
	}
}
