#include "StdAfx.h"
#include "InputEventObjects/InputEventObjectRoot.h"

void CInputEventObjectRoot::SendInputEvent(const SInputEvent& inputEvent)
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	CInputEventObjectBase::SendInputEvent(inputEvent);
}

void CInputEventObjectRoot::SendUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	CInputEventObjectBase::SendUIAction(actionId, activationMode, value);
}

void CInputEventObjectRoot::AddChild(IInputEventObject* pChild)
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	CInputEventObjectBase::AddChild(pChild);
}

void CInputEventObjectRoot::RemoveChild(IInputEventObject* pChild)
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	CInputEventObjectBase::RemoveChild(pChild);
}

void CInputEventObjectRoot::DebugGUI_FetchInfo(DebugGuiUser::SInputEventObject_Info& rResult) const
{
	rResult.m_type = "<root>";
	rResult.m_name = "Base";
	rResult.m_hasChildren = !m_children.empty();
}

void CInputEventObjectRoot::DebugGUI_ForEachChild(const CigFunction<void(const IInputEventObject&)>& cb) const
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	CInputEventObjectBase::DebugGUI_ForEachChild(cb);
}
