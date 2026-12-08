#pragma once

#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryLocalization/ILocalizationManager.h>

namespace EBindingsComparisonType
{
	enum Enum : int;
}

namespace EBuildingBlocksComponentParameter
{
	enum Enum : int;
}

namespace EBuildingBlocks_CaseModifierType
{
	enum Enum : int;
}

void Bindings_StaticInitialize();
float Bindings_GetLocalTime();
CBindingsURL Bindings_CreateRelativePathURL(const CBindingsURL& rNamespace, const char* pPathName);
void Bindings_ApplyCaseModifier(CLocString& valueCpy, EBuildingBlocks_CaseModifierType::Enum caseModifier, size_t start, size_t length);

template <typename T>
bool Bindings_CompareValues(const T lhsValue, const T rhsValue, EBindingsComparisonType::Enum comparisionType);

template <typename T>
const CBindingsURL& Bindings_GetParameterURL(EBuildingBlocksComponentParameter::Enum parameter);

template <>
const CBindingsURL& Bindings_GetParameterURL<bool>(EBuildingBlocksComponentParameter::Enum parameter);

template <>
const CBindingsURL& Bindings_GetParameterURL<int64>(EBuildingBlocksComponentParameter::Enum parameter);

template <>
const CBindingsURL& Bindings_GetParameterURL<float>(EBuildingBlocksComponentParameter::Enum parameter);

template <>
const CBindingsURL& Bindings_GetParameterURL<CryStringT<char>>(EBuildingBlocksComponentParameter::Enum parameter);

template <>
const CBindingsURL& Bindings_GetParameterURL<CLocString>(EBuildingBlocksComponentParameter::Enum parameter);

template <>
const CBindingsURL& Bindings_GetParameterURL<Color_tpl<uint8>>(EBuildingBlocksComponentParameter::Enum parameter);
