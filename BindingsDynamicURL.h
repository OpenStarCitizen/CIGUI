#pragma once

#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <utility>
#include <vector>

struct IBindingsVariableService;

enum EBindingsPathMethod
{
	ePM_INVALID = -1,
	ePM_StaticValue = 0,
	ePM_ArrayIndex = 1,
	ePM_Reference = 2
};

class CBindingsDynamicURL
{
public:
	CBindingsDynamicURL() = default;
	CBindingsDynamicURL(const CBindingsURL& rNamespace, const char* variablePath);

	void Initialize(const CBindingsURL& rNamespace, const char* variablePath);
	CBindingsURL ResolvePath(IBindingsVariableService& rService) const;
	bool IsValid() const;

	const CBindingsURL& GetStaticURL() const { return m_staticURL; }
	bool IsDynamic() const { return m_isDynamic; }

private:
	CBindingsURL m_staticURL;
	CBindingsURL m_namespaceURL;
	std::vector<std::pair<CryStringT<char>, EBindingsPathMethod>> m_pathStorage;
	bool m_inheritNamespace = false;
	bool m_isDynamic = false;
};
