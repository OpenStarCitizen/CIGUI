#include "StdAfx.h"
#include "Defs/BindingsOperationsTypeBases_def.inl"
#include "BindingsHelpers.h"
#include "BindingsOperationsNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsEnums.h>
#include <Bindings/BindingsVariant.h>
#include <Bindings/IBindingsNode.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <ctime>
#include <limits>
#include <random>
#include <vector>

struct SDCTag;

struct SBindingsOperation_IntegerLocalizedPairDef : public IDataCoreStructure
{
	virtual ~SBindingsOperation_IntegerLocalizedPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerLocalizedPair";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		CStringHash result;
		result.m_hash = 0;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual void PostLoad() override
	{
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_IntegerLocalizedPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int64>("first", offsetof(SBindingsOperation_IntegerLocalizedPairDef, m_first)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("second", offsetof(SBindingsOperation_IntegerLocalizedPairDef, m_second)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("secondOverride", offsetof(SBindingsOperation_IntegerLocalizedPairDef, m_secondOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperation_IntegerLocalizedPairDef));
	}

	int64 m_first = 0;
	CLocIdentifier m_second;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_secondOverride;
};

struct SBindingsOperation_StringLocalizedPairDef : public IDataCoreStructure
{
	virtual ~SBindingsOperation_StringLocalizedPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StringLocalizedPair";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		CStringHash result;
		result.m_hash = 0;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual void PostLoad() override
	{
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_StringLocalizedPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("first", offsetof(SBindingsOperation_StringLocalizedPairDef, m_first)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("second", offsetof(SBindingsOperation_StringLocalizedPairDef, m_second)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("secondOverride", offsetof(SBindingsOperation_StringLocalizedPairDef, m_secondOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperation_StringLocalizedPairDef));
	}

	DCString m_first;
	CLocIdentifier m_second;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_secondOverride;
};

struct SBindingsOperations_TagLocalizedPairDef : public IDataCoreStructure
{
	virtual ~SBindingsOperations_TagLocalizedPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TagLocalizedPair";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		CStringHash result;
		result.m_hash = 0;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual void PostLoad() override
	{
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_TagLocalizedPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("first", offsetof(SBindingsOperations_TagLocalizedPairDef, m_first)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("second", offsetof(SBindingsOperations_TagLocalizedPairDef, m_second)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("secondOverride", offsetof(SBindingsOperations_TagLocalizedPairDef, m_secondOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_TagLocalizedPairDef));
	}

	DataCoreRecordRef<SDCTag> m_first;
	CLocIdentifier m_second;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_secondOverride;
};

struct SBindingsOperations_LocalizationFromNumberDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationFromNumberDef()
		: m_locPostfix(EMPTY)
		, m_locPrefix(EMPTY)
	{
		m_createdAtRuntime = false;
	}

	SBindingsOperations_LocalizationFromNumberDef(
		uint8 numDecimalPlaces,
		uint8 numLeadingZeros,
		bool withSeparators,
		bool withTrailingZeros,
		const CLocString& prefix,
		const CLocString& postfix)
		: m_numDecimalPlaces(numDecimalPlaces)
		, m_numLeadingZeros(numLeadingZeros)
		, m_withSeparators(withSeparators)
		, m_withTrailingZeros(withTrailingZeros)
		, m_locPostfix(postfix)
		, m_locPrefix(prefix)
	{
		m_createdAtRuntime = true;
		m_opTargets.push_back(m_input.Get());
	}

	virtual ~SBindingsOperations_LocalizationFromNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedFromNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CryStringT<wchar_t> temp;
		Bindings_ConvertNumberToString(args[0].AsNumber(), temp, m_withSeparators, m_numDecimalPlaces, m_withTrailingZeros, m_numLeadingZeros, false);

		CLocString result(m_locPrefix);
		result += CLocTranslated(temp);
		result += m_locPostfix;
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromNumberDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			SDataCoreFieldDesc::Create<uint8>("nPlaces", offsetof(SBindingsOperations_LocalizationFromNumberDef, m_numDecimalPlaces)),
			SDataCoreFieldDesc::Create<uint8>("nZeros", offsetof(SBindingsOperations_LocalizationFromNumberDef, m_numLeadingZeros)),
			SDataCoreFieldDesc::Create<bool>("withSeparators", offsetof(SBindingsOperations_LocalizationFromNumberDef, m_withSeparators)),
			SDataCoreFieldDesc::Create<bool>("trailingZeros", offsetof(SBindingsOperations_LocalizationFromNumberDef, m_withTrailingZeros)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromNumberDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 5u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromNumberDef));
	}

	uint8 m_numDecimalPlaces = 0;
	uint8 m_numLeadingZeros = 0;
	bool m_withSeparators = false;
	bool m_withTrailingZeros = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	CLocString m_locPostfix;
	CLocString m_locPrefix;
};

struct SBindingsOperations_LocalizationSIUnitFromNumberDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eNumDecimalPlaces = 1,
		eUnitSuffixIndex = 2
	};

	SBindingsOperations_LocalizationSIUnitFromNumberDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationSIUnitFromNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedSIUnitFromNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_numDecimalPlacesBinding.Get());
		m_opTargets.push_back(m_unitSuffixBinding.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(0.0f),
			SBindingsVariantBase(static_cast<int64>(m_numDecimalPlaces)),
			SBindingsVariantBase(static_cast<int64>(m_unitSuffix))
		};
		for (size_t i = 0; i < m_values.size(); ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < 3)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CryStringT<wchar_t> temp;
		float value = args[0].AsNumber();
		double log10Val = 0.0;
		if (m_forcedSIPrefix <= 0)
		{
			if (value != 0.0f)
			{
				log10Val = static_cast<double>(std::log10f(std::fabs(value)));
			}
		}
		else
		{
			log10Val = (static_cast<double>(m_forcedSIPrefix) - 9.0) * 3.0;
		}

