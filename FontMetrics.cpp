#include "StdAfx.h"
#include "FontMetrics.h"

#include <CrySystem/ISystem.h>

bool CFontMetricsProvider::LoadFont(const char* pszFontname)
{
	if (pszFontname == nullptr || *pszFontname == '\0')
	{
		return false;
	}

	ICryPak* pCryPak = gEnv->pCryPak;
	if (pCryPak == nullptr)
	{
		return false;
	}

	FILE* pFile = pCryPak->FOpen(pszFontname, "rb");
	if (pFile == nullptr)
	{
		return false;
	}

	bool loaded = false;
	if (pCryPak->FGetSize(pFile) != 0)
	{
		std::unique_ptr<CFontMetrics> pMetrics = std::make_unique<CFontMetrics>(pszFontname);
		if (pMetrics->Read(pCryPak, pFile))
		{
			m_fontMetrics.emplace(CryStringT<char>(pszFontname), std::move(pMetrics));
			loaded = true;
		}
	}

	pCryPak->FClose(pFile);
	return loaded;
}

const CFontMetrics* CFontMetricsProvider::FindFont(const char* pszFontName) const
{
	const CryStringT<char> fontName(pszFontName);
	const std::map<CryStringT<char>, std::unique_ptr<CFontMetrics>>::const_iterator it = m_fontMetrics.find(fontName);
	if (it == m_fontMetrics.end())
	{
		return nullptr;
	}
	return it->second.get();
}

float CFontMetrics::GetHeight() const
{
	return m_fHeight;
}

float CFontMetrics::GetCapsHeight() const
{
	return m_fCapsHeight;
}

float CFontMetrics::GetBaseline() const
{
	return m_fBaseline;
}

float CFontMetrics::GetLeading() const
{
	return 0.7f;
}

float CFontMetrics::GetUnknownWidth() const
{
	return 0.5f;
}

float CFontMetrics::GetStringWidth(const CryWString& locString, float fTracking) const
{
	float width = 0.0f;
	const wchar_t* pStr = locString.c_str();
	const wchar_t* pEnd = pStr + locString.length();
	for (const wchar_t* pChar = pStr; pChar != pEnd; ++pChar)
	{
		const SGlyphMetrics* pGlyph = FindGlyph(*pChar);
		if (pGlyph != nullptr)
		{
			width += pGlyph->m_fAdvance + fTracking;
		}
		else
		{
			width += GetUnknownWidth();
		}
	}
	return width;
}

const SGlyphMetrics* CFontMetrics::FindGlyph(wchar_t uChar) const
{
	const std::map<wchar_t, SGlyphMetrics*>::const_iterator it = m_GlyphMap.find(uChar);
	if (it == m_GlyphMap.end())
	{
		return nullptr;
	}
	return it->second;
}

bool CFontMetrics::Read(ICryPak* pPak, FILE* pFile)
{
	struct
	{
		uint32 m_uVersion;
		uint32 m_uGlyphCount;
		float m_fHeight;
		float m_fCaps;
		float m_fBaseline;
	} _header;

	pPak->FReadRaw(&_header, sizeof(_header), 1, pFile);
	if (_header.m_uVersion != 2)
	{
		return false;
	}

	m_pGlyphArray = std::make_unique<SGlyphMetrics[]>(_header.m_uGlyphCount);
	pPak->FReadRaw(m_pGlyphArray.get(), sizeof(SGlyphMetrics), _header.m_uGlyphCount, pFile);

	for (uint32 i = 0; i < _header.m_uGlyphCount; ++i)
	{
		SGlyphMetrics* pGlyph = &m_pGlyphArray[i];
		m_GlyphMap.emplace(pGlyph->m_uChar, pGlyph);
	}

	m_fHeight = _header.m_fHeight;
	m_fBaseline = _header.m_fBaseline;
	m_fCapsHeight = _header.m_fCaps;

	return true;
}
