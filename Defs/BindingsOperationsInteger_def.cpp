#include "StdAfx.h"
#include "Defs/BindingsOperations_def.h"
#include "BindingsHelpers.h"
#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryFixedString.h>
#include <CryCore/CryGUID.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

struct SBindingsOperations_IntegerIntegerPairDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerIntegerPair";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerIntegerPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int64>("first", offsetof(SBindingsOperations_IntegerIntegerPairDef, m_first)),
			SDataCoreFieldDesc::Create<int64>("second", offsetof(SBindingsOperations_IntegerIntegerPairDef, m_second)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("secondOverride", offsetof(SBindingsOperations_IntegerIntegerPairDef, m_secondOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_IntegerIntegerPairDef));
	}

	int64 m_first = 0;
	int64 m_second = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_secondOverride;
};

struct SBindingsOperations_NumberCompareConditionDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_NumberCompareCondition";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberCompareConditionDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBindingsOperations_NumberCompareConditionDef, m_value)),
			SDataCoreFieldDesc::Create<EBindingsComparisonType::Enum>("comparison", offsetof(SBindingsOperations_NumberCompareConditionDef, m_comparisonType)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_NumberCompareConditionDef));
	}

	float m_value = 0.0f;
	EBindingsComparisonType::Enum m_comparisonType = EBindingsComparisonType::Equal;
};

struct SBindingsOperations_NumberCompareStatementDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_NumberCompareStatement";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberCompareStatementDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_NumberCompareConditionDef>>("conditions", offsetof(SBindingsOperations_NumberCompareStatementDef, m_conditions)),
			SDataCoreFieldDesc::Create<int64>("result", offsetof(SBindingsOperations_NumberCompareStatementDef, m_result)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_NumberCompareStatementDef));
	}

	DataCoreArray<SBindingsOperations_NumberCompareConditionDef> m_conditions;
	int64 m_result = 0;
};

struct SBindingsOperations_StringIntegerPairDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_StringIntegerPair";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_StringIntegerPairDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("first", offsetof(SBindingsOperations_StringIntegerPairDef, m_first)),
			SDataCoreFieldDesc::Create<int64>("second", offsetof(SBindingsOperations_StringIntegerPairDef, m_second)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_StringIntegerPairDef));
	}

	DCString m_first;
	int64 m_second = 0;
};

struct SBindingsOperations_TagIntegerPairDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_TagIntegerPair";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_TagIntegerPairDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("first", offsetof(SBindingsOperations_TagIntegerPairDef, m_first)),
			SDataCoreFieldDesc::Create<int64>("second", offsetof(SBindingsOperations_TagIntegerPairDef, m_second)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_TagIntegerPairDef));
	}

	DataCoreRecordRef<SDCTag> m_first;
	int64 m_second = 0;
};

struct SBindingsOperations_BooleanIntegerPairDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BooleanIntegerPair";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BooleanIntegerPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<bool>("first", offsetof(SBindingsOperations_BooleanIntegerPairDef, m_first)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("firstOverride", offsetof(SBindingsOperations_BooleanIntegerPairDef, m_firstOverride)),
			SDataCoreFieldDesc::Create<int64>("second", offsetof(SBindingsOperations_BooleanIntegerPairDef, m_second)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_BooleanIntegerPairDef));
	}

	bool m_first = false;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_firstOverride;
	int64 m_second = 0;
};

