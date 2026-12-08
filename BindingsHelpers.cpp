#include "StdAfx.h"
#include "BindingsHelpers.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsEnums.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>

static CBindingsURL kBooleanParamNameURL[EBuildingBlocksComponentParameter::COUNT];
static CBindingsURL kIntegerParamNameURL[EBuildingBlocksComponentParameter::COUNT];
static CBindingsURL kNumberParamNameURL[EBuildingBlocksComponentParameter::COUNT];
static CBindingsURL kStringParamNameURL[EBuildingBlocksComponentParameter::COUNT];
static CBindingsURL kLocalizationParamNameURL[EBuildingBlocksComponentParameter::COUNT];
static CBindingsURL kColorParamNameURL[EBuildingBlocksComponentParameter::COUNT];

void Bindings_StaticInitialize()
{
	CryStackStringT<char, 512> urlName;
	for (int i = 0; i < EBuildingBlocksComponentParameter::COUNT; ++i)
	{
		urlName.Format("/boolean.paraminput%d", i);
		kBooleanParamNameURL[i] = CBindingsURL(urlName.c_str());

		urlName.Format("/integer.paraminput%d", i);
		kIntegerParamNameURL[i] = CBindingsURL(urlName.c_str());

		urlName.Format("/number.paraminput%d", i);
		kNumberParamNameURL[i] = CBindingsURL(urlName.c_str());

		urlName.Format("/string.paraminput%d", i);
		kStringParamNameURL[i] = CBindingsURL(urlName.c_str());

		urlName.Format("/localization.paraminput%d", i);
		kLocalizationParamNameURL[i] = CBindingsURL(urlName.c_str());

		urlName.Format("/color.paraminput%d", i);
		kColorParamNameURL[i] = CBindingsURL(urlName.c_str());
	}
}

float Bindings_GetLocalTime()
{
	const CTimeValue& frameStart = gEnv->pTimer->GetFrameStartTime();
	const int64 ticksPerDay = static_cast<int64>(864000000000.0);
	const CTimeValue localTime(frameStart.GetValue() % ticksPerDay);
	return static_cast<float>(localTime.GetSecondsAsDouble());
}

CBindingsURL Bindings_CreateRelativePathURL(const CBindingsURL& rNamespace, const char* pPathName)
{
	if (*pPathName == CBindingsURL::GetPathDelineatorChar())
	{
		return CBindingsURL(pPathName + 1);
	}
	return CBindingsURL(rNamespace, pPathName);
}

void Bindings_ApplyCaseModifier(CLocString& valueCpy, EBuildingBlocks_CaseModifierType::Enum caseModifier, size_t start, size_t length)
{
	switch (caseModifier)
	{
	case EBuildingBlocks_CaseModifierType::Upper:
		valueCpy.MakeUpperInline(start, length);
		break;
	case EBuildingBlocks_CaseModifierType::Lower:
		valueCpy.MakeLowerInline(start, length);
		break;
	case EBuildingBlocks_CaseModifierType::Pascal:
		valueCpy.CapitalizeWordsInline(true, start, length);
		break;
	case EBuildingBlocks_CaseModifierType::Camel:
		valueCpy.CapitalizeWordsInline(false, start, length);
		break;
	default:
		break;
	}
}

template <typename T>
bool Bindings_CompareValues(const T lhsValue, const T rhsValue, EBindingsComparisonType::Enum comparisionType)
{
	switch (comparisionType)
	{
	case EBindingsComparisonType::Equal:
		return lhsValue == rhsValue;
	case EBindingsComparisonType::NotEqual:
		return lhsValue != rhsValue;
	case EBindingsComparisonType::Greater:
		return lhsValue > rhsValue;
	case EBindingsComparisonType::GreaterOrEqual:
		return lhsValue >= rhsValue;
	case EBindingsComparisonType::Less:
		return lhsValue < rhsValue;
	case EBindingsComparisonType::LessOrEqual:
		return lhsValue <= rhsValue;
	default:
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[Bindings] Comparison type '%s' not handled", EBindingsComparisonType::ToString(comparisionType));
		return false;
	}
}

template bool Bindings_CompareValues<float>(const float lhsValue, const float rhsValue, EBindingsComparisonType::Enum comparisionType);
template bool Bindings_CompareValues<int64>(const int64 lhsValue, const int64 rhsValue, EBindingsComparisonType::Enum comparisionType);
template bool Bindings_CompareValues<bool>(const bool lhsValue, const bool rhsValue, EBindingsComparisonType::Enum comparisionType);

template <>
const CBindingsURL& Bindings_GetParameterURL<bool>(EBuildingBlocksComponentParameter::Enum parameter)
{
	CRY_ASSERT(parameter >= 0 && parameter < EBuildingBlocksComponentParameter::COUNT);
	return kBooleanParamNameURL[parameter];
}

template <>
const CBindingsURL& Bindings_GetParameterURL<int64>(EBuildingBlocksComponentParameter::Enum parameter)
{
	CRY_ASSERT(parameter >= 0 && parameter < EBuildingBlocksComponentParameter::COUNT);
	return kIntegerParamNameURL[parameter];
}

template <>
const CBindingsURL& Bindings_GetParameterURL<float>(EBuildingBlocksComponentParameter::Enum parameter)
{
	CRY_ASSERT(parameter >= 0 && parameter < EBuildingBlocksComponentParameter::COUNT);
	return kNumberParamNameURL[parameter];
}

template <>
const CBindingsURL& Bindings_GetParameterURL<CryStringT<char>>(EBuildingBlocksComponentParameter::Enum parameter)
{
	CRY_ASSERT(parameter >= 0 && parameter < EBuildingBlocksComponentParameter::COUNT);
	return kStringParamNameURL[parameter];
}

template <>
const CBindingsURL& Bindings_GetParameterURL<CLocString>(EBuildingBlocksComponentParameter::Enum parameter)
{
	CRY_ASSERT(parameter >= 0 && parameter < EBuildingBlocksComponentParameter::COUNT);
	return kLocalizationParamNameURL[parameter];
}

template <>
const CBindingsURL& Bindings_GetParameterURL<Color_tpl<uint8>>(EBuildingBlocksComponentParameter::Enum parameter)
{
	CRY_ASSERT(parameter >= 0 && parameter < EBuildingBlocksComponentParameter::COUNT);
	return kColorParamNameURL[parameter];
}
