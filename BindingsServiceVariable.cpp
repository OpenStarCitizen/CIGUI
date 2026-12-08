#include "StdAfx.h"
#include "BindingsServiceVariable.h"

#include <Bindings/IBindingsRegistry.h>
#include <cstring>

SBindingsServiceVariable::SBindingsServiceVariable(const SBindingsServiceVariable& value)
	: m_isDirty(false)
	, m_serverTimeChanged(0)
{
	Copy(value);
}

SBindingsServiceVariable::SBindingsServiceVariable(SBindingsServiceVariable&& value) noexcept
	: m_isDirty(false)
	, m_serverTimeChanged(0)
{
	m_type = value.m_type;
	m_transformFlags = value.m_transformFlags;
	if (m_type == eBVT_Localization || m_type == eBVT_String)
	{
		m_variant.i = value.m_variant.i;
		value.m_type = eBVT_None;
	}
	else
	{
		m_variant = value.m_variant;
	}
}

void SBindingsServiceVariable::SetDirty(bool bResetPreviousValue)
{
	m_hasChanged = true;
	if (m_registryPtr != nullptr)
	{
		m_registryPtr->CheckAccess(GetURL());
		if (!m_isDirty || bResetPreviousValue)
		{
			m_isDirty = true;
			m_registryPtr->SetDirty(m_variableURL.GetID());
		}
		m_registryPtr->CheckAccess(GetURL());
	}
	else if (!m_isDirty || bResetPreviousValue)
	{
		m_isDirty = true;
	}
}

void SBindingsServiceVariable::ClearDirty()
{
	OnClearDirty();
	m_isDirty = false;
	m_hasChanged = false;
}

void SBindingsServiceVariable::SetServerTimeChanged(const CTimeValue& time)
{
	m_serverTimeChanged = time;
}

bool SBindingsServiceVariable::IsDirty() const
{
	return m_isDirty;
}

SBindingsServiceVariable& SBindingsServiceVariable::operator=(int64 rhs)
{
	if (m_type != eBVT_Integer)
	{
		Clear();
		m_type = eBVT_Integer;
		m_transformFlags = 2;
		m_variant.i = rhs;
		SetDirty(false);
	}
	else if (m_variant.i != rhs)
	{
		m_variant.i = rhs;
		SetDirty(false);
	}
	return *this;
}

SBindingsServiceVariable& SBindingsServiceVariable::operator=(float rhs)
{
	if (m_type != eBVT_Number)
	{
		Clear();
		m_type = eBVT_Number;
		m_transformFlags = 4;
		m_variant.n = rhs;
		SetDirty(false);
	}
	else if (m_variant.n != rhs)
	{
		m_variant.n = rhs;
		SetDirty(false);
	}
	return *this;
}

SBindingsServiceVariable& SBindingsServiceVariable::operator=(const char* rhs)
{
	const char* pStr = (rhs != nullptr) ? rhs : "";
	if (m_type == eBVT_String)
	{
		if (strcmp(m_variant.s->c_str(), pStr) != 0)
		{
			*m_variant.s = pStr;
			SetDirty(false);
		}
	}
	else
	{
		Clear();
		m_type = eBVT_String;
		m_transformFlags = 8;
		m_variant.s = new CryStringT<char>(pStr);
		SetDirty(false);
	}
	return *this;
}

SBindingsServiceVariable& SBindingsServiceVariable::operator=(const CryStringT<char>& rhs)
{
	const char* pStr = (rhs.c_str() != nullptr) ? rhs.c_str() : "";
	if (m_type == eBVT_String)
	{
		if (strcmp(m_variant.s->c_str(), pStr) != 0)
		{
			*m_variant.s = pStr;
			SetDirty(false);
		}
	}
	else
	{
		Clear();
		m_type = eBVT_String;
		m_transformFlags = 8;
		m_variant.s = new CryStringT<char>(pStr);
		SetDirty(false);
	}
	return *this;
}

SBindingsServiceVariable& SBindingsServiceVariable::operator=(const CLocString& rhs)
{
	if (m_type != eBVT_Localization)
	{
		Clear();
		m_type = eBVT_Localization;
		m_transformFlags = 16;
		m_variant.l = new CLocString(rhs);
		SetDirty(false);
	}
	else if (*m_variant.l != rhs)
	{
		*m_variant.l = rhs;
		SetDirty(false);
	}
	return *this;
}

SBindingsServiceVariable& SBindingsServiceVariable::operator=(const SBindingsServiceVariable& rhs)
{
	if (Copy(rhs))
	{
		SetDirty(false);
	}
	return *this;
}
