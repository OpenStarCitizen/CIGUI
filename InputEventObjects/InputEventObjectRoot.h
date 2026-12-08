#pragma once

#include "InputEventObjects/InputEventObjectBase.h"
#include <CryThreading/CryAtomics.h>

class CInputEventObjectRoot : public CInputEventObjectBase
{
public:
	CInputEventObjectRoot() = default;
	virtual ~CInputEventObjectRoot() override = default;

	virtual void SendInputEvent(const SInputEvent& inputEvent) override;
	virtual bool GetIsActive() const override { return true; }
	virtual void SendUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual void DebugGUI_ForEachChild(const CigFunction<void(const IInputEventObject&)>& cb) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SInputEventObject_Info& rResult) const override;

protected:
	virtual void AddChild(IInputEventObject* pChild) override;
	virtual void RemoveChild(IInputEventObject* pChild) override;

private:
	mutable CIGCriticalSection m_listLock;
};
