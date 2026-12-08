#pragma once

#include <ICIGUI/IContextComponentInstance.h>

struct IBaseContextComponent;
struct SCtxGraph_ComponentDef;

class CContextComponentInstanceBase : public IContextComponentInstance
{
public:
	CContextComponentInstanceBase(const IBaseContextComponent* rBaseContextComponent, const SCtxGraph_ComponentDef* rParams)
		: m_rBaseContextComponent(rBaseContextComponent)
		, m_rParams(rParams)
	{
	}

	virtual ~CContextComponentInstanceBase() override = default;

	virtual void OnFocus() override {}
	virtual void OnUnfocus() override {}
	virtual void OnRun(float deltaTime) override {}
	virtual void OnRunImpl(float deltaTime) override {}

protected:
	const IBaseContextComponent& BaseContextComponent() const { return *m_rBaseContextComponent; }
	const SCtxGraph_ComponentDef& Params() const { return *m_rParams; }

	const IBaseContextComponent* m_rBaseContextComponent;
	const SCtxGraph_ComponentDef* m_rParams;
};
