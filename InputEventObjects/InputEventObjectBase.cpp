#include "StdAfx.h"
#include "InputEventObjects/InputEventObjectBase.h"

#include <algorithm>

CInputEventObjectBase::~CInputEventObjectBase()
{
	if (m_pParent != nullptr)
	{
		m_pParent->RemoveChild(this);
		m_pParent = nullptr;
	}
}

bool CInputEventObjectBase::HasParent() const
{
	return m_pParent != nullptr;
}

void CInputEventObjectBase::SetParent(IInputEventObject* pParent)
{
	if (m_pParent != pParent)
	{
		if (m_pParent != nullptr)
		{
			m_pParent->RemoveChild(this);
		}
		m_pParent = pParent;
		if (pParent != nullptr)
		{
			pParent->AddChild(this);
		}
	}
}

void CInputEventObjectBase::SendInputEvent(const SInputEvent& inputEvent)
{
	++m_childLockCounter;
	for (IInputEventObject* pChild : m_children)
	{
		if (pChild != nullptr && pChild->GetIsActive())
		{
			pChild->SendInputEvent(inputEvent);
		}
	}
	UnlockChildren();
}

void CInputEventObjectBase::SendUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	++m_childLockCounter;
	for (IInputEventObject* pChild : m_children)
	{
		if (pChild != nullptr && pChild->GetIsActive())
		{
			pChild->SendUIAction(actionId, activationMode, value);
		}
	}
	UnlockChildren();
}

void CInputEventObjectBase::EnableFocusChain(bool enabled)
{
	++m_childLockCounter;
	for (IInputEventObject* pChild : m_children)
	{
		if (pChild != nullptr && pChild->GetIsActive())
		{
			pChild->EnableFocusChain(enabled);
		}
	}
	UnlockChildren();
}

void CInputEventObjectBase::DisableFocus()
{
	++m_childLockCounter;
	for (IInputEventObject* pChild : m_children)
	{
		if (pChild != nullptr && pChild->GetIsActive())
		{
			pChild->DisableFocus();
		}
	}
	UnlockChildren();
}

void CInputEventObjectBase::AddChild(IInputEventObject* pChild)
{
	if (pChild == nullptr)
	{
		CRY_ASSERT_MESSAGE(pChild, "[InputFocus] %s : Child is null", "CInputEventObjectBase::AddChild");
		return;
	}

	if (m_childLockCounter != 0)
	{
		m_addList.push_back(pChild);
	}
	else
	{
		m_children.push_back(pChild);
	}
}

void CInputEventObjectBase::RemoveChild(IInputEventObject* pChild)
{
	if (pChild == nullptr)
	{
		CRY_ASSERT_MESSAGE(pChild, "[InputFocus] %s : Child is null", "CInputEventObjectBase::RemoveChild");
		return;
	}

	std::list<IInputEventObject*>::iterator it = std::find(m_children.begin(), m_children.end(), pChild);
	if (it != m_children.end())
	{
		if (m_childLockCounter != 0)
		{
			m_deleteList.emplace_back(pChild);
		}
		else
		{
			m_children.erase(it);
		}
	}
}

void CInputEventObjectBase::DebugGUI_ForEachChild(const CigFunction<void(const IInputEventObject&)>& cb) const
{
	for (const IInputEventObject* pChild : m_children)
	{
		if (pChild != nullptr)
		{
			cb(*pChild);
		}
	}
}