		int prefixIndex = static_cast<int>(std::floor(log10Val / 3.0));
		if (prefixIndex > 5)
		{
			prefixIndex = 5;
			value /= 9460730472580800.0f;
		}
		else if (prefixIndex < -8)
		{
			prefixIndex = -8;
			value = static_cast<float>(static_cast<double>(value) / std::pow(10.0, static_cast<double>(3 * prefixIndex)));
		}
		else if (prefixIndex < 4)
		{
			value = static_cast<float>(static_cast<double>(value) / std::pow(10.0, static_cast<double>(3 * prefixIndex)));
		}
		else if (prefixIndex == 4)
		{
			value /= 149597870700.0f;
		}
		else
		{
			value /= 9460730472580800.0f;
		}

		const uint8 numPlaces = static_cast<uint8>(args[eNumDecimalPlaces].AsInteger());
		Bindings_ConvertNumberToString(value, temp, m_withSeparators, numPlaces, true, 0, false);

		const wchar_t* prefixSuffix = L"";
		switch (prefixIndex)
		{
		case -8:
			prefixSuffix = L"y";
			break;
		case -7:
			prefixSuffix = L"z";
			break;
		case -6:
			prefixSuffix = L"a";
			break;
		case -5:
			prefixSuffix = L"f";
			break;
		case -4:
			prefixSuffix = L"p";
			break;
		case -3:
			prefixSuffix = L"n";
			break;
		case -2:
			prefixSuffix = L"mc";
			break;
		case -1:
			prefixSuffix = L"m";
			break;
		case 0:
			break;
		case 1:
			prefixSuffix = L"k";
			break;
		case 2:
			prefixSuffix = L"M";
			break;
		case 3:
			prefixSuffix = L"G";
			break;
		case 4:
			prefixSuffix = L"AU";
			break;
		case 5:
			prefixSuffix = L"ly";
			break;
		default:
			CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] : SBindingsOperations_LocalizationSIUnitFromNumberDef - Invalid SIPrefix (10^%i)", prefixIndex * 3);
			break;
		}
		temp += prefixSuffix;

		const uint32 unitSuffix = static_cast<uint32>(args[eUnitSuffixIndex].AsInteger());
		if (unitSuffix != 0 && unitSuffix <= 10)
		{
			if (prefixIndex < 4)
			{
				const char* unitName = nullptr;
				switch (unitSuffix)
				{
				case 1:
					unitName = "Acceleration";
					break;
				case 2:
					unitName = "Area";
					break;
				case 3:
					unitName = "Distance";
					break;
				case 4:
					unitName = "Force";
					break;
				case 5:
					unitName = "Percent";
					break;
				case 6:
					unitName = "Power";
					break;
				case 7:
					unitName = "Speed";
					break;
				case 8:
					unitName = "Temperature";
					break;
				case 9:
					unitName = "Volume";
					break;
				case 10:
					unitName = "Weight";
					break;
				default:
					break;
				}
				CryStackStringT<char, 512> unitSuffixString;
				unitSuffixString.Format("@text_ui_SIUnit_%s", unitName);
				const char* pLocLabel = "@LOC_BADSTRING";
				if (unitSuffixString.c_str() != nullptr)
				{
					pLocLabel = (*unitSuffixString.c_str() == '@') ? unitSuffixString.c_str() : "@LOC_BADTOKEN";
				}
				const CLocIdentifierRef locIdRef(pLocLabel);
				temp += CLocString(locIdRef).c_str();
			}
			if (prefixIndex > 3 && unitSuffix == 7)
			{
				CryStackStringT<char, 512> perSecondString("@text_ui_units_persecond");
				const char* pLocLabel = "@LOC_BADSTRING";
				if (perSecondString.c_str() != nullptr)
				{
					pLocLabel = (*perSecondString.c_str() == '@') ? perSecondString.c_str() : "@LOC_BADTOKEN";
				}
				const CLocIdentifierRef locIdRef(pLocLabel);
				temp += CLocString(locIdRef).c_str();
			}
		}

		output = CLocString(CLocTranslated(temp));
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationSIUnitFromNumberDef> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			SDataCoreFieldDesc::Create<uint8>("nPlaces", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_numDecimalPlaces)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("nPlacesBinding", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_numDecimalPlacesBinding)),
			SDataCoreFieldDesc::Create<bool>("withSeparators", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_withSeparators)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_SIUnit::Enum>("unitSuffix", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_unitSuffix)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("unitSuffixBinding", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_unitSuffixBinding)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_SIPrefix::Enum>("forcedSIPrefix", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_forcedSIPrefix)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationSIUnitFromNumberDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 7u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationSIUnitFromNumberDef));
	}

	uint8 m_numDecimalPlaces = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_numDecimalPlacesBinding;
	bool m_withSeparators = false;
	EBuildingBlocks_SIUnit::Enum m_unitSuffix = static_cast<EBuildingBlocks_SIUnit::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_unitSuffixBinding;
	EBuildingBlocks_SIPrefix::Enum m_forcedSIPrefix = static_cast<EBuildingBlocks_SIPrefix::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_LocalizationCurrencyFromNumberDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationCurrencyFromNumberDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationCurrencyFromNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedCurrencyFromNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const char* currencyLabel = "@text_ui_currency_UEC";
		switch (m_currencyType)
		{
		case EBindingsCurrencyType::CURRENCY_REC:
			currencyLabel = "@text_ui_currency_REC";
			break;
		case EBindingsCurrencyType::CURRENCY_AUEC:
			currencyLabel = "@text_ui_currency_AUEC";
			break;
		case EBindingsCurrencyType::CURRENCY_MER:
			currencyLabel = "@text_ui_currency_MER";
			break;
		default:
			currencyLabel = "@text_ui_currency_UEC";
			break;
		}

		const CLocIdentifierRef currencyLocIdentifier(currencyLabel);
		CryStringT<wchar_t> outputStr(CLocString(currencyLocIdentifier).c_str());

		float value = args[0].AsNumber();
		int decimalPlaces = static_cast<int>(std::min<uint8>(m_numDecimalPlaces, 8));

		if (m_showFullValue)
		{
			CryStringT<wchar_t> temp;
			if (m_numSignificantFigures != 0)
			{
				const double log10Val = (value > 0.0f) ? static_cast<double>(std::log10f(value)) : 0.0;
				const int sigPlaces = static_cast<int>(std::floorf(static_cast<float>(static_cast<double>(m_numSignificantFigures) - log10Val)));
				if (decimalPlaces >= sigPlaces)
				{
					decimalPlaces = sigPlaces;
				}
				if (decimalPlaces < 0)
				{
					const int scale = static_cast<int>(std::pow(10.0, static_cast<double>(-decimalPlaces)));
					const float scaleF = static_cast<float>(scale);
					value = std::floorf(value / scaleF) * scaleF;
					decimalPlaces = 0;
				}
			}
			Bindings_ConvertNumberToString(value, temp, m_withSeparators, static_cast<uint8>(decimalPlaces), false, 0, false);
			outputStr += temp;
		}
		else
		{
			const double log10Val = (value > 0.0f) ? static_cast<double>(std::log10f(value)) : 0.0;
			int siGroup = static_cast<int>(std::floor(log10Val / 3.0));
			if (siGroup > 4)
			{
				siGroup = 4;
			}
			if (siGroup < 0)
			{
				siGroup = 0;
			}
			const int exponent = 3 * siGroup;
			value = static_cast<float>(static_cast<double>(value) / std::pow(10.0, static_cast<double>(exponent)));

			CryStringT<wchar_t> temp;
			if (m_numSignificantFigures != 0)
			{
				const int sigPlaces = static_cast<int>(std::floorf(static_cast<float>(static_cast<double>(m_numSignificantFigures) - (log10Val - static_cast<double>(exponent)))));
				if (siGroup <= 0)
				{
					if (decimalPlaces >= sigPlaces)
					{
						decimalPlaces = sigPlaces;
					}
				}
				else
				{
					decimalPlaces = sigPlaces;
				}

				if (decimalPlaces > 8)
				{
					decimalPlaces = 8;
				}
				else if (decimalPlaces < 0)
				{
					const int scale = static_cast<int>(std::pow(10.0, static_cast<double>(-decimalPlaces)));
					const float scaleF = static_cast<float>(scale);
					value = std::floorf(value / scaleF) * scaleF;
					decimalPlaces = 0;
				}
			}
			Bindings_ConvertNumberToString(value, temp, m_withSeparators, static_cast<uint8>(decimalPlaces), false, 0, false);
			outputStr += temp;

			const wchar_t* suffix = L"";
			switch (siGroup)
			{
			case 0:
				break;
			case 1:
				suffix = L"k";
				break;
			case 2:
				suffix = L"M";
				break;
			case 3:
				suffix = L"B";
				break;
			case 4:
				suffix = L"T";
				break;
			default:
				CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] : SBindingsOperations_LocalizationSIUnitFromNumberDef - Invalid SIPrefix (10^%i)", exponent);
				break;
			}
			outputStr += suffix;
		}

		output = CLocString(CLocTranslated(outputStr));
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationCurrencyFromNumberDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<uint8>("numSignificantFigures", offsetof(SBindingsOperations_LocalizationCurrencyFromNumberDef, m_numSignificantFigures)),
			SDataCoreFieldDesc::Create<uint8>("nPlaces", offsetof(SBindingsOperations_LocalizationCurrencyFromNumberDef, m_numDecimalPlaces)),
			SDataCoreFieldDesc::Create<bool>("withSeparators", offsetof(SBindingsOperations_LocalizationCurrencyFromNumberDef, m_withSeparators)),
			SDataCoreFieldDesc::Create<EBindingsCurrencyType::Enum>("currencyType", offsetof(SBindingsOperations_LocalizationCurrencyFromNumberDef, m_currencyType)),
			SDataCoreFieldDesc::Create<bool>("showFullValue", offsetof(SBindingsOperations_LocalizationCurrencyFromNumberDef, m_showFullValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationCurrencyFromNumberDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationCurrencyFromNumberDef));
	}

	uint8 m_numSignificantFigures = 0;
	uint8 m_numDecimalPlaces = 0;
	bool m_withSeparators = false;
	EBindingsCurrencyType::Enum m_currencyType = static_cast<EBindingsCurrencyType::Enum>(0);
	bool m_showFullValue = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_LocalizationTimeFormatDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationTimeFormatDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationTimeFormatDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizationTimeFormat";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		int years = 0;
		int months = 0;
		int weeks = 0;
		int days = 0;
		int hours = 0;
		int minutes = 0;
		int seconds = 0;

		int* pMinutes = (m_minutes || m_timeOfDay) ? &minutes : nullptr;
		int* pHours = (m_hours || m_timeOfDay) ? &hours : nullptr;
		int* pDays = (m_days || m_timeOfDay) ? &days : nullptr;
		int* pWeeks = (m_weeks || m_timeOfDay) ? &weeks : nullptr;
		int* pMonths = (m_months || m_timeOfDay) ? &months : nullptr;
		int* pYears = (m_years || m_timeOfDay) ? &years : nullptr;

		Bindings_ExpandTimeSeconds(args[0].AsNumber(), pYears, pMonths, pWeeks, pDays, pHours, pMinutes, &seconds);

		CLocString locString;
		const CLocString locSeparator(m_useClockFormatting ? CLocTranslated(":") : CLocTranslated(" "));
		bool hasWritten = false;
		int remainingFigures = (m_significantFigures > 0) ? m_significantFigures : 10;

		if (m_years)
		{
			if (years > 0 && !m_timeOfDay)
			{
				hasWritten = true;
				if (m_useClockFormatting)
				{
					locString += CLocString::CreateFormatted(L"%.2d", years);
				}
				else
				{
					locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Years")).c_str(), years);
				}
				--remainingFigures;
			}
			if (remainingFigures <= 0)
			{
				output = locString;
				return;
			}
		}

		if (m_months && (months > 0 || hasWritten) && !m_timeOfDay)
		{
			if (hasWritten)
			{
				locString += locSeparator;
			}
			if (m_useClockFormatting)
			{
				locString += CLocString::CreateFormatted(L"%.2d", months);
			}
			else
			{
				locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Months")).c_str(), months);
			}
			--remainingFigures;
			hasWritten = true;
			if (remainingFigures <= 0)
			{
				output = locString;
				return;
			}
		}

		if (m_weeks && (weeks > 0 || hasWritten) && !m_timeOfDay)
		{
			if (hasWritten)
			{
				locString += locSeparator;
			}
			if (m_useClockFormatting)
			{
				locString += CLocString::CreateFormatted(L"%.2d", weeks);
			}
			else
			{
				locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Weeks")).c_str(), weeks);
			}
			--remainingFigures;
			hasWritten = true;
			if (remainingFigures <= 0)
			{
				output = locString;
				return;
			}
		}

		if (m_days && (days > 0 || hasWritten) && !m_timeOfDay)
		{
			if (hasWritten)
			{
				locString += locSeparator;
			}
			if (m_useClockFormatting)
			{
				locString += CLocString::CreateFormatted(L"%.2d", days);
			}
			else
			{
				locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Days")).c_str(), days);
			}
			--remainingFigures;
			hasWritten = true;
			if (remainingFigures <= 0)
			{
				output = locString;
				return;
			}
		}

		if (m_hours)
		{
			if (hasWritten || (!m_hideLeadingZeros && remainingFigures > 2) || hours > 0)
			{
				if (hasWritten)
				{
					locString += locSeparator;
				}
				if (m_useClockFormatting)
				{
					locString += CLocString::CreateFormatted(L"%.2d", hours);
				}
				else
				{
					locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Hours")).c_str(), hours);
				}
				--remainingFigures;
				hasWritten = true;
				if (remainingFigures <= 0)
				{
					output = locString;
					return;
				}
			}
		}

		if (m_minutes)
		{
			if (hasWritten || ((!m_hideLeadingZeros || minutes > 0) && remainingFigures > 1))
			{
				if (hasWritten)
				{
					locString += locSeparator;
				}
				if (m_useClockFormatting)
				{
					locString += CLocString::CreateFormatted(L"%.2d", minutes);
				}
				else
				{
					locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Minutes")).c_str(), minutes);
				}
				hasWritten = true;
				--remainingFigures;
				if (remainingFigures <= 0)
				{
					output = locString;
					return;
				}
			}
		}

		if (m_seconds && (hasWritten || !m_hideLeadingZeros || seconds > 0))
		{
			if (hasWritten)
			{
				locString += locSeparator;
			}
			if (m_useClockFormatting)
			{
				locString += CLocString::CreateFormatted(L"%.2d", seconds);
			}
			else
			{
				locString += CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Seconds")).c_str(), seconds);
			}
		}

		output = locString;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationTimeFormatDef> creator;
		static SDataCoreFieldDesc defs[13] =
		{
			SDataCoreFieldDesc::Create<int>("significantFigures", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_significantFigures)),
			SDataCoreFieldDesc::Create<bool>("useClockFormatting", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_useClockFormatting)),
			SDataCoreFieldDesc::Create<bool>("hideLeadingZeros", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_hideLeadingZeros)),
			SDataCoreFieldDesc::Create<bool>("timeOfDay", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_timeOfDay)),
			SDataCoreFieldDesc::Create<bool>("years", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_years)),
			SDataCoreFieldDesc::Create<bool>("months", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_months)),
			SDataCoreFieldDesc::Create<bool>("weeks", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_weeks)),
			SDataCoreFieldDesc::Create<bool>("days", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_days)),
			SDataCoreFieldDesc::Create<bool>("hours", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_hours)),
			SDataCoreFieldDesc::Create<bool>("minutes", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_minutes)),
			SDataCoreFieldDesc::Create<bool>("seconds", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_seconds)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationTimeFormatDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 12u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationTimeFormatDef));
	}

	int m_significantFigures = 0;
	bool m_useClockFormatting = false;
	bool m_hideLeadingZeros = false;
	bool m_timeOfDay = false;
	bool m_years = false;
	bool m_months = false;
	bool m_weeks = false;
	bool m_days = false;
	bool m_hours = false;
	bool m_minutes = false;
	bool m_seconds = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_LocalizationTimeFormatDurationDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationTimeFormatDurationDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationTimeFormatDurationDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_LocalizationTimeFormatDuration";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const float flooredSeconds = std::floorf(args[0].AsNumber());
		const float clampedSeconds = std::clamp(flooredSeconds, -2147483648.0f, 2147483648.0f);
		const int totalSeconds = static_cast<int>(clampedSeconds);

		int days = 0;
		int hours = 0;
		int minutes = 0;
		int seconds = 0;
		Bindings_ExpandTimeSeconds(totalSeconds, nullptr, nullptr, nullptr, &days, &hours, &minutes, &seconds);

		CLocString locString;
		if (m_useClockFormatting)
		{
			if (m_significantFigures == 1)
			{
				locString = CLocString::CreateFormatted(L"%02d", seconds);
			}
			else if (m_significantFigures == 2)
			{
				locString = CLocString::CreateFormatted(L"%02d:%02d", minutes, seconds);
			}
			else if (m_significantFigures == 3)
			{
				locString = CLocString::CreateFormatted(L"%02d:%02d:%02d", hours, minutes, seconds);
			}
			else if (m_significantFigures == 4 || days > 0)
			{
				locString = CLocString::CreateFormatted(L"%02d:%02d:%02d:%02d", days, hours, minutes, seconds);
			}
			else if (hours > 0)
			{
				locString = CLocString::CreateFormatted(L"%02d:%02d:%02d", hours, minutes, seconds);
			}
			else if (minutes > 0)
			{
				locString = CLocString::CreateFormatted(L"%02d:%02d", minutes, seconds);
			}
			else
			{
				locString = CLocString::CreateFormatted(L"%02d", seconds);
			}
		}
		else
		{
			if (days > 0)
			{
				if (m_significantFigures == 1)
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Days")).c_str(), days);
				}
				else if (m_significantFigures == 2)
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@shop_ui_days_hours_left")).c_str(), days, hours);
				}
				else if (m_significantFigures == 3)
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_DaysHoursMinutes")).c_str(), days, hours, minutes);
				}
				else
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_DaysHoursMinutesSeconds")).c_str(), days, hours, minutes, seconds);
				}
			}
			else if (hours > 0)
			{
				if (m_significantFigures == 1)
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Hours")).c_str(), hours);
				}
				else if (m_significantFigures == 2)
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@shop_ui_hours_minutes_left")).c_str(), hours, minutes);
				}
				else
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_HoursMinutesSeconds")).c_str(), hours, minutes, seconds);
				}
			}
			else if (minutes > 0)
			{
				if (m_significantFigures == 1)
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Minutes")).c_str(), minutes);
				}
				else
				{
					locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_MinutesSeconds")).c_str(), minutes, seconds);
				}
			}
			else
			{
				locString = CLocString::CreateFormatted(CLocString(CLocIdentifierRef("@ui_Seconds")).c_str(), seconds);
			}
		}

		output = locString;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationTimeFormatDurationDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int>("significantFigures", offsetof(SBindingsOperations_LocalizationTimeFormatDurationDef, m_significantFigures)),
			SDataCoreFieldDesc::Create<bool>("useClockFormatting", offsetof(SBindingsOperations_LocalizationTimeFormatDurationDef, m_useClockFormatting)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationTimeFormatDurationDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationTimeFormatDurationDef));
	}

	int m_significantFigures = 0;
	bool m_useClockFormatting = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFromIntegerDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eNumLeadingZeros = 1
	};

	SBindingsOperations_LocalizationFromIntegerDef()
		: m_locPostfix(EMPTY)
		, m_locPrefix(EMPTY)
	{
		m_createdAtRuntime = false;
	}

	SBindingsOperations_LocalizationFromIntegerDef(
		uint8 numLeadingZeros,
		bool withSeparators,
		const CLocTranslated& prefix,
		const CLocString& postfix)
		: m_defaultNZeros(static_cast<int64>(numLeadingZeros))
		, m_withSeparators(withSeparators)
		, m_locPostfix(postfix)
		, m_locPrefix(prefix)
	{
		m_createdAtRuntime = true;
		PostLoad();
	}

	virtual ~SBindingsOperations_LocalizationFromIntegerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedFromInteger";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(2);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_numLeadingZeros.Get());

		const std::array<SBindingsVariantBase, 2> initialValues =
		{
			SBindingsVariantBase(static_cast<int64>(0)),
			SBindingsVariantBase(m_defaultNZeros)
		};
		for (size_t i = 0; i < m_values.size(); ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < 2)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CryStringT<wchar_t> temp;
		const uint8 nZeros = static_cast<uint8>(args[eNumLeadingZeros].AsInteger());
		Bindings_ConvertIntegerToString(args[0].AsInteger(), temp, m_withSeparators, nZeros, 0);

		CLocString result(m_locPrefix);
		result += CLocTranslated(temp);
		result += m_locPostfix;
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromIntegerDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<int64>("defaultNZeros", offsetof(SBindingsOperations_LocalizationFromIntegerDef, m_defaultNZeros)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("nZeros", offsetof(SBindingsOperations_LocalizationFromIntegerDef, m_numLeadingZeros)),
			SDataCoreFieldDesc::Create<bool>("withSeparators", offsetof(SBindingsOperations_LocalizationFromIntegerDef, m_withSeparators)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromIntegerDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromIntegerDef));
	}

	int64 m_defaultNZeros = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_numLeadingZeros;
	bool m_withSeparators = false;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
	std::array<SBindingsVariantVariable, 2> m_values;
	CLocString m_locPostfix;
	CLocString m_locPrefix;
};

