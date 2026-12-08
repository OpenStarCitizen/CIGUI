#pragma once

#include <ICIGUI/IInputEventObject.h>
#include <list>

class CInputEventObjectBase : public IInputEventObject
{
public:
	CInputEventObjectBase()
		: m_pParent(nullptr)
		, m_childLockCounter(0)
	{
	}

	virtual ~CInputEventObjectBase() override;

	virtual bool HasParent() const override;
	virtual void SetParent(IInputEventObject* pParent) override;
	virtual void SendInputEvent(const SInputEvent& inputEvent) override;
	virtual void SendUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual void EnableFocusChain(bool enabled) override;
	virtual void DisableFocus() override;
	virtual void DebugGUI_ForEachChild(const CigFunction<void(const IInputEventObject&)>& cb) const override;
	virtual void AddChild(IInputEventObject* pChild) override;
	virtual void RemoveChild(IInputEventObject* pChild) override;

protected:
	void UnlockChildren()
	{
		--m_childLockCounter;
		if (m_childLockCounter < 1)
		{
			for (IInputEventObject* pChild : m_deleteList)
			{
				if (pChild != nullptr)
				{
					RemoveChild(pChild);
				}
			}
			m_deleteList.clear();

			for (IInputEventObject* pChild : m_addList)
			{
				if (pChild != nullptr)
				{
					AddChild(pChild);
				}
			}
			m_addList.clear();
		}
	}

	IInputEventObject* m_pParent;
	std::list<IInputEventObject*> m_children;
	std::list<IInputEventObject*> m_deleteList;
	std::list<IInputEventObject*> m_addList;
	int m_childLockCounter;
};
