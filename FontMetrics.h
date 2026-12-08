#pragma once

#include <CryString/CryString.h>
#include <CrySystem/File/ICryPak.h>
#include <ICIGUI/IFontMetrics.h>
#include <map>
#include <memory>

class CFontMetrics : public IFontMetrics
{
public:
	explicit CFontMetrics(const char* pszFontName)
		: m_sName(pszFontName)
		, m_fCapsHeight(0.0f)
		, m_fBaseline(0.0f)
		, m_fHeight(0.0f)
	{
	}

	virtual ~CFontMetrics() override = default;

	virtual bool Read(ICryPak* pPak, FILE* pFile);
	virtual float GetHeight() const override;
	virtual float GetCapsHeight() const override;
	virtual float GetBaseline() const override;
	virtual float GetLeading() const override;
	virtual float GetUnknownWidth() const override;
	virtual float GetStringWidth(const CryWString& locString, float fTracking) const override;
	virtual const SGlyphMetrics* FindGlyph(wchar_t uChar) const override;

	const CryStringT<char>& GetName() const { return m_sName; }

private:
	CryStringT<char> m_sName;
	float m_fCapsHeight;
	float m_fBaseline;
	float m_fHeight;
	std::unique_ptr<SGlyphMetrics[]> m_pGlyphArray;
	std::map<wchar_t, SGlyphMetrics*> m_GlyphMap;
};

class CFontMetricsProvider : public IFontMetricsProvider
{
public:
	CFontMetricsProvider() = default;
	virtual ~CFontMetricsProvider() override = default;

	virtual bool LoadFont(const char* pszFontname) override;
	virtual const CFontMetrics* FindFont(const char* pszFontName) const override;

private:
	std::map<CryStringT<char>, std::unique_ptr<CFontMetrics>> m_fontMetrics;
};