struct SBindingsOperations_LocalizationFromIntegerSwitchDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eTA_Input = 0
	};

	SBindingsOperations_LocalizationFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationFromIntegerSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizationFromIntegerSwitch";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_pairs.size() + 2);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_defaultOverride.Get());
		for (const SBindingsOperation_IntegerLocalizedPairDef& pair : m_pairs)
		{
			m_opTargets.push_back(pair.m_secondOverride.Get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = CLocString(EMPTY);
		}
		else if (index == 1)
		{
			value = CLocString(m_defaultValue);
		}
		else
		{
			value = CLocString(m_pairs[index - 2].m_second);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const int64 key = args[0].AsInteger();
		size_t valueIndex = 2;
		for (const SBindingsOperation_IntegerLocalizedPairDef& pair : m_pairs)
		{
			if (key == pair.m_first)
			{
				output = args[valueIndex].AsLocalization();
				return;
			}
			++valueIndex;
		}
		output = args[1].AsLocalization();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromIntegerSwitchDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("defaultOverride", offsetof(SBindingsOperations_LocalizationFromIntegerSwitchDef, m_defaultOverride)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("defaultValue", offsetof(SBindingsOperations_LocalizationFromIntegerSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperation_IntegerLocalizedPairDef>>("values", offsetof(SBindingsOperations_LocalizationFromIntegerSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromIntegerSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromIntegerSwitchDef));
	}

	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_defaultOverride;
	CLocIdentifier m_defaultValue;
	DataCoreArray<SBindingsOperation_IntegerLocalizedPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFromStringSwitchDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eTA_Input = 0
	};

	SBindingsOperations_LocalizationFromStringSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationFromStringSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizationFromStringSwitch";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_pairs.size() + 2);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_defaultOverride.Get());
		for (const SBindingsOperation_StringLocalizedPairDef& pair : m_pairs)
		{
			m_opTargets.push_back(pair.m_secondOverride.Get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = CLocString();
		}
		else if (index == 1)
		{
			value = CLocString(m_defaultValue);
		}
		else
		{
			value = CLocString(m_pairs[index - 2].m_second);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const CryStringT<char>& key = args[0].AsString();
		size_t valueIndex = 2;
		for (const SBindingsOperation_StringLocalizedPairDef& pair : m_pairs)
		{
			if (key.compare(pair.m_first.c_str()) == 0)
			{
				output = args[valueIndex].AsLocalization();
				return;
			}
			++valueIndex;
		}
		output = args[1].AsLocalization();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromStringSwitchDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("defaultOverride", offsetof(SBindingsOperations_LocalizationFromStringSwitchDef, m_defaultOverride)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("defaultValue", offsetof(SBindingsOperations_LocalizationFromStringSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperation_StringLocalizedPairDef>>("values", offsetof(SBindingsOperations_LocalizationFromStringSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromStringSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromStringSwitchDef));
	}

	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_defaultOverride;
	CLocIdentifier m_defaultValue;
	DataCoreArray<SBindingsOperation_StringLocalizedPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFromTagSwitchDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eTA_Input = 0
	};

	SBindingsOperations_LocalizationFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationFromTagSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedFromTagSwitch";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_pairs.size() + 2);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_defaultOverride.Get());
		for (const SBindingsOperations_TagLocalizedPairDef& pair : m_pairs)
		{
			m_opTargets.push_back(pair.m_secondOverride.Get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = CLocString();
		}
		else if (index == 1)
		{
			value = CLocString(m_defaultValue);
		}
		else
		{
			value = CLocString(m_pairs[index - 2].m_second);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		output = args[1].AsLocalization();

		const CryStringT<char>& tagGuidString = args[0].AsString();
		CryGUID targetGuid = CryGUID::Null();
		if (CryGUID::IsValidGUIDFormat(tagGuidString.c_str()))
		{
			targetGuid = CryGUID::Construct(tagGuidString.c_str());
		}

		if (targetGuid != CryGUID::Null() && (targetGuid.hipart != static_cast<uint64>(-1) || targetGuid.lopart != static_cast<uint64>(-1)))
		{
			size_t valueIndex = 2;
			for (const SBindingsOperations_TagLocalizedPairDef& pair : m_pairs)
			{
				if (targetGuid == pair.m_first.GetGUID())
				{
					output = args[valueIndex].AsLocalization();
					return;
				}
				++valueIndex;
			}
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromTagSwitchDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("defaultOverride", offsetof(SBindingsOperations_LocalizationFromTagSwitchDef, m_defaultOverride)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("defaultValue", offsetof(SBindingsOperations_LocalizationFromTagSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_TagLocalizedPairDef>>("values", offsetof(SBindingsOperations_LocalizationFromTagSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromTagSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromTagSwitchDef));
	}

	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_defaultOverride;
	CLocIdentifier m_defaultValue;
	DataCoreArray<SBindingsOperations_TagLocalizedPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFromBooleanDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eInputTrue = 0,
		eInputFalse = 1,
		eInputBool = 2
	};

	SBindingsOperations_LocalizationFromBooleanDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationFromBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedFromBoolean";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputTrue.Get());
		m_opTargets.push_back(m_inputFalse.Get());
		m_opTargets.push_back(m_input.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(CLocString(m_isTrue)),
			SBindingsVariantBase(CLocString(m_isFalse)),
			SBindingsVariantBase(false)
		};
		for (size_t i = 0; i < m_values.size(); ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < 3)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const size_t resultIndex = args[eInputBool].AsBoolean() ? eInputTrue : eInputFalse;
		output = args[resultIndex].AsLocalization();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromBooleanDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			SDataCoreFieldDesc::Create<CLocIdentifier>("isTrue", offsetof(SBindingsOperations_LocalizationFromBooleanDef, m_isTrue)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("isFalse", offsetof(SBindingsOperations_LocalizationFromBooleanDef, m_isFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("inputTrue", offsetof(SBindingsOperations_LocalizationFromBooleanDef, m_inputTrue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("inputFalse", offsetof(SBindingsOperations_LocalizationFromBooleanDef, m_inputFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromBooleanDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 5u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromBooleanDef));
	}

	CLocIdentifier m_isTrue;
	CLocIdentifier m_isFalse;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_inputTrue;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_inputFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_LocalizationModifyCaseDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationModifyCaseDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationModifyCaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedModifyCase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CLocString result(args[0].AsLocalization());
		switch (m_caseModifier)
		{
		case 1:
			result.MakeUpper();
			break;
		case 2:
			result.MakeLower();
			break;
		case 3:
			result.CapitalizeWords(true);
			break;
		case 4:
			result.CapitalizeWords(false);
			break;
		default:
			break;
		}
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationModifyCaseDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("caseModifier", offsetof(SBindingsOperations_LocalizationModifyCaseDef, m_caseModifier)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("input", offsetof(SBindingsOperations_LocalizationModifyCaseDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationModifyCaseDef));
	}

	EBuildingBlocks_CaseModifierType::Enum m_caseModifier = static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFromDistanceDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationFromDistanceDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationFromDistanceDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizationFromDistance";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CLocString locResult;
		const float rawDistance = args[0].AsNumber();
		float displayDistance = m_displayNegative ? rawDistance : std::fabs(rawDistance);
		int remainingChars = m_maxCharacters - (m_withSpace ? 1 : 0);

		if (std::fabs(rawDistance) >= m_displayKmThreshold || !m_displayBelowKilometer)
		{
			displayDistance /= 1000.0f;
			--remainingChars;
		}

		CryStringT<wchar_t> numberString;
		Bindings_ConvertNumberToString(displayDistance, numberString, true, m_numDecimalPlaces, true, 0, false);

		if (m_maxCharacters > 0 && m_numDecimalPlaces != 0)
		{
			int targetLength = static_cast<int>(numberString.length()) - static_cast<int>(m_numDecimalPlaces) - 1;
			if (targetLength + 1 < remainingChars)
			{
				const int fullLength = static_cast<int>(numberString.length());
				targetLength = (fullLength < remainingChars) ? fullLength : remainingChars;
			}
			numberString.resize(targetLength, L' ');
		}

		if (std::fabs(rawDistance) >= m_displayKmThreshold || !m_displayBelowKilometer)
		{
			const char* label = m_withSpace ? "@dfm_ui_param_Kilometres" : "@dfm_ui_param_Kilometres_NoSpace";
			const CLocIdentifierRef locKm(*label == '@' ? label : "@LOC_BADTOKEN");
			locResult = CLocString::CreateFormatted(locKm, numberString.c_str());
		}
		else
		{
			const char* label = m_withSpace ? "@dfm_ui_param_Metres" : "@dfm_ui_param_Metres_NoSpace";
			const CLocIdentifierRef locM(*label == '@' ? label : "@LOC_BADTOKEN");
			locResult = CLocString::CreateFormatted(locM, numberString.c_str());
		}

		output = locResult;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromDistanceDef> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			SDataCoreFieldDesc::Create<uint8>("nPlaces", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_numDecimalPlaces)),
			SDataCoreFieldDesc::Create<bool>("displayBelowKilometer", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_displayBelowKilometer)),
			SDataCoreFieldDesc::Create<float>("displayKmThreshold", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_displayKmThreshold)),
			SDataCoreFieldDesc::Create<bool>("withSpace", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_withSpace)),
			SDataCoreFieldDesc::Create<int>("maxCharacters", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_maxCharacters)),
			SDataCoreFieldDesc::Create<bool>("displayNegative", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_displayNegative)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromDistanceDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 7u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromDistanceDef));
	}

	uint8 m_numDecimalPlaces = 0;
	bool m_displayBelowKilometer = false;
	float m_displayKmThreshold = 0.0f;
	bool m_withSpace = false;
	int m_maxCharacters = 0;
	bool m_displayNegative = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFromTemperatureDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationFromTemperatureDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationFromTemperatureDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizationFromTemperature";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		float temperature = args[0].AsNumber();
		if (m_inputAsKelvin)
		{
			temperature += -273.15f;
		}
		const CLocIdentifierRef rIdentifier("@text_ui_units_degrees_frac");
		const CLocString result(CLocString::CreateFormatted(rIdentifier, m_numDecimalPlaces, temperature));
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFromTemperatureDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<uint8>("nPlaces", offsetof(SBindingsOperations_LocalizationFromTemperatureDef, m_numDecimalPlaces)),
			SDataCoreFieldDesc::Create<bool>("inputAsKelvin", offsetof(SBindingsOperations_LocalizationFromTemperatureDef, m_inputAsKelvin)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFromTemperatureDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFromTemperatureDef));
	}

	uint8 m_numDecimalPlaces = 0;
	bool m_inputAsKelvin = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_LocalizationCombineDef : public SBindingsOperations_LocalizationBaseDef
{
	enum ETargetArgs : int
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	SBindingsOperations_LocalizationCombineDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationCombineDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_LocalizationCombine";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(eArgCount);
		m_opTargets.push_back(m_inputL.Get());
		m_opTargets.push_back(m_inputR.Get());

		const std::array<SBindingsVariantBase, eArgCount> initialValues =
		{
			SBindingsVariantBase(CLocString(m_value)),
			SBindingsVariantBase(CLocString(m_value))
		};
		for (size_t i = 0; i < m_values.size(); ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < eArgCount)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const CLocString& lhs = args[eLeftHandSide].AsLocalization();
		const CLocString& rhs = args[eRightHandSide].AsLocalization();
		CLocString result;
		result.reserve(lhs.length() + rhs.length() + 1);
		result += lhs;
		if (m_withSpace)
		{
			result += CLocString(SPACE);
		}
		result += rhs;
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationCombineDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<bool>("withSpace", offsetof(SBindingsOperations_LocalizationCombineDef, m_withSpace)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("value", offsetof(SBindingsOperations_LocalizationCombineDef, m_value)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("inputL", offsetof(SBindingsOperations_LocalizationCombineDef, m_inputL)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("inputR", offsetof(SBindingsOperations_LocalizationCombineDef, m_inputR)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationCombineDef));
	}

	bool m_withSpace = false;
	CLocIdentifier m_value;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

struct SBindingsOperations_LocalizationDateFromIntegerTimeStampDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationDateFromIntegerTimeStampDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationDateFromIntegerTimeStampDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LocalizationDateFromIntegerTimeStamp";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const __time64_t timeVal = static_cast<__time64_t>(args[0].AsInteger() / 10000000);
		struct tm* pLocalTime = _localtime64(&timeVal);
		const int year = pLocalTime->tm_year + 1900;
		const int month = pLocalTime->tm_mon + 1;
		const CLocIdentifierRef rIdentifier("@ui_date_format");
		const CLocString result(CLocString::CreateFormatted(rIdentifier, year, month, pLocalTime->tm_mday));
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationDateFromIntegerTimeStampDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_LocalizationDateFromIntegerTimeStampDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationDateFromIntegerTimeStampDef));
	}

	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_LocalizationRandomFromIntegerDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationRandomFromIntegerDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_LocalizationRandomFromIntegerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedRandomFromInteger";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
		m_locPrefix = CLocString(m_prefix);
		m_locSuffix = CLocString(m_suffix);
	}

	virtual void OnPostLoad() override
	{
		m_locPrefix = CLocString(m_prefix);
		m_locSuffix = CLocString(m_suffix);
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CryStackStringT<wchar_t, 512> characters;
		if (m_withConsonants)
		{
			characters.append(L"bcdfghjklmnpqrstvwxyz");
		}
		if (m_withConsonantsUppercase)
		{
			characters.append(L"BCDFGHJKLMNPQRSTVWXYZ");
		}
		if (m_withVowels)
		{
			characters.append(L"aeiou");
		}
		if (m_withVowelsUppercase)
		{
			characters.append(L"AEIOU");
		}
		if (m_withSymbols)
		{
			characters.append(L"?!$%^&*()_+@#");
		}
		if (m_withNumbers)
		{
			const uint32 numberBase = std::min<uint32>(m_numberBase, 16u);
			characters.append(L"0123456789ABCDEF", numberBase);
		}

		if (characters.empty())
		{
			output = CLocString(EMPTY);
			return;
		}

		const uint32 seedValue = static_cast<uint32>(args[0].AsInteger()) + static_cast<uint32>(m_seedOffset);
		std::seed_seq seed({ seedValue });
		std::mt19937 generator(seed);
		const std::uniform_int_distribution<int> distribution(0, static_cast<int>(characters.length()) - 1);

		CryStackStringT<wchar_t, 512> resultString;
		for (int i = 0; i < m_length; ++i)
		{
			const wchar_t ch = characters[static_cast<size_t>(distribution(generator))];
			resultString.append(1u, ch);
		}

		CLocString result;
		result.reserve(m_locPrefix.length() + resultString.length() + m_locSuffix.length());
		result += m_locPrefix;
		result += CLocTranslated(CryStringT<wchar_t>(resultString.c_str(), resultString.length()));
		result += m_locSuffix;
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationRandomFromIntegerDef> creator;
		static SDataCoreFieldDesc defs[13] =
		{
			SDataCoreFieldDesc::Create<int>("length", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_length)),
			SDataCoreFieldDesc::Create<bool>("withConsonants", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_withConsonants)),
			SDataCoreFieldDesc::Create<bool>("withConsonantsUppercase", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_withConsonantsUppercase)),
			SDataCoreFieldDesc::Create<bool>("withVowels", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_withVowels)),
			SDataCoreFieldDesc::Create<bool>("withVowelsUppercase", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_withVowelsUppercase)),
			SDataCoreFieldDesc::Create<bool>("withSymbols", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_withSymbols)),
			SDataCoreFieldDesc::Create<bool>("withNumbers", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_withNumbers)),
			SDataCoreFieldDesc::Create<uint8>("numberBase", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_numberBase)),
			SDataCoreFieldDesc::Create<int>("seedOffset", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_seedOffset)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("prefix", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_prefix)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("suffix", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_suffix)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_LocalizationRandomFromIntegerDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 12u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationRandomFromIntegerDef));
	}

	int m_length = 0;
	bool m_withConsonants = false;
	bool m_withConsonantsUppercase = false;
	bool m_withVowels = false;
	bool m_withVowelsUppercase = false;
	bool m_withSymbols = false;
	bool m_withNumbers = false;
	uint8 m_numberBase = 0;
	int m_seedOffset = 0;
	CLocIdentifier m_prefix;
	CLocIdentifier m_suffix;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
	CLocString m_locPrefix;
	CLocString m_locSuffix;
};

