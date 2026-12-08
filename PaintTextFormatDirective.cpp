#include "StdAfx.h"
#include "PaintTextFormatDirective.h"

void SPaintTextFormatDirective::PushDirective(const CryStringT<wchar_t>& directives)
{
	PushDirective(directives.c_str());
}

void SPaintTextFormatDirective::PushDirective(const wchar_t* directive)
{
	if (m_openTag.empty())
	{
		m_openTag = cig::FormatString(L"{#%s}", directive);
	}
	else
	{
		const CryStringT<wchar_t> existingDirectives = m_openTag.substr(2, m_openTag.length() - 3);
		m_openTag = cig::FormatString(L"{#%s;%s}", existingDirectives.c_str(), directive);
	}
}
