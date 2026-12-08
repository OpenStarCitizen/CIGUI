#include "StdAfx.h"
#include "Defs/BindingsOperations_def.h"
#include "BindingsHelpers.h"
#include "BindingsOperationsNode.h"
#include <Bindings/BindingsEnums.h>
#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryGUID.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <array>
#include <cstddef>
#include <cstring>
#include <vector>

struct SBindingsOperation_BooleanFromIntegerSwitchDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanFromIntegerSwitch";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromIntegerSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<int64>>("exceptions", offsetof(SBindingsOperation_BooleanFromIntegerSwitchDef, m_exceptions)),
			SDataCoreFieldDesc::Create<bool>("defaultValue", offsetof(SBindingsOperation_BooleanFromIntegerSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperation_BooleanFromIntegerSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromIntegerSwitchDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const int64 value = args[0].AsInteger();
		bool result = m_defaultValue;
		for (const int64 exception : m_exceptions)
		{
			if (exception == value)
			{
				result = !result;
				break;
			}
		}
		output = result;
	}

	DataCoreArray<int64> m_exceptions;
	bool m_defaultValue = false;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperation_BooleanFromStringSwitchDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanFromStringSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanFromStringSwitch";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromStringSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DCString>>("exceptions", offsetof(SBindingsOperation_BooleanFromStringSwitchDef, m_exceptions)),
			SDataCoreFieldDesc::Create<bool>("defaultValue", offsetof(SBindingsOperation_BooleanFromStringSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperation_BooleanFromStringSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromStringSwitchDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const CryStringT<char>& rValue = args[0].AsString();
		bool result = m_defaultValue;
		for (const DCString& rException : m_exceptions)
		{
			if (rException == rValue)
			{
				result = !result;
				break;
			}
		}
		output = result;
	}

	DataCoreArray<DCString> m_exceptions;
	bool m_defaultValue = false;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_BooleanFromTagSwitchDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperations_BooleanFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanFromTagSwitch";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BooleanFromTagSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreRecordRef<SDCTag>>>("exceptions", offsetof(SBindingsOperations_BooleanFromTagSwitchDef, m_exceptions)),
			SDataCoreFieldDesc::Create<bool>("defaultValue", offsetof(SBindingsOperations_BooleanFromTagSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_BooleanFromTagSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperations_BooleanFromTagSwitchDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		output = m_defaultValue;
		const CryStringT<char>& rValue = args[0].AsString();
		const CryGUID guid = CryGUID::IsValidGUIDFormat(rValue.c_str()) ? CryGUID::Construct(rValue.c_str()) : CryGUID::Null();
		if (!guid.IsNull())
		{
			for (const DataCoreRecordRef<SDCTag>& rException : m_exceptions)
			{
				if (guid == rException.GetGUID())
				{
					output = !m_defaultValue;
					break;
				}
			}
		}
	}

	DataCoreArray<DataCoreRecordRef<SDCTag>> m_exceptions;
	bool m_defaultValue = false;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperation_BooleanEvaluateOrDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanEvaluateOrDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanEvaluateOr";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanEvaluateOrDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>>("inputs", offsetof(SBindingsOperation_BooleanEvaluateOrDef, m_inputs)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanEvaluateOrDef));
	}

	virtual void PostLoad() override
	{
		for (const DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>& rInput : m_inputs)
		{
			m_opTargets.push_back(rInput.get());
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		bool result = false;
		for (const SBindingsVariantVariable& rArg : args)
		{
			if (rArg.AsBoolean())
			{
				result = true;
				break;
			}
		}
		output = result;
	}

	DataCoreArray<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>> m_inputs;
};

struct SBindingsOperation_BooleanEvaluateAndDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanEvaluateAndDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanEvaluateAnd";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanEvaluateAndDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>>("inputs", offsetof(SBindingsOperation_BooleanEvaluateAndDef, m_inputs)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanEvaluateAndDef));
	}

	virtual void PostLoad() override
	{
		for (const DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>& rInput : m_inputs)
		{
			m_opTargets.push_back(rInput.get());
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		bool result = true;
		for (const SBindingsVariantVariable& rArg : args)
		{
			if (!rArg.AsBoolean())
			{
				result = false;
				break;
			}
		}
		output = result;
	}

	DataCoreArray<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>> m_inputs;
};

struct SBindingsOperation_BooleanFromIntegerCompareDef : public SBindingsOperations_BooleanBaseDef
{
	enum ETargetArgs
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	SBindingsOperation_BooleanFromIntegerCompareDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanFromInteger";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromIntegerCompareDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<int64>("value", offsetof(SBindingsOperation_BooleanFromIntegerCompareDef, m_value)),
			SDataCoreFieldDesc::Create<EBindingsComparisonType::Enum>("type", offsetof(SBindingsOperation_BooleanFromIntegerCompareDef, m_comparisonType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputL", offsetof(SBindingsOperation_BooleanFromIntegerCompareDef, m_inputL)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputR", offsetof(SBindingsOperation_BooleanFromIntegerCompareDef, m_inputR)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromIntegerCompareDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputL.get());
		m_opTargets.push_back(m_inputR.get());

		const SBindingsVariantBase initialValues[eArgCount] =
		{
			SBindingsVariantBase(m_value),
			SBindingsVariantBase(m_value)
		};
		for (size_t i = 0; i < eArgCount; ++i)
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
		output = Bindings_CompareValues<int64>(args[eLeftHandSide].AsInteger(), args[eRightHandSide].AsInteger(), m_comparisonType);
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		const char* pCompStr = EBindingsComparisonType::ToString(m_comparisonType);
		rNameResult.Format("Compare (%s) =", pCompStr);
		rTooltipResult.Format("IF(%lld %s %lld)", rArgs[eLeftHandSide].AsInteger(), pCompStr, rArgs[eRightHandSide].AsInteger());
	}

	int64 m_value = 0;
	EBindingsComparisonType::Enum m_comparisonType = EBindingsComparisonType::Equal;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

struct SBindingsOperation_BooleanFromBooleanCompareDef : public SBindingsOperations_BooleanBaseDef
{
	enum ETargetArgs
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	SBindingsOperation_BooleanFromBooleanCompareDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanCompare";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromBooleanCompareDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<bool>("value", offsetof(SBindingsOperation_BooleanFromBooleanCompareDef, m_value)),
			SDataCoreFieldDesc::Create<EBindingsComparisonType::Enum>("type", offsetof(SBindingsOperation_BooleanFromBooleanCompareDef, m_comparisonType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("inputL", offsetof(SBindingsOperation_BooleanFromBooleanCompareDef, m_inputL)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("inputR", offsetof(SBindingsOperation_BooleanFromBooleanCompareDef, m_inputR)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromBooleanCompareDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputL.get());
		m_opTargets.push_back(m_inputR.get());

		const SBindingsVariantBase initialValues[eArgCount] =
		{
			SBindingsVariantBase(m_value),
			SBindingsVariantBase(m_value)
		};
		for (size_t i = 0; i < eArgCount; ++i)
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
		output = Bindings_CompareValues<bool>(args[eLeftHandSide].AsBoolean(), args[eRightHandSide].AsBoolean(), m_comparisonType);
	}

	bool m_value = false;
	EBindingsComparisonType::Enum m_comparisonType = EBindingsComparisonType::Equal;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

struct SBindingsOperation_BooleanInvertDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanInvertDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanInvert";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanInvertDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperation_BooleanInvertDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanInvertDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		output = !args[0].AsBoolean();
	}

	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
};

struct SBindingsOperation_BooleanFromNumberCompareDef : public SBindingsOperations_BooleanBaseDef
{
	enum ETargetArgs
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	SBindingsOperation_BooleanFromNumberCompareDef()
	{
		m_createdAtRuntime = false;
	}

	SBindingsOperation_BooleanFromNumberCompareDef(EBindingsComparisonType::Enum comparisionType, float value)
		: m_value(value)
		, m_comparisonType(comparisionType)
	{
		m_createdAtRuntime = true;
		SBindingsOperation_BooleanFromNumberCompareDef::PostLoad();
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanFromNumber";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromNumberCompareDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBindingsOperation_BooleanFromNumberCompareDef, m_value)),
			SDataCoreFieldDesc::Create<EBindingsComparisonType::Enum>("type", offsetof(SBindingsOperation_BooleanFromNumberCompareDef, m_comparisonType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperation_BooleanFromNumberCompareDef, m_inputA)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputB", offsetof(SBindingsOperation_BooleanFromNumberCompareDef, m_inputB)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromNumberCompareDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputA.get());
		m_opTargets.push_back(m_inputB.get());

		const SBindingsVariantBase initialValues[eArgCount] =
		{
			SBindingsVariantBase(m_value),
			SBindingsVariantBase(m_value)
		};
		for (size_t i = 0; i < eArgCount; ++i)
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
		output = Bindings_CompareValues<float>(args[eLeftHandSide].AsNumber(), args[eRightHandSide].AsNumber(), m_comparisonType);
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		const char* pCompStr = EBindingsComparisonType::ToString(m_comparisonType);
		rNameResult.Format("Compare (%s) =", pCompStr);
		rTooltipResult.Format(
			"IF(%f %s %f)",
			static_cast<double>(rArgs[eLeftHandSide].AsNumber()),
			pCompStr,
			static_cast<double>(rArgs[eRightHandSide].AsNumber()));
	}

	float m_value = 0.0f;
	EBindingsComparisonType::Enum m_comparisonType = EBindingsComparisonType::Equal;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputA;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputB;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

struct SBindingsOperation_BooleanFromLocalizationIsEmptyDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanFromLocalizationIsEmptyDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BindingsOperation_BooleanFromLocalizationIsEmpty";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromLocalizationIsEmptyDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("input", offsetof(SBindingsOperation_BooleanFromLocalizationIsEmptyDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromLocalizationIsEmptyDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		output = args[0].AsLocalization().empty();
	}

	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_input;
};

struct SBindingsOperation_BooleanFromStringIsEmptyDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperation_BooleanFromStringIsEmptyDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BindingsOperation_BooleanFromStringIsEmpty";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromStringIsEmptyDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperation_BooleanFromStringIsEmptyDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromStringIsEmptyDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		output = args[0].AsString().empty();
	}

	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperation_BooleanFromStringComparisonDef : public SBindingsOperations_BooleanBaseDef
{
	enum ETargetArgs
	{
		eInputLeft = 0,
		eInputRight = 1,
		eArgCount = 2
	};

	SBindingsOperation_BooleanFromStringComparisonDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BindingsOperation_BooleanFromStringComparison";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_BooleanFromStringComparisonDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DCString>("leftString", offsetof(SBindingsOperation_BooleanFromStringComparisonDef, m_leftString)),
			SDataCoreFieldDesc::Create<DCString>("rightString", offsetof(SBindingsOperation_BooleanFromStringComparisonDef, m_rightString)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("inputLeft", offsetof(SBindingsOperation_BooleanFromStringComparisonDef, m_inputLeft)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("inputRight", offsetof(SBindingsOperation_BooleanFromStringComparisonDef, m_inputRight)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBindingsOperation_BooleanFromStringComparisonDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputLeft.get());
		m_opTargets.push_back(m_inputRight.get());

		const SBindingsVariantBase initialValues[eArgCount] =
		{
			SBindingsVariantBase(CryStringT<char>(m_leftString.c_str())),
			SBindingsVariantBase(CryStringT<char>(m_rightString.c_str()))
		};
		for (size_t i = 0; i < eArgCount; ++i)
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
		output = strcmp(args[eInputLeft].AsString().c_str(), args[eInputRight].AsString().c_str()) == 0;
	}

	DCString m_leftString;
	DCString m_rightString;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputLeft;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputRight;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

IBindingsNode* ConstructBindingsOp_BooleanFromNumber(EBindingsComparisonType::Enum comparisionType, float number)
{
	SBindingsOperation_BooleanFromNumberCompareDef* pDef = new SBindingsOperation_BooleanFromNumberCompareDef(comparisionType, number);
	return pDef->CreateOperation(CBindingsURL(), nullptr);
}

DC_DECLARE_AUTO_REGISTER(BindingsOperationBoolean_def)
{
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanCompare", SBindingsOperation_BooleanFromBooleanCompareDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanFromInteger", SBindingsOperation_BooleanFromIntegerCompareDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanFromIntegerSwitch", SBindingsOperation_BooleanFromIntegerSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanFromNumber", SBindingsOperation_BooleanFromNumberCompareDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanFromStringSwitch", SBindingsOperation_BooleanFromStringSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanFromTagSwitch", SBindingsOperations_BooleanFromTagSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanEvaluateOr", SBindingsOperation_BooleanEvaluateOrDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanEvaluateAnd", SBindingsOperation_BooleanEvaluateAndDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanInvert", SBindingsOperation_BooleanInvertDef, true);
	DC_REGISTER_STRUCT_EX("BindingsOperation_BooleanFromLocalizationIsEmpty", SBindingsOperation_BooleanFromLocalizationIsEmptyDef, true);
	DC_REGISTER_STRUCT_EX("BindingsOperation_BooleanFromStringIsEmpty", SBindingsOperation_BooleanFromStringIsEmptyDef, true);
	DC_REGISTER_STRUCT_EX("BindingsOperation_BooleanFromStringComparison", SBindingsOperation_BooleanFromStringComparisonDef, true);
}