class BindingsOperationsLocalization_def_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();

		SBindingsOperation_IntegerLocalizedPairDef::Register("BuildingBlocks_IntegerLocalizedPair", pDC, false);
		SBindingsOperation_StringLocalizedPairDef::Register("BuildingBlocks_StringLocalizedPair", pDC, false);
		SBindingsOperations_TagLocalizedPairDef::Register("BuildingBlocks_TagLocalizedPair", pDC, false);
		RegisterDataCoreStructure<SBindingsOperations_LocalizationFromNumberDef>(true);
		SBindingsOperations_LocalizationSIUnitFromNumberDef::Register("BuildingBlocks_BindingsLocalizedSIUnitFromNumber", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_LocalizationCurrencyFromNumberDef>(true);
		SBindingsOperations_LocalizationTimeFormatDef::Register("BuildingBlocks_BindingsLocalizationTimeFormat", pDC, true);
		SBindingsOperations_LocalizationTimeFormatDurationDef::Register("BindingsOperations_LocalizationTimeFormatDuration", pDC, true);
		SBindingsOperations_LocalizationFromIntegerDef::Register("BuildingBlocks_BindingsLocalizedFromInteger", pDC, true);
		SBindingsOperations_LocalizationFromIntegerSwitchDef::Register("BuildingBlocks_BindingsLocalizationFromIntegerSwitch", pDC, true);
		SBindingsOperations_LocalizationFromStringSwitchDef::Register("BuildingBlocks_BindingsLocalizationFromStringSwitch", pDC, true);
		SBindingsOperations_LocalizationFromTagSwitchDef::Register("BuildingBlocks_BindingsLocalizedFromTagSwitch", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_LocalizationFromBooleanDef>(true);
		SBindingsOperations_LocalizationModifyCaseDef::Register("BuildingBlocks_BindingsLocalizedModifyCase", pDC, true);
		SBindingsOperations_LocalizationFromDistanceDef::Register("BuildingBlocks_BindingsLocalizationFromDistance", pDC, true);
		SBindingsOperations_LocalizationFromTemperatureDef::Register("BuildingBlocks_BindingsLocalizationFromTemperature", pDC, true);
		SBindingsOperations_LocalizationCombineDef::Register("BindingsOperations_LocalizationCombine", pDC, true);
		SBindingsOperations_LocalizationDateFromIntegerTimeStampDef::Register("BuildingBlocks_LocalizationDateFromIntegerTimeStamp", pDC, true);
		SBindingsOperations_LocalizationRandomFromIntegerDef::Register("BuildingBlocks_BindingsLocalizedRandomFromInteger", pDC, true);
	}
};

static BindingsOperationsLocalization_def_AutoRegister s__BindingsOperationsLocalization_def_AutoRegister;

IBindingsNode* ConstructBindingsOp_LocalizationFromNumber(
	uint8 numDecimalPlaces,
	uint8 numLeadingZeros,
	bool withSeparators,
	bool withTrailingZeros,
	const CLocString& prefix,
	const CLocString& postfix)
{
	SBindingsOperations_LocalizationFromNumberDef* pOpDef = new SBindingsOperations_LocalizationFromNumberDef(
		numDecimalPlaces,
		numLeadingZeros,
		withSeparators,
		withTrailingZeros,
		prefix,
		postfix);
	return pOpDef->CreateOperation(CBindingsURL(), nullptr);
}

IBindingsNode* ConstructBindingsOp_LocalizationFromInteger(
	uint8 numLeadingZeros,
	bool withSeparators,
	const CLocTranslated& prefix,
	const CLocString& postfix)
{
	SBindingsOperations_LocalizationFromIntegerDef* pOpDef = new SBindingsOperations_LocalizationFromIntegerDef(
		numLeadingZeros,
		withSeparators,
		prefix,
		postfix);
	return pOpDef->CreateOperation(CBindingsURL(), nullptr);
}
