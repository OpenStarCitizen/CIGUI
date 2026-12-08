#pragma once

#include <Bindings/IBindingsListener.h>
#include <Bindings/IBindingsNode.h>
#include <CryCore/Containers/CigFunction.h>
#include <list>
#include <vector>

class CBindingsURL;
struct IBindingsVariable;
struct IBindingsVariableService;

namespace DebugGuiUser
{
	struct SBuildingBlocks_BindingsListenerInfo;
}

class CBindingsNodeBase : public IBindingsNode
{
public:
	CBindingsNodeBase()
		: m_nullCount(0)
	{
	}

	virtual ~CBindingsNodeBase() override;

	virtual void AddVariableNotifier(IBindingsVariableService& rService, const CBindingsURL& rVariable) override;
	virtual void RemoveVariableNotifier(const CBindingsURL& rVariable) override;
	virtual void ClearVariableNotifiers() override;

	virtual void DebugGUI_ForEachListener(const CigFunction<void(const IBindingsListener&)>& cb) const override;
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override;

	virtual void AddListener(IBindingsListener* pListener) override;
	virtual bool RemoveListener(IBindingsListener* pListener) override;
	virtual bool HasListeners() const override;
	virtual void PublishVariable(const IBindingsVariable& rVariable) override;

protected:
	bool HasVariableNotifier(const CBindingsURL& rVariable) const;
	void FlushListeners();

	std::vector<IBindingsListener*> m_listeners;
	std::list<IBindingsListener::SVariableNotifier> m_variableNotifiers;
	uint16 m_nullCount;
};
