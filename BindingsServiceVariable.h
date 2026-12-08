#pragma once

#include <Bindings/BindingsVariantBase.h>
#include <CryCore/CryString.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/TimeValue.h>

struct SBindingsServiceVariable : public SBindingsVariantBase
{
	SBindingsServiceVariable() = default;
	SBindingsServiceVariable(const SBindingsServiceVariable& value);
	SBindingsServiceVariable(SBindingsServiceVariable&& value) noexcept;
	virtual ~SBindingsServiceVariable() override = default;

	virtual void SetDirty(bool bResetPreviousValue = false) override;
	virtual void ClearDirty() override;
	virtual void SetServerTimeChanged(const CTimeValue& time) override;
	virtual bool IsDirty() const override;

	SBindingsServiceVariable& operator=(int64 rhs);
	SBindingsServiceVariable& operator=(float rhs);
	SBindingsServiceVariable& operator=(const char* rhs);
	SBindingsServiceVariable& operator=(const CryStringT<char>& rhs);
	SBindingsServiceVariable& operator=(const CLocString& rhs);
	SBindingsServiceVariable& operator=(const SBindingsServiceVariable& rhs);

	bool m_isDirty = false;
	CTimeValue m_serverTimeChanged;
};
