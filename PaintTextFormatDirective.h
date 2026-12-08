#pragma once

#include <CryCore/Containers/CryArray.h>
#include <CryCore/CryString.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <memory>

struct SPaintTextFormatDirective
{
	CryStringT<wchar_t> m_openTag;
	uint32 m_sectionStart = 0;
	uint32 m_sectionEnd = 0;

	static const wchar_t* GetCloseTag()
	{
		return L"{#}";
	}

	void PushDirective(const CryStringT<wchar_t>& directives);
	void PushDirective(const wchar_t* directive);
};

using SPaintTextFormatDirectivePtr = std::unique_ptr<SPaintTextFormatDirective>;