struct SBindingsOperations_IntegerFromStringSwitchDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerFromStringSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFromStringSwitch";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromStringSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBindingsOperations_IntegerFromStringSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_StringIntegerPairDef>>("values", offsetof(SBindingsOperations_IntegerFromStringSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_IntegerFromStringSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromStringSwitchDef));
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
		int64 result = m_defaultValue;
		for (const SBindingsOperations_StringIntegerPairDef& rPair : m_pairs)
		{
			if (rValue.compare(rPair.m_first.c_str()) == 0)
			{
				result = rPair.m_second;
				break;
			}
		}
		output = result;
	}

	int64 m_defaultValue = 0;
	DataCoreArray<SBindingsOperations_StringIntegerPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_IntegerFromTagSwitchDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFromTagSwitch";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromTagSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBindingsOperations_IntegerFromTagSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_TagIntegerPairDef>>("values", offsetof(SBindingsOperations_IntegerFromTagSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_IntegerFromTagSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromTagSwitchDef));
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
			for (const SBindingsOperations_TagIntegerPairDef& rPair : m_pairs)
			{
				if (guid == rPair.m_first.GetGUID())
				{
					output = rPair.m_second;
					break;
				}
			}
		}
	}

	int64 m_defaultValue = 0;
	DataCoreArray<SBindingsOperations_TagIntegerPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_IntegerFromIntegerSwitchDef : public SBindingsOperations_IntegerBaseDef
{
	enum ETargetArgs
	{
		eTA_Input = 0
	};

	SBindingsOperations_IntegerFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFromIntegerSwitch";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromIntegerSwitchDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("defaultOverride", offsetof(SBindingsOperations_IntegerFromIntegerSwitchDef, m_defaultOverride)),
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBindingsOperations_IntegerFromIntegerSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_IntegerIntegerPairDef>>("values", offsetof(SBindingsOperations_IntegerFromIntegerSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_IntegerFromIntegerSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromIntegerSwitchDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_pairs.size() + 2);
		m_opTargets.push_back(m_input.get());
		m_opTargets.push_back(m_defaultOverride.get());
		for (const SBindingsOperations_IntegerIntegerPairDef& rPair : m_pairs)
		{
			m_opTargets.push_back(rPair.m_secondOverride.get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == eTA_Input)
		{
			value = static_cast<int64>(0);
		}
		else if (index == 1)
		{
			value = m_defaultValue;
		}
		else
		{
			value = m_pairs[index - 2].m_second;
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const int64 value = args[eTA_Input].AsInteger();
		size_t resultIndex = 1;
		for (size_t i = 0; i < m_pairs.size(); ++i)
		{
			if (m_pairs[i].m_first == value)
			{
				resultIndex = i + 2;
				break;
			}
		}
		output = args[resultIndex].AsInteger();
	}

	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_defaultOverride;
	int64 m_defaultValue = 0;
	DataCoreArray<SBindingsOperations_IntegerIntegerPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_IntegerFromNumberDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerFromNumberDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFromNumber";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromNumberDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_IntegerFromNumberDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromNumberDef));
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
		output = static_cast<int64>(std::round(args[0].AsNumber()));
	}

	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_IntegerFromNumberCompareDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerFromNumberCompareDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFromNumberCompare";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromNumberCompareDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int64>("default", offsetof(SBindingsOperations_IntegerFromNumberCompareDef, m_default)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_NumberCompareStatementDef>>("statements", offsetof(SBindingsOperations_IntegerFromNumberCompareDef, m_statements)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_IntegerFromNumberCompareDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromNumberCompareDef));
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
		const float inputValue = args[0].AsNumber();
		int64 result = m_default;
		for (const SBindingsOperations_NumberCompareStatementDef& rStatement : m_statements)
		{
			bool allMet = true;
			for (const SBindingsOperations_NumberCompareConditionDef& rCondition : rStatement.m_conditions)
			{
				if (!Bindings_CompareValues<float>(inputValue, rCondition.m_value, rCondition.m_comparisonType))
				{
					allMet = false;
					break;
				}
			}
			if (allMet)
			{
				result = rStatement.m_result;
				break;
			}
		}
		output = result;
	}

	int64 m_default = 0;
	DataCoreArray<SBindingsOperations_NumberCompareStatementDef> m_statements;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_IntegerFromBooleanDef : public SBindingsOperations_IntegerBaseDef
{
	enum ETargetArgs
	{
		eInputTrue = 0,
		eInputFalse = 1,
		eInputBool = 2
	};

	SBindingsOperations_IntegerFromBooleanDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFromBoolean";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromBooleanDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			SDataCoreFieldDesc::Create<int64>("isTrue", offsetof(SBindingsOperations_IntegerFromBooleanDef, m_isTrue)),
			SDataCoreFieldDesc::Create<int64>("isFalse", offsetof(SBindingsOperations_IntegerFromBooleanDef, m_isFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputTrue", offsetof(SBindingsOperations_IntegerFromBooleanDef, m_inputTrue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputFalse", offsetof(SBindingsOperations_IntegerFromBooleanDef, m_inputFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperations_IntegerFromBooleanDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 5u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromBooleanDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputTrue.get());
		m_opTargets.push_back(m_inputFalse.get());
		m_opTargets.push_back(m_input.get());

		const SBindingsVariantBase initialValues[3] =
		{
			SBindingsVariantBase(m_isTrue),
			SBindingsVariantBase(m_isFalse),
			SBindingsVariantBase(false)
		};
		for (size_t i = 0; i < 3; ++i)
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
		output = args[resultIndex].AsInteger();
	}

	int64 m_isTrue = 0;
	int64 m_isFalse = 0;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputTrue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_IntegerFromBooleanConditionDef : public SBindingsOperations_IntegerBaseDef
{
	enum ETargetArgs
	{
		eTA_DefaultOverride = 0,
		eTA_Count = 1
	};

	SBindingsOperations_IntegerFromBooleanConditionDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerFromBooleanConditionDef";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromBooleanConditionDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_BooleanIntegerPairDef>>("inputPairs", offsetof(SBindingsOperations_IntegerFromBooleanConditionDef, m_inputPairs)),
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBindingsOperations_IntegerFromBooleanConditionDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("defaultOverride", offsetof(SBindingsOperations_IntegerFromBooleanConditionDef, m_defaultOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromBooleanConditionDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_inputPairs.size() + eTA_Count);
		m_opTargets.push_back(m_defaultOverride.get());
		for (const SBindingsOperations_BooleanIntegerPairDef& rPair : m_inputPairs)
		{
			m_opTargets.push_back(rPair.m_firstOverride.get());
		}
		SBindingsOperations_BaseDef::OnPostLoad();
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == eTA_DefaultOverride)
		{
			value = m_defaultValue;
		}
		else
		{
			value = m_inputPairs[index - eTA_Count].m_first;
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		int64 result = args[eTA_DefaultOverride].AsInteger();
		for (size_t i = eTA_Count; i < args.size(); ++i)
		{
			const size_t pairIndex = i - eTA_Count;
			if (args[i].AsBoolean() || m_inputPairs[pairIndex].m_first)
			{
				result = m_inputPairs[pairIndex].m_second;
				break;
			}
		}
		output = result;
	}

	DataCoreArray<SBindingsOperations_BooleanIntegerPairDef> m_inputPairs;
	int64 m_defaultValue = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_defaultOverride;
};

struct SBindingsOperations_IntegerFromBooleanConditionSumDef : public SBindingsOperations_IntegerBaseDef
{
	enum ETargetArgs
	{
		eTA_DefaultOverride = 0,
		eTA_Count = 1
	};

	SBindingsOperations_IntegerFromBooleanConditionSumDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerFromBooleanConditionSumDef";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFromBooleanConditionSumDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_BooleanIntegerPairDef>>("inputPairs", offsetof(SBindingsOperations_IntegerFromBooleanConditionSumDef, m_inputPairs)),
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBindingsOperations_IntegerFromBooleanConditionSumDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("defaultOverride", offsetof(SBindingsOperations_IntegerFromBooleanConditionSumDef, m_defaultOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFromBooleanConditionSumDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_inputPairs.size() + eTA_Count);
		m_opTargets.push_back(m_defaultOverride.get());
		for (const SBindingsOperations_BooleanIntegerPairDef& rPair : m_inputPairs)
		{
			m_opTargets.push_back(rPair.m_firstOverride.get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == eTA_DefaultOverride)
		{
			value = m_defaultValue;
		}
		else
		{
			value = m_inputPairs[index - eTA_Count].m_first;
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		int64 total = 0;
		bool useDefault = true;
		for (size_t i = eTA_Count; i < args.size(); ++i)
		{
			const size_t pairIndex = i - eTA_Count;
			if (args[i].AsBoolean() || m_inputPairs[pairIndex].m_first)
			{
				total += m_inputPairs[pairIndex].m_second;
				useDefault = false;
			}
		}
		if (useDefault)
		{
			total = args[eTA_DefaultOverride].AsInteger();
		}
		output = total;
	}

	DataCoreArray<SBindingsOperations_BooleanIntegerPairDef> m_inputPairs;
	int64 m_defaultValue = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_defaultOverride;
};

struct SBindingsOperations_IntegerArithmaticDef : public SBindingsOperations_IntegerBaseDef
{
	enum ETargetArgs
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	SBindingsOperations_IntegerArithmaticDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerArithmatic";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerArithmaticDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<int64>("amount", offsetof(SBindingsOperations_IntegerArithmaticDef, m_amount)),
			SDataCoreFieldDesc::Create<EBindingsArithmeticType::Enum>("type", offsetof(SBindingsOperations_IntegerArithmaticDef, m_arithmeticType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputL", offsetof(SBindingsOperations_IntegerArithmaticDef, m_inputL)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputR", offsetof(SBindingsOperations_IntegerArithmaticDef, m_inputR)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerArithmaticDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputL.get());
		m_opTargets.push_back(m_inputR.get());

		const SBindingsVariantBase initialValues[eArgCount] =
		{
			SBindingsVariantBase(m_amount),
			SBindingsVariantBase(m_amount)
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
		int64 lhs = args[eLeftHandSide].AsInteger();
		int64 rhs = args[eRightHandSide].AsInteger();
		int64 result = 0;

		switch (m_arithmeticType)
		{
		case EBindingsArithmeticType::Add:
			result = lhs + rhs;
			break;
		case EBindingsArithmeticType::Sub:
			result = lhs - rhs;
			break;
		case EBindingsArithmeticType::Mul:
			result = lhs * rhs;
			break;
		case EBindingsArithmeticType::Div:
			if (std::abs(rhs) > 0)
			{
				result = lhs / rhs;
			}
			break;
		case EBindingsArithmeticType::Min:
			result = std::min(lhs, rhs);
			break;
		case EBindingsArithmeticType::Max:
			result = std::max(lhs, rhs);
			break;
		case EBindingsArithmeticType::Mod:
			if (rhs > 0)
			{
				result = lhs % rhs;
			}
			break;
		case EBindingsArithmeticType::Pow:
		{
			result = 1;
			while (rhs != 0)
			{
				if ((rhs & 1) != 0)
				{
					result *= lhs;
				}
				rhs >>= 1;
				lhs *= lhs;
			}
			break;
		}
		default:
			break;
		}

		output = result;
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		const char* pOpStr = EBindingsArithmeticType::ToString(m_arithmeticType);
		const int64 lhs = rArgs[eLeftHandSide].AsInteger();
		const int64 rhs = rArgs[eRightHandSide].AsInteger();
		const int64 res = rOutput.AsInteger();

		rNameResult.Format("Arithmetic (%s) =", pOpStr);
		switch (m_arithmeticType)
		{
		case EBindingsArithmeticType::Add:
			rTooltipResult.Format("(%lli + %lli) = %lli", lhs, rhs, res);
			break;
		case EBindingsArithmeticType::Sub:
			rTooltipResult.Format("(%lli - %lli) = %lli", lhs, rhs, res);
			break;
		case EBindingsArithmeticType::Mul:
			rTooltipResult.Format("(%lli * %lli) = %lli", lhs, rhs, res);
			break;
		case EBindingsArithmeticType::Div:
			rTooltipResult.Format("(%lli / %lli) = %lli", lhs, rhs, res);
			break;
		default:
			rTooltipResult.Format("%s(%lli, %lli) = %lli", pOpStr, lhs, rhs, res);
			break;
		}
	}

	int64 m_amount = 0;
	EBindingsArithmeticType::Enum m_arithmeticType = EBindingsArithmeticType::Add;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

struct SBindingsOperations_IntegerArithmeticMultiDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerArithmeticMultiDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerArithmeticMulti";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerArithmeticMultiDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBindingsArithmeticType::Enum>("type", offsetof(SBindingsOperations_IntegerArithmeticMultiDef, m_arithmeticType)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>>("inputs", offsetof(SBindingsOperations_IntegerArithmeticMultiDef, m_inputs)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerArithmeticMultiDef));
	}

	virtual void PostLoad() override
	{
		for (const DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>& rInput : m_inputs)
		{
			m_opTargets.push_back(rInput.get());
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		int64 result = args[0].AsInteger();
		for (size_t i = 1; i < args.size(); ++i)
		{
			const int64 rhs = args[i].AsInteger();
			switch (m_arithmeticType)
			{
			case EBindingsArithmeticType::Add:
				result += rhs;
				break;
			case EBindingsArithmeticType::Sub:
				result -= rhs;
				break;
			case EBindingsArithmeticType::Mul:
				result *= rhs;
				break;
			case EBindingsArithmeticType::Div:
				if (std::abs(rhs) > 0)
				{
					result /= rhs;
				}
				break;
			case EBindingsArithmeticType::Min:
				result = std::min(result, rhs);
				break;
			case EBindingsArithmeticType::Max:
				result = std::max(result, rhs);
				break;
			case EBindingsArithmeticType::Mod:
				if (rhs <= 0)
				{
					result = 0;
				}
				else
				{
					result %= rhs;
				}
				break;
			case EBindingsArithmeticType::Pow:
			{
				int64 exp = rhs;
				int64 base = result;
				result = 1;
				while (exp != 0)
				{
					if ((exp & 1) != 0)
					{
						result *= base;
					}
					exp >>= 1;
					base *= base;
				}
				break;
			}
			default:
				break;
			}
			output = result;
		}
	}

	EBindingsArithmeticType::Enum m_arithmeticType = EBindingsArithmeticType::Add;
	DataCoreArray<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>> m_inputs;
};

struct SBindingsOperation_IntegerFromBitFlagDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperation_IntegerFromBitFlagDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerFromBitFlagDef";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperation_IntegerFromBitFlagDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>>("inputs", offsetof(SBindingsOperation_IntegerFromBitFlagDef, m_inputs)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperation_IntegerFromBitFlagDef));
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
		int64 result = 0;
		uint64 bit = 1;
		for (const SBindingsVariantVariable& rArg : args)
		{
			if (rArg.AsBoolean())
			{
				result += static_cast<int64>(bit);
			}
			bit = (bit << 1) | (bit >> 63);
		}
		output = result;
	}

	DataCoreArray<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>> m_inputs;
};

struct SBindingsOperations_IntegerFunctionDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerFunctionDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerFunction";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFunctionDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBindingsIntegerFunctionType::Enum>("function", offsetof(SBindingsOperations_IntegerFunctionDef, m_functionType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_IntegerFunctionDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFunctionDef));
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
		int64 result = 0;

		switch (m_functionType)
		{
		case EBindingsIntegerFunctionType::Abs:
			result = std::abs(value);
			break;
		case EBindingsIntegerFunctionType::Squared:
			result = value * value;
			break;
		case EBindingsIntegerFunctionType::Cubed:
			result = value * value * value;
			break;
		default:
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[Bindings] Function '%s' not handled", EBindingsIntegerFunctionType::ToString(m_functionType));
			break;
		}

		output = result;
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		const char* pFuncStr = EBindingsIntegerFunctionType::ToString(m_functionType);
		rNameResult.Format("Function (%s) =", pFuncStr);
		rTooltipResult.Format("%s(%d) = %d", pFuncStr, static_cast<int>(rArgs[0].AsInteger()), static_cast<int>(rOutput.AsInteger()));
	}

	EBindingsIntegerFunctionType::Enum m_functionType = EBindingsIntegerFunctionType::Abs;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

DC_DECLARE_AUTO_REGISTER(BindingsOperationsInteger_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_IntegerIntegerPair", SBindingsOperations_IntegerIntegerPairDef);
	DC_REGISTER_STRUCT("BuildingBlocks_NumberCompareCondition", SBindingsOperations_NumberCompareConditionDef);
	DC_REGISTER_STRUCT("BuildingBlocks_NumberCompareStatement", SBindingsOperations_NumberCompareStatementDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StringIntegerPair", SBindingsOperations_StringIntegerPairDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TagIntegerPair", SBindingsOperations_TagIntegerPairDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BooleanIntegerPair", SBindingsOperations_BooleanIntegerPairDef);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerFromStringSwitch", SBindingsOperations_IntegerFromStringSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerFromTagSwitch", SBindingsOperations_IntegerFromTagSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerFromIntegerSwitch", SBindingsOperations_IntegerFromIntegerSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerFromNumber", SBindingsOperations_IntegerFromNumberDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerFromNumberCompare", SBindingsOperations_IntegerFromNumberCompareDef, true);
	RegisterDataCoreStructure<SBindingsOperations_IntegerFromBooleanDef>(true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_IntegerFromBooleanConditionDef", SBindingsOperations_IntegerFromBooleanConditionDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_IntegerFromBooleanConditionSumDef", SBindingsOperations_IntegerFromBooleanConditionSumDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerArithmatic", SBindingsOperations_IntegerArithmaticDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerArithmeticMulti", SBindingsOperations_IntegerArithmeticMultiDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_IntegerFromBitFlagDef", SBindingsOperation_IntegerFromBitFlagDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerFunction", SBindingsOperations_IntegerFunctionDef, true);
}
