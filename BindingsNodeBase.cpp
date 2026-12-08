#include "StdAfx.h"
#include "BindingsNodeBase.h"

#include "CIGUICVars.h"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <ICIGUI/IDebugGUI_BuildingBlocksInstance.h>
#include <algorithm>
#include <limits>

CBindingsNodeBase::~CBindingsNodeBase()
{
	for (const IBindingsListener::SVariableNotifier& notifier : m_variableNotifiers)
	{
		notifier.m_rService->RemoveVariableListener(notifier.m_url, this, false);
	}
}

void CBindingsNodeBase::AddVariableNotifier(IBindingsVariableService& rService, const CBindingsURL& rVariable)
{
	CRY_ASSERT_MESSAGE(rVariable.IsValid(), "[Bindings] %s : Passed invalid URL", "CBindingsNodeBase::AddVariableNotifier");
	CRY_ASSERT_MESSAGE(!HasVariableNotifier(rVariable), "[Bindings] %s : Attempted to add a URL '%s' which is already added", "CBindingsNodeBase::AddVariableNotifier", rVariable.c_str());

	m_variableNotifiers.emplace_back(&rService, rVariable);
}

void CBindingsNodeBase::RemoveVariableNotifier(const CBindingsURL& rVariable)
{
	CRY_ASSERT_MESSAGE(rVariable.IsValid(), "[Bindings] %s : Passed invalid URL", "CBindingsNodeBase::RemoveVariableNotifier");

	bool didFind = false;
	for (std::list<IBindingsListener::SVariableNotifier>::iterator it = m_variableNotifiers.begin(); it != m_variableNotifiers.end(); ++it)
	{
		if (it->m_url.GetID() == rVariable.GetID())
		{
			m_variableNotifiers.erase(it);
			didFind = true;
			break;
		}
	}

	CRY_ASSERT_MESSAGE(didFind, "[Bindings] %s : Attempted to remove a URL '%s' which wasn't added", "CBindingsNodeBase::RemoveVariableNotifier", rVariable.c_str());
}

void CBindingsNodeBase::ClearVariableNotifiers()
{
	m_variableNotifiers.clear();
}

void CBindingsNodeBase::DebugGUI_ForEachListener(const CigFunction<void(const IBindingsListener&)>& cb) const
{
	for (const IBindingsListener* pListener : m_listeners)
	{
		if (pListener != nullptr)
		{
			cb(*pListener);
		}
	}
}

void CBindingsNodeBase::DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const
{
	rResult.m_hasListeners = !m_listeners.empty();
}

void CBindingsNodeBase::AddListener(IBindingsListener* pListener)
{
	CRY_ASSERT_MESSAGE(!stl::find(m_listeners, pListener), "[Bindings] Listener already added");
	CRY_ASSERT(pListener);

	if (m_nullCount > 0)
	{
		for (size_t i = 0; i < m_listeners.size(); ++i)
		{
			if (m_listeners[i] == nullptr)
			{
				m_listeners[i] = pListener;
				--m_nullCount;
				return;
			}
		}
	}

	m_listeners.push_back(pListener);
}

bool CBindingsNodeBase::RemoveListener(IBindingsListener* pListener)
{
	CRY_ASSERT(pListener);

	const std::vector<IBindingsListener*>::iterator it = std::find(m_listeners.begin(), m_listeners.end(), pListener);
	if (it == m_listeners.end())
	{
		return false;
	}

	CRY_ASSERT(m_nullCount < std::numeric_limits<uint16>::max());
	*it = nullptr;
	++m_nullCount;
	return true;
}

bool CBindingsNodeBase::HasListeners() const
{
	CRY_ASSERT(m_listeners.size() >= m_nullCount);
	return m_listeners.size() != m_nullCount;
}

void CBindingsNodeBase::PublishVariable(const IBindingsVariable& rVariable)
{
	FlushListeners();

	const size_t count = m_listeners.size();
	for (size_t u = 0; u < count; ++u)
	{
		CRY_ASSERT(m_listeners[u]);
		m_listeners[u]->OnVariableUpdated(rVariable, rVariable.GetURL());
	}

	CRY_ASSERT_MESSAGE(
		g_pCIGUICVars->ui_bindings.breakpoint.publish_id == 0 || rVariable.GetID() != g_pCIGUICVars->ui_bindings.breakpoint.publish_id,
		"Debug breakpoint hit for [%d] @ [%s]",
		rVariable.GetID(),
		rVariable.GetURL().c_str());
}

bool CBindingsNodeBase::HasVariableNotifier(const CBindingsURL& rVariable) const
{
	for (const IBindingsListener::SVariableNotifier& notifier : m_variableNotifiers)
	{
		if (notifier.m_url.GetID() == rVariable.GetID())
		{
			return true;
		}
	}
	return false;
}

void CBindingsNodeBase::FlushListeners()
{
	if (m_nullCount != 0)
	{
		m_listeners.erase(std::remove(m_listeners.begin(), m_listeners.end(), nullptr), m_listeners.end());
		m_nullCount = 0;
	}
}
