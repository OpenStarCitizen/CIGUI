#include "StdAfx.h"
#include "BindingsDynamicURL.h"

#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <cstring>

static std::pair<CryStringT<char>, EBindingsPathMethod> Bindings_ParseArrayIndex(const char*& pPath, bool& rContainsDynamicPath)
{
	std::pair<CryStringT<char>, EBindingsPathMethod> result(CryStringT<char>(), ePM_INVALID);
	CryStackStringT<char, 512> cachedString;
	bool isStaticIndex = true;

	++pPath;
	while (*pPath != ']' && *pPath != '\0')
	{
		if (*pPath != ' ')
		{
			if (*pPath < '0' || *pPath > '9')
			{
				isStaticIndex = false;
				rContainsDynamicPath = true;
			}
			cachedString.append(pPath, 1);
		}
		++pPath;
	}

	if (*pPath != '\0')
	{
		if (isStaticIndex)
		{
			while (cachedString.length() != 4)
			{
				if (cachedString.length() < 4)
				{
					cachedString.insert(0, 1, '0');
				}
				else
				{
					cachedString.erase(0, 1);
				}
			}
			cachedString.insert(0, 1, '[');
			cachedString.append("]", 1);
		}
		result.first = cachedString.c_str();
		result.second = isStaticIndex ? ePM_StaticValue : ePM_ArrayIndex;
	}

	return result;
}

CBindingsDynamicURL::CBindingsDynamicURL(const CBindingsURL& rNamespace, const char* variablePath)
{
	Initialize(rNamespace, variablePath);
}

void CBindingsDynamicURL::Initialize(const CBindingsURL& rNamespace, const char* variablePath)
{
	m_inheritNamespace = (variablePath != nullptr && *variablePath != CBindingsURL::GetPathDelineatorChar());
	m_namespaceURL = rNamespace;
	m_isDynamic = false;

	if (variablePath != nullptr && *variablePath != '\0')
	{
		if (strrchr(variablePath, '[') == nullptr && strrchr(variablePath, '~') == nullptr)
		{
			if (*variablePath == CBindingsURL::GetPathDelineatorChar())
			{
				m_staticURL = CBindingsURL(variablePath + 1);
			}
			else
			{
				m_staticURL = CBindingsURL(rNamespace, variablePath);
			}
			return;
		}

		CryStackStringT<char, 512> cachedString;
		bool containsDynamicPath = false;
		m_pathStorage.reserve(8);

		for (const char* pathIt = variablePath; *pathIt != '\0'; ++pathIt)
		{
			if (*pathIt == CBindingsURL::GetPathDelineatorChar())
			{
				if (!cachedString.empty())
				{
					m_pathStorage.emplace_back(cachedString.c_str(), ePM_StaticValue);
					cachedString.clear();
				}
			}
			else if (*pathIt == '[')
			{
				const std::pair<CryStringT<char>, EBindingsPathMethod> result = Bindings_ParseArrayIndex(pathIt, containsDynamicPath);
				if (result.second == ePM_INVALID)
				{
					CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[Bindings] Failed to parse the array index of dynamic URL: %s", variablePath);
					return;
				}
				m_pathStorage.push_back(result);
				cachedString.clear();
			}
			else if (*pathIt == '~')
			{
				cachedString.clear();
				++pathIt;
				while (*pathIt != '~')
				{
					if (*pathIt != ' ')
					{
						if (*pathIt == '\0')
						{
							CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[Bindings] Failed to parse the reference of dynamic URL: %s", variablePath);
							return;
						}
						cachedString += *pathIt;
					}
					++pathIt;
				}
				if (cachedString.empty())
				{
					return;
				}
				m_pathStorage.emplace_back(cachedString.c_str(), ePM_Reference);
				containsDynamicPath = true;
				cachedString.clear();
			}
			else if (*pathIt != ' ')
			{
				cachedString.append(pathIt, 1);
			}
		}

		if (!cachedString.empty())
		{
			m_pathStorage.emplace_back(cachedString.c_str(), ePM_StaticValue);
		}

		if (m_inheritNamespace)
		{
			m_staticURL = m_namespaceURL;
		}

		for (const std::pair<CryStringT<char>, EBindingsPathMethod>& segment : m_pathStorage)
		{
			if (segment.second == ePM_ArrayIndex)
			{
				const CBindingsURL indexURL = (segment.first[0] == CBindingsURL::GetPathDelineatorChar())
					? CBindingsURL(segment.first.c_str() + 1)
					: CBindingsURL(m_namespaceURL, segment.first.c_str());

				CryStackStringT<char, 512> indexPath;
				indexPath.Format("[%s]", indexURL.c_str());
				m_staticURL = CBindingsURL(m_staticURL, indexPath.c_str());
			}
			else if (segment.second == ePM_Reference)
			{
				CryStackStringT<char, 512> refPath("~");
				refPath.append(segment.first.c_str(), segment.first.length());
				refPath += '~';
				m_staticURL = CBindingsURL(m_staticURL, refPath.c_str());
			}
			else
			{
				m_staticURL = CBindingsURL(m_staticURL, segment.first.c_str());
			}
		}

		m_isDynamic = !m_pathStorage.empty() && containsDynamicPath;
		return;
	}

	if (m_inheritNamespace)
	{
		m_staticURL = m_namespaceURL;
	}
}

CBindingsURL CBindingsDynamicURL::ResolvePath(IBindingsVariableService& rService) const
{
	CBindingsURL urlResolvedURL = m_inheritNamespace ? m_namespaceURL : CBindingsURL();

	for (const std::pair<CryStringT<char>, EBindingsPathMethod>& segment : m_pathStorage)
	{
		if (segment.second == ePM_StaticValue)
		{
			urlResolvedURL = CBindingsURL(urlResolvedURL, segment.first.c_str());
		}
		else if (segment.second == ePM_ArrayIndex)
		{
			const CBindingsURL indexPath = (segment.first[0] == CBindingsURL::GetPathDelineatorChar())
				? CBindingsURL(segment.first.c_str() + 1)
				: CBindingsURL(m_namespaceURL, segment.first.c_str());

			const IBindingsVariable* pVar = rService.FindVariable(indexPath);
			if (pVar == nullptr)
			{
				return CBindingsURL();
			}

			const int64 indexVal = pVar->AsInteger();
			if (indexVal < 0)
			{
				return CBindingsURL();
			}

			CryStackStringT<char, 512> tmp;
			tmp.Format("[%04llu]", static_cast<uint64>(indexVal));
			urlResolvedURL = CBindingsURL(urlResolvedURL, tmp.c_str());
		}
		else if (segment.second == ePM_Reference)
		{
			const CBindingsURL keyPath = (segment.first[0] == CBindingsURL::GetPathDelineatorChar())
				? CBindingsURL(segment.first.c_str() + 1)
				: CBindingsURL(m_namespaceURL, segment.first.c_str());

			const IBindingsVariable* pVar = rService.FindVariable(keyPath);
			if (pVar == nullptr)
			{
				return CBindingsURL();
			}

			const CryStringT<char>& refStr = pVar->AsString();
			if (refStr[0] == CBindingsURL::GetPathDelineatorChar())
			{
				urlResolvedURL = CBindingsURL(refStr.c_str() + 1);
			}
			else
			{
				urlResolvedURL = CBindingsURL(urlResolvedURL, refStr.c_str());
			}
		}
	}

	return urlResolvedURL;
}

bool CBindingsDynamicURL::IsValid() const
{
	return m_staticURL.IsValid();
}
