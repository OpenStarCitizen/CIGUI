#include "StdAfx.h"

#include "Defs/BindingsOperationsTypeBases_def.inl"
#include "Defs/BuildingBlocksCanvas_def.inl"
#include <Bindings/BindingsURL.h>
#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryGUID.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <array>
#include <cstddef>
#include <vector>

struct IBindingsNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_FontStyle;
struct SDCTag;

struct SBindingsOperations_IntegerStringPairDef : public IDataCoreStructure
{
	int64 m_first = 0;
	DCString m_second;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_secondOverride;

	virtual ~SBindingsOperations_IntegerStringPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerStringPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_IntegerStringCanvasPairDef : public IDataCoreStructure
{
	int64 m_first = 0;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_second;

	virtual ~SBindingsOperations_IntegerStringCanvasPairDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_IntegerStringCanvasPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_IntegerStringFontStylePairDef : public IDataCoreStructure
{
	int64 m_first = 0;
	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_second;

	virtual ~SBindingsOperations_IntegerStringFontStylePairDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_IntegerStringFontStylePair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_StringStringPairDef : public IDataCoreStructure
{
	DCString m_first;
	DCString m_second;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_secondOverride;

	virtual ~SBindingsOperations_StringStringPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StringStringPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_NumberStringPairDef : public IDataCoreStructure
{
	float m_first = 0.0f;
	DCString m_second;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_secondOverride;

	virtual ~SBindingsOperations_NumberStringPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_NumberStringPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_IntegerTagPairDef : public IDataCoreStructure
{
	int64 m_first = 0;
	DataCoreRecordRef<SDCTag> m_second;

	virtual ~SBindingsOperations_IntegerTagPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerTagPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_StringTagPairDef : public IDataCoreStructure
{
	DCString m_first;
	DataCoreRecordRef<SDCTag> m_second;

	virtual ~SBindingsOperations_StringTagPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StringTagPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_TagStringPairDef : public IDataCoreStructure
{
	DataCoreRecordRef<SDCTag> m_first;
	DCString m_second;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_secondOverride;

	virtual ~SBindingsOperations_TagStringPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TagStringPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_NumberTagPairDef : public IDataCoreStructure
{
	float m_first = 0.0f;
	DataCoreRecordRef<SDCTag> m_second;

	virtual ~SBindingsOperations_NumberTagPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_NumberTagPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_StringFromBooleanDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eInputTrue = 0,
		eInputFalse = 1,
		eInputBool = 2
	};

	DCString m_isTrue;
	DCString m_isFalse;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputTrue;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;

	SBindingsOperations_StringFromBooleanDef()
	{
		m_createdAtRuntime = false;
	}

	SBindingsOperations_StringFromBooleanDef(const char* pTrue, const char* pFalse)
		: m_isTrue(pTrue)
		, m_isFalse(pFalse)
	{
		m_createdAtRuntime = true;
		PostLoad();
	}

	virtual ~SBindingsOperations_StringFromBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringFromBoolean";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_StringFromBooleanDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			{ "isTrue", offsetof(SBindingsOperations_StringFromBooleanDef, m_isTrue), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "isFalse", offsetof(SBindingsOperations_StringFromBooleanDef, m_isFalse), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "inputTrue", offsetof(SBindingsOperations_StringFromBooleanDef, m_inputTrue), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "inputFalse", offsetof(SBindingsOperations_StringFromBooleanDef, m_inputFalse), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromBooleanDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			5u,
			SBindingsOperations_StringBaseDef::TypeName(),
			bDoPostLoad,
			sizeof(SBindingsOperations_StringFromBooleanDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputTrue.get());
		m_opTargets.push_back(m_inputFalse.get());
		m_opTargets.push_back(m_input.get());

		const std::array<SBindingsVariantVariable, 3> defaults =
		{
			SBindingsVariantVariable(CryStringT<char>(m_isTrue.c_str())),
			SBindingsVariantVariable(CryStringT<char>(m_isFalse.c_str())),
			SBindingsVariantVariable(false)
		};
		for (size_t i = 0; i < 3; ++i)
		{
			m_values[i].CopyValue(defaults[i]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const bool condition = args[eInputBool].AsBoolean();
		const CryStringT<char>& result = condition ? args[eInputTrue].AsString() : args[eInputFalse].AsString();
		output = result;
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < m_values.size())
		{
			value.CopyValue(m_values[index]);
		}
	}
};

struct SBindingsOperations_StringCombineDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	bool m_withSpace = false;
	DCString m_value;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, 2> m_values;

	SBindingsOperations_StringCombineDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_StringCombineDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_StringCombine";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(eArgCount);
		m_opTargets.push_back(m_inputL.get());
		m_opTargets.push_back(m_inputR.get());

		const std::array<SBindingsVariantVariable, 2> defaults =
		{
			SBindingsVariantVariable(CryStringT<char>(m_value.c_str())),
			SBindingsVariantVariable(CryStringT<char>(m_value.c_str()))
		};
		for (size_t i = 0; i < eArgCount; ++i)
		{
			m_values[i].CopyValue(defaults[i]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const CryStringT<char>& lhs = args[eLeftHandSide].AsString();
		const CryStringT<char>& rhs = args[eRightHandSide].AsString();
		CryStringT<char> result;
		result.reserve(lhs.length() + rhs.length() + 1);
		result += lhs;
		if (m_withSpace)
		{
			result += " ";
		}
		result += rhs;
		output = result;
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < m_values.size())
		{
			value.CopyValue(m_values[index]);
		}
	}
};

struct SBindingsOperations_StringFromStringCanvasDef : public SBindingsOperations_StringBaseDef
{
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;

	SBindingsOperations_StringFromStringCanvasDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BindingsOperations_StringFromStringCanvas";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		IDataCore* pDataCore = gEnv->pDataCore;
		const char* pInputName = args[0].AsString().c_str();
		CryStringT<char> fullRecordName("BuildingBlocks_Canvas.");
		fullRecordName += pInputName;

		const DataCoreRecordRef<SBuildingBlocks_CanvasDef> recordRef = pDataCore->GetRecord<SBuildingBlocks_CanvasDef>(fullRecordName);
		const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& resolvedRef = (recordRef.GetRootStruct() != nullptr) ? recordRef : m_defaultValue;
		const CryFixedStringT<37> guidStr = resolvedRef.GetGUIDString();
		output = CryStringT<char>(guidStr.c_str());
	}
};

struct SBindingsOperations_StringFromBooleanCanvasDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eInputTrue = 0,
		eInputFalse = 1,
		eInputBool = 2
	};

	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_isTrue;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_isFalse;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputTrue;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;

	SBindingsOperations_StringFromBooleanCanvasDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_StringFromBooleanCanvasDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringFromBooleanCanvas";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_StringFromBooleanCanvasDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			{ "isTrue", offsetof(SBindingsOperations_StringFromBooleanCanvasDef, m_isTrue), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "isFalse", offsetof(SBindingsOperations_StringFromBooleanCanvasDef, m_isFalse), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "inputTrue", offsetof(SBindingsOperations_StringFromBooleanCanvasDef, m_inputTrue), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "inputFalse", offsetof(SBindingsOperations_StringFromBooleanCanvasDef, m_inputFalse), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromBooleanCanvasDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			5u,
			SBindingsOperations_StringBaseDef::TypeName(),
			bDoPostLoad,
			sizeof(SBindingsOperations_StringFromBooleanCanvasDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputTrue.get());
		m_opTargets.push_back(m_inputFalse.get());
		m_opTargets.push_back(m_input.get());

		const std::array<SBindingsVariantVariable, 3> defaults =
		{
			SBindingsVariantVariable(CryStringT<char>(m_isTrue.GetGUIDString().c_str())),
			SBindingsVariantVariable(CryStringT<char>(m_isFalse.GetGUIDString().c_str())),
			SBindingsVariantVariable(false)
		};
		for (size_t i = 0; i < 3; ++i)
		{
			m_values[i].CopyValue(defaults[i]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const bool condition = args[eInputBool].AsBoolean();
		const char* pGuid = condition ? args[eInputTrue].AsString().c_str() : args[eInputFalse].AsString().c_str();
		if (pGuid == nullptr || *pGuid == '\0' || !CryGUID::IsValidGUIDFormat(pGuid))
		{
			pGuid = "";
		}
		output = pGuid;
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < m_values.size())
		{
			value.CopyValue(m_values[index]);
		}
	}
};

struct SBindingsOperations_StringFromIntegerSwitchDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eTA_Input = 0
	};

	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_defaultOverride;
	DCString m_defaultValue;
	DataCoreArray<SBindingsOperations_IntegerStringPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;

	SBindingsOperations_StringFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_StringFromIntegerSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringFromIntegerSwitch";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(2 + m_pairs.m_Count);
		m_opTargets.push_back(m_input.get());
		m_opTargets.push_back(m_defaultOverride.get());
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			m_opTargets.push_back(m_pairs[i].m_secondOverride.get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = "";
		}
		else if (index == 1)
		{
			value = m_defaultValue.c_str();
		}
		else
		{
			const size_t pairIndex = index - 2;
			CRY_ASSERT_MESSAGE(
				pairIndex < m_pairs.m_Count,
				"index >= 0 && index < m_Count;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:434;");
			value = m_pairs[static_cast<uint32>(pairIndex)].m_second.c_str();
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const int64 inputVal = args[eTA_Input].AsInteger();
		size_t argIndex = 1;
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			if (inputVal == m_pairs[i].m_first)
			{
				argIndex = 2 + static_cast<size_t>(i);
				break;
			}
		}
		output = args[argIndex].AsString();
	}
};

struct SBindingsOperations_StringFromIntegerSwitchCanvasDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<SBindingsOperations_IntegerStringCanvasPairDef> m_values;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;

	SBindingsOperations_StringFromIntegerSwitchCanvasDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BindingsOperations_StringFromIntegerSwitchCanvas";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		const int64 inputVal = args[0].AsInteger();
		for (uint32 i = 0; i < m_values.m_Count; ++i)
		{
			if (inputVal == m_values[i].m_first)
			{
				output = m_values[i].m_second.GetGUIDString().c_str();
				return;
			}
		}
		output = m_defaultValue.GetGUIDString().c_str();
	}
};

struct SBindingsOperations_StringFromIntegerSwitchFontStyleDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<SBindingsOperations_IntegerStringFontStylePairDef> m_values;
	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;

	SBindingsOperations_StringFromIntegerSwitchFontStyleDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BindingsOperations_StringFromIntegerSwitchFontStyle";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		const int64 inputVal = args[0].AsInteger();
		for (uint32 i = 0; i < m_values.m_Count; ++i)
		{
			if (inputVal == m_values[i].m_first)
			{
				output = m_values[i].m_second.GetGUIDString().c_str();
				return;
			}
		}
		output = m_defaultValue.GetGUIDString().c_str();
	}
};

struct SBindingsOperations_StringFromStringSwitchDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eTA_Input = 0
	};

	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_defaultOverride;
	DCString m_defaultValue;
	DataCoreArray<SBindingsOperations_StringStringPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;

	SBindingsOperations_StringFromStringSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_StringFromStringSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringFromStringSwitch";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(2 + m_pairs.m_Count);
		m_opTargets.push_back(m_input.get());
		m_opTargets.push_back(m_defaultOverride.get());
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			m_opTargets.push_back(m_pairs[i].m_secondOverride.get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = "";
		}
		else if (index == 1)
		{
			value = m_defaultValue.c_str();
		}
		else
		{
			const size_t pairIndex = index - 2;
			CRY_ASSERT_MESSAGE(
				pairIndex < m_pairs.m_Count,
				"index >= 0 && index < m_Count;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:434;");
			value = m_pairs[static_cast<uint32>(pairIndex)].m_second.c_str();
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const CryStringT<char>& inputStr = args[eTA_Input].AsString();
		size_t argIndex = 1;
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			if (inputStr.compare(m_pairs[i].m_first.c_str()) == 0)
			{
				argIndex = 2 + static_cast<size_t>(i);
				break;
			}
		}
		output = args[argIndex].AsString();
	}
};

struct SBindingsOperations_StringFromTagSwitchDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eTA_Input = 0
	};

	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_defaultOverride;
	DCString m_defaultValue;
	DataCoreArray<SBindingsOperations_TagStringPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;

	SBindingsOperations_StringFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_StringFromTagSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringFromTagSwitch";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(2 + m_pairs.m_Count);
		m_opTargets.push_back(m_input.get());
		m_opTargets.push_back(m_defaultOverride.get());
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			m_opTargets.push_back(m_pairs[i].m_secondOverride.get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = "";
		}
		else if (index == 1)
		{
			value = m_defaultValue.c_str();
		}
		else
		{
			const size_t pairIndex = index - 2;
			CRY_ASSERT_MESSAGE(
				pairIndex < m_pairs.m_Count,
				"index >= 0 && index < m_Count;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:434;");
			value = m_pairs[static_cast<uint32>(pairIndex)].m_second.c_str();
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const CryStringT<char>& inputStr = args[eTA_Input].AsString();
		size_t argIndex = 1;
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			if (inputStr.compare(m_pairs[i].m_first.GetGUIDString().c_str()) == 0)
			{
				argIndex = 2 + static_cast<size_t>(i);
				break;
			}
		}
		output = args[argIndex].AsString();
	}
};

struct SBindingsOperations_StringFromNumberCompareDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eTA_Input = 0
	};

	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_defaultOverride;
	DCString m_defaultValue;
	DataCoreArray<SBindingsOperations_NumberStringPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;

	SBindingsOperations_StringFromNumberCompareDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_StringFromNumberCompareDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringFromNumberCompare";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(2 + m_pairs.m_Count);
		m_opTargets.push_back(m_input.get());
		m_opTargets.push_back(m_defaultOverride.get());
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			m_opTargets.push_back(m_pairs[i].m_secondOverride.get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = "";
		}
		else if (index == 1)
		{
			value = m_defaultValue.c_str();
		}
		else
		{
			const size_t pairIndex = index - 2;
			CRY_ASSERT_MESSAGE(
				pairIndex < m_pairs.m_Count,
				"index >= 0 && index < m_Count;C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:434;");
			value = m_pairs[static_cast<uint32>(pairIndex)].m_second.c_str();
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const float inputVal = static_cast<float>(args[eTA_Input].AsNumber());
		size_t argIndex = 1;
		for (uint32 i = 0; i < m_pairs.m_Count; ++i)
		{
			if (m_pairs[i].m_first > inputVal)
			{
				argIndex = 2 + static_cast<size_t>(i);
				break;
			}
		}
		output = args[argIndex].AsString();
	}
};

struct SBindingsOperations_TagFromBooleanDef : public SBindingsOperations_StringBaseDef
{
	enum ETargetArgs
	{
		eInputTrue = 0,
		eInputFalse = 1,
		eInputBool = 2
	};

	DataCoreRecordRef<SDCTag> m_isTrue;
	DataCoreRecordRef<SDCTag> m_isFalse;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputTrue;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_inputFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;

	SBindingsOperations_TagFromBooleanDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_TagFromBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTagFromBoolean";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_TagFromBooleanDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			{ "isTrue", offsetof(SBindingsOperations_TagFromBooleanDef, m_isTrue), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "isFalse", offsetof(SBindingsOperations_TagFromBooleanDef, m_isFalse), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "inputTrue", offsetof(SBindingsOperations_TagFromBooleanDef, m_inputTrue), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "inputFalse", offsetof(SBindingsOperations_TagFromBooleanDef, m_inputFalse), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "input", offsetof(SBindingsOperations_TagFromBooleanDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			5u,
			SBindingsOperations_StringBaseDef::TypeName(),
			bDoPostLoad,
			sizeof(SBindingsOperations_TagFromBooleanDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputTrue.get());
		m_opTargets.push_back(m_inputFalse.get());
		m_opTargets.push_back(m_input.get());

		const std::array<SBindingsVariantVariable, 3> defaults =
		{
			SBindingsVariantVariable(CryStringT<char>(m_isTrue.GetGUIDString().c_str())),
			SBindingsVariantVariable(CryStringT<char>(m_isFalse.GetGUIDString().c_str())),
			SBindingsVariantVariable(false)
		};
		for (size_t i = 0; i < 3; ++i)
		{
			m_values[i].CopyValue(defaults[i]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const bool condition = args[eInputBool].AsBoolean();
		const char* pGuid = condition ? args[eInputTrue].AsString().c_str() : args[eInputFalse].AsString().c_str();
		if (pGuid == nullptr || *pGuid == '\0' || !CryGUID::IsValidGUIDFormat(pGuid))
		{
			pGuid = "";
		}
		output = pGuid;
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < m_values.size())
		{
			value.CopyValue(m_values[index]);
		}
	}
};

struct SBindingsOperations_TagFromIntegerSwitchDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<SBindingsOperations_IntegerTagPairDef> m_values;
	DataCoreRecordRef<SDCTag> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;

	SBindingsOperations_TagFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTagFromIntegerSwitch";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		const int64 inputVal = args[0].AsInteger();
		for (uint32 i = 0; i < m_values.m_Count; ++i)
		{
			if (inputVal == m_values[i].m_first)
			{
				const CryGUID entryGuid = m_values[i].m_second.GetGUID();
				if (entryGuid.hipart != 0 || entryGuid.lopart != 0)
				{
					output = m_values[i].m_second.GetGUIDString().c_str();
				}
				else
				{
					output = "";
				}
				return;
			}
		}

		const CryGUID defaultGuid = m_defaultValue.GetGUID();
		if (defaultGuid.hipart != 0 || defaultGuid.lopart != 0)
		{
			output = m_defaultValue.GetGUIDString().c_str();
		}
		else
		{
			output = "";
		}
	}
};

struct SBindingsOperations_TagFromStringSwitchDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<SBindingsOperations_StringTagPairDef> m_values;
	DataCoreRecordRef<SDCTag> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;

	SBindingsOperations_TagFromStringSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_TagFromStringSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTagFromStringSwitch";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		const CryStringT<char>& inputStr = args[0].AsString();
		for (uint32 i = 0; i < m_values.m_Count; ++i)
		{
			if (inputStr.compare(m_values[i].m_first.c_str()) == 0)
			{
				output = m_values[i].m_second.GetGUIDString().c_str();
				return;
			}
		}
		output = m_defaultValue.GetGUIDString().c_str();
	}
};

struct SBindingsOperations_TagTagPairDef : public IDataCoreStructure
{
	DataCoreRecordRef<SDCTag> m_first;
	DataCoreRecordRef<SDCTag> m_second;

	virtual ~SBindingsOperations_TagTagPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TagTagPair";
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
		return CStringHash();
	}
};

struct SBindingsOperations_TagFromTagSwitchDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<SBindingsOperations_TagTagPairDef> m_values;
	DataCoreRecordRef<SDCTag> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;

	SBindingsOperations_TagFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTagFromTagSwitch";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		const CryGUID defaultGuid = m_defaultValue.GetGUID();
		if ((defaultGuid.hipart != static_cast<uint64>(-1) || defaultGuid.lopart != static_cast<uint64>(-1)) &&
			(defaultGuid.hipart != 0 || defaultGuid.lopart != 0))
		{
			output = m_defaultValue.GetGUIDString().c_str();
		}
		else
		{
			output = "";
		}

		const char* pInputStr = args[0].AsString().c_str();
		CryGUID inputGuid;
		inputGuid.hipart = 0;
		inputGuid.lopart = 0;
		if (CryGUID::IsValidGUIDFormat(pInputStr))
		{
			inputGuid = CryGUID::Construct(pInputStr);
		}

		if ((inputGuid.hipart != static_cast<uint64>(-1) || inputGuid.lopart != static_cast<uint64>(-1)) &&
			(inputGuid.hipart != 0 || inputGuid.lopart != 0))
		{
			for (uint32 i = 0; i < m_values.m_Count; ++i)
			{
				const CryGUID keyGuid = m_values[i].m_first.GetGUID();
				if (inputGuid.hipart == keyGuid.hipart && inputGuid.lopart == keyGuid.lopart)
				{
					const CryGUID valueGuid = m_values[i].m_second.GetGUID();
					if (valueGuid.hipart != 0 || valueGuid.lopart != 0)
					{
						output = m_values[i].m_second.GetGUIDString().c_str();
					}
					else
					{
						output = "";
					}
					return;
				}
			}
		}
	}
};

struct SBindingsOperations_TagFromNumberCompareDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<SBindingsOperations_NumberTagPairDef> m_values;
	DataCoreRecordRef<SDCTag> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;

	SBindingsOperations_TagFromNumberCompareDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTagFromNumberCompare";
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
		return SBindingsOperations_StringBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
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
		const float inputVal = static_cast<float>(args[0].AsNumber());
		for (uint32 i = 0; i < m_values.m_Count; ++i)
		{
			if (m_values[i].m_first > inputVal)
			{
				const CryGUID valueGuid = m_values[i].m_second.GetGUID();
				if (valueGuid.hipart != 0 || valueGuid.lopart != 0)
				{
					output = m_values[i].m_second.GetGUIDString().c_str();
				}
				else
				{
					output = "";
				}
				return;
			}
		}

		const CryGUID defaultGuid = m_defaultValue.GetGUID();
		if (defaultGuid.hipart != 0 || defaultGuid.lopart != 0)
		{
			output = m_defaultValue.GetGUIDString().c_str();
		}
		else
		{
			output = "";
		}
	}
};

IBindingsNode* ConstructBindingsOp_StringFromBoolean(const char* pTrue, const char* pFalse)
{
	SBindingsOperations_StringFromBooleanDef* pDef = new SBindingsOperations_StringFromBooleanDef(pTrue, pFalse);
	return pDef->CreateOperation(CBindingsURL(), nullptr);
}

struct BindingsOperationsString_def_AutoRegister : public IDataCoreStructureAutoRegister
{
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCNumberString = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_NumberStringPairDef> creatorNumberString;
		static SDataCoreFieldDesc defsNumberString[4] =
		{
			{ "first", offsetof(SBindingsOperations_NumberStringPairDef, m_first), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "second", offsetof(SBindingsOperations_NumberStringPairDef, m_second), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "secondOverride", offsetof(SBindingsOperations_NumberStringPairDef, m_secondOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCNumberString->RegisterStruct(
			"BuildingBlocks_NumberStringPair",
			&creatorNumberString,
			defsNumberString,
			3u,
			nullptr,
			false,
			sizeof(SBindingsOperations_NumberStringPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCIntegerString = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_IntegerStringPairDef> creatorIntegerString;
		static SDataCoreFieldDesc defsIntegerString[4] =
		{
			{ "first", offsetof(SBindingsOperations_IntegerStringPairDef, m_first), sizeof(int64), static_cast<EDataCoreFieldType>(5), false, nullptr },
			{ "second", offsetof(SBindingsOperations_IntegerStringPairDef, m_second), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "secondOverride", offsetof(SBindingsOperations_IntegerStringPairDef, m_secondOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCIntegerString->RegisterStruct(
			"BuildingBlocks_IntegerStringPair",
			&creatorIntegerString,
			defsIntegerString,
			3u,
			nullptr,
			false,
			sizeof(SBindingsOperations_IntegerStringPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCIntegerStringCanvas = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_IntegerStringCanvasPairDef> creatorIntegerStringCanvas;
		static SDataCoreFieldDesc defsIntegerStringCanvas[3] =
		{
			{ "first", offsetof(SBindingsOperations_IntegerStringCanvasPairDef, m_first), sizeof(int64), static_cast<EDataCoreFieldType>(5), false, nullptr },
			{ "second", offsetof(SBindingsOperations_IntegerStringCanvasPairDef, m_second), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCIntegerStringCanvas->RegisterStruct(
			"BindingsOperations_IntegerStringCanvasPair",
			&creatorIntegerStringCanvas,
			defsIntegerStringCanvas,
			2u,
			nullptr,
			false,
			sizeof(SBindingsOperations_IntegerStringCanvasPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCIntegerStringFontStyle = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_IntegerStringFontStylePairDef> creatorIntegerStringFontStyle;
		static SDataCoreFieldDesc defsIntegerStringFontStyle[3] =
		{
			{ "first", offsetof(SBindingsOperations_IntegerStringFontStylePairDef, m_first), sizeof(int64), static_cast<EDataCoreFieldType>(5), false, nullptr },
			{ "second", offsetof(SBindingsOperations_IntegerStringFontStylePairDef, m_second), sizeof(DataCoreRecordRef<SBuildingBlocks_FontStyle>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCIntegerStringFontStyle->RegisterStruct(
			"BindingsOperations_IntegerStringFontStylePair",
			&creatorIntegerStringFontStyle,
			defsIntegerStringFontStyle,
			2u,
			nullptr,
			false,
			sizeof(SBindingsOperations_IntegerStringFontStylePairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringString = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringStringPairDef> creatorStringString;
		static SDataCoreFieldDesc defsStringString[4] =
		{
			{ "first", offsetof(SBindingsOperations_StringStringPairDef, m_first), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "second", offsetof(SBindingsOperations_StringStringPairDef, m_second), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "secondOverride", offsetof(SBindingsOperations_StringStringPairDef, m_secondOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringString->RegisterStruct(
			"BuildingBlocks_StringStringPair",
			&creatorStringString,
			defsStringString,
			3u,
			nullptr,
			false,
			sizeof(SBindingsOperations_StringStringPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCTagString = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TagStringPairDef> creatorTagString;
		static SDataCoreFieldDesc defsTagString[4] =
		{
			{ "first", offsetof(SBindingsOperations_TagStringPairDef, m_first), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "second", offsetof(SBindingsOperations_TagStringPairDef, m_second), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "secondOverride", offsetof(SBindingsOperations_TagStringPairDef, m_secondOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCTagString->RegisterStruct(
			"BuildingBlocks_TagStringPair",
			&creatorTagString,
			defsTagString,
			3u,
			nullptr,
			false,
			sizeof(SBindingsOperations_TagStringPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCNumberTag = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_NumberTagPairDef> creatorNumberTag;
		static SDataCoreFieldDesc defsNumberTag[3] =
		{
			{ "first", offsetof(SBindingsOperations_NumberTagPairDef, m_first), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "second", offsetof(SBindingsOperations_NumberTagPairDef, m_second), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCNumberTag->RegisterStruct(
			"BuildingBlocks_NumberTagPair",
			&creatorNumberTag,
			defsNumberTag,
			2u,
			nullptr,
			false,
			sizeof(SBindingsOperations_NumberTagPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCIntegerTag = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_IntegerTagPairDef> creatorIntegerTag;
		static SDataCoreFieldDesc defsIntegerTag[3] =
		{
			{ "first", offsetof(SBindingsOperations_IntegerTagPairDef, m_first), sizeof(int64), static_cast<EDataCoreFieldType>(5), false, nullptr },
			{ "second", offsetof(SBindingsOperations_IntegerTagPairDef, m_second), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCIntegerTag->RegisterStruct(
			"BuildingBlocks_IntegerTagPair",
			&creatorIntegerTag,
			defsIntegerTag,
			2u,
			nullptr,
			false,
			sizeof(SBindingsOperations_IntegerTagPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringTag = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringTagPairDef> creatorStringTag;
		static SDataCoreFieldDesc defsStringTag[3] =
		{
			{ "first", offsetof(SBindingsOperations_StringTagPairDef, m_first), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "second", offsetof(SBindingsOperations_StringTagPairDef, m_second), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringTag->RegisterStruct(
			"BuildingBlocks_StringTagPair",
			&creatorStringTag,
			defsStringTag,
			2u,
			nullptr,
			false,
			sizeof(SBindingsOperations_StringTagPairDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCTagTag = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TagTagPairDef> creatorTagTag;
		static SDataCoreFieldDesc defsTagTag[3] =
		{
			{ "first", offsetof(SBindingsOperations_TagTagPairDef, m_first), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "second", offsetof(SBindingsOperations_TagTagPairDef, m_second), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCTagTag->RegisterStruct(
			"BuildingBlocks_TagTagPair",
			&creatorTagTag,
			defsTagTag,
			2u,
			nullptr,
			false,
			sizeof(SBindingsOperations_TagTagPairDef));

		RegisterDataCoreStructure<SBindingsOperations_StringFromBooleanDef>(true);
		RegisterDataCoreStructure<SBindingsOperations_StringFromBooleanCanvasDef>(true);

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromIntSwitch = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromIntegerSwitchDef> creatorStringFromIntSwitch;
		static SDataCoreFieldDesc defsStringFromIntSwitch[5] =
		{
			{ "defaultOverride", offsetof(SBindingsOperations_StringFromIntegerSwitchDef, m_defaultOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_StringFromIntegerSwitchDef, m_defaultValue), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "values", offsetof(SBindingsOperations_StringFromIntegerSwitchDef, m_pairs), sizeof(DataCoreArray<SBindingsOperations_IntegerStringPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromIntegerSwitchDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromIntSwitch->RegisterStruct(
			"BuildingBlocks_BindingsStringFromIntegerSwitch",
			&creatorStringFromIntSwitch,
			defsStringFromIntSwitch,
			4u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromIntegerSwitchDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringCombine = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringCombineDef> creatorStringCombine;
		static SDataCoreFieldDesc defsStringCombine[5] =
		{
			{ "withSpace", offsetof(SBindingsOperations_StringCombineDef, m_withSpace), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "value", offsetof(SBindingsOperations_StringCombineDef, m_value), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "inputL", offsetof(SBindingsOperations_StringCombineDef, m_inputL), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "inputR", offsetof(SBindingsOperations_StringCombineDef, m_inputR), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringCombine->RegisterStruct(
			"BindingsOperations_StringCombine",
			&creatorStringCombine,
			defsStringCombine,
			4u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringCombineDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromIntSwitchCanvas = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromIntegerSwitchCanvasDef> creatorStringFromIntSwitchCanvas;
		static SDataCoreFieldDesc defsStringFromIntSwitchCanvas[4] =
		{
			{ "values", offsetof(SBindingsOperations_StringFromIntegerSwitchCanvasDef, m_values), sizeof(DataCoreArray<SBindingsOperations_IntegerStringCanvasPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_StringFromIntegerSwitchCanvasDef, m_defaultValue), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromIntegerSwitchCanvasDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromIntSwitchCanvas->RegisterStruct(
			"BindingsOperations_StringFromIntegerSwitchCanvas",
			&creatorStringFromIntSwitchCanvas,
			defsStringFromIntSwitchCanvas,
			3u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromIntegerSwitchCanvasDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromIntSwitchFontStyle = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromIntegerSwitchFontStyleDef> creatorStringFromIntSwitchFontStyle;
		static SDataCoreFieldDesc defsStringFromIntSwitchFontStyle[4] =
		{
			{ "values", offsetof(SBindingsOperations_StringFromIntegerSwitchFontStyleDef, m_values), sizeof(DataCoreArray<SBindingsOperations_IntegerStringFontStylePairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_StringFromIntegerSwitchFontStyleDef, m_defaultValue), sizeof(DataCoreRecordRef<SBuildingBlocks_FontStyle>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromIntegerSwitchFontStyleDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromIntSwitchFontStyle->RegisterStruct(
			"BindingsOperations_StringFromIntegerSwitchFontStyle",
			&creatorStringFromIntSwitchFontStyle,
			defsStringFromIntSwitchFontStyle,
			3u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromIntegerSwitchFontStyleDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromStringCanvas = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromStringCanvasDef> creatorStringFromStringCanvas;
		static SDataCoreFieldDesc defsStringFromStringCanvas[3] =
		{
			{ "defaultValue", offsetof(SBindingsOperations_StringFromStringCanvasDef, m_defaultValue), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromStringCanvasDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromStringCanvas->RegisterStruct(
			"BindingsOperations_StringFromStringCanvas",
			&creatorStringFromStringCanvas,
			defsStringFromStringCanvas,
			2u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromStringCanvasDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromStringSwitch = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromStringSwitchDef> creatorStringFromStringSwitch;
		static SDataCoreFieldDesc defsStringFromStringSwitch[5] =
		{
			{ "defaultOverride", offsetof(SBindingsOperations_StringFromStringSwitchDef, m_defaultOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_StringFromStringSwitchDef, m_defaultValue), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "values", offsetof(SBindingsOperations_StringFromStringSwitchDef, m_pairs), sizeof(DataCoreArray<SBindingsOperations_StringStringPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromStringSwitchDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromStringSwitch->RegisterStruct(
			"BuildingBlocks_BindingsStringFromStringSwitch",
			&creatorStringFromStringSwitch,
			defsStringFromStringSwitch,
			4u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromStringSwitchDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromTagSwitch = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromTagSwitchDef> creatorStringFromTagSwitch;
		static SDataCoreFieldDesc defsStringFromTagSwitch[5] =
		{
			{ "defaultOverride", offsetof(SBindingsOperations_StringFromTagSwitchDef, m_defaultOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_StringFromTagSwitchDef, m_defaultValue), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "values", offsetof(SBindingsOperations_StringFromTagSwitchDef, m_pairs), sizeof(DataCoreArray<SBindingsOperations_TagStringPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromTagSwitchDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromTagSwitch->RegisterStruct(
			"BuildingBlocks_BindingsStringFromTagSwitch",
			&creatorStringFromTagSwitch,
			defsStringFromTagSwitch,
			4u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromTagSwitchDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCStringFromNumberCompare = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_StringFromNumberCompareDef> creatorStringFromNumberCompare;
		static SDataCoreFieldDesc defsStringFromNumberCompare[5] =
		{
			{ "defaultOverride", offsetof(SBindingsOperations_StringFromNumberCompareDef, m_defaultOverride), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_StringFromNumberCompareDef, m_defaultValue), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "values", offsetof(SBindingsOperations_StringFromNumberCompareDef, m_pairs), sizeof(DataCoreArray<SBindingsOperations_NumberStringPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "input", offsetof(SBindingsOperations_StringFromNumberCompareDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_NumberBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCStringFromNumberCompare->RegisterStruct(
			"BuildingBlocks_BindingsStringFromNumberCompare",
			&creatorStringFromNumberCompare,
			defsStringFromNumberCompare,
			4u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_StringFromNumberCompareDef));

		RegisterDataCoreStructure<SBindingsOperations_TagFromBooleanDef>(true);

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCTagFromIntSwitch = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TagFromIntegerSwitchDef> creatorTagFromIntSwitch;
		static SDataCoreFieldDesc defsTagFromIntSwitch[4] =
		{
			{ "values", offsetof(SBindingsOperations_TagFromIntegerSwitchDef, m_values), sizeof(DataCoreArray<SBindingsOperations_IntegerTagPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_TagFromIntegerSwitchDef, m_defaultValue), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_TagFromIntegerSwitchDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCTagFromIntSwitch->RegisterStruct(
			"BuildingBlocks_BindingsTagFromIntegerSwitch",
			&creatorTagFromIntSwitch,
			defsTagFromIntSwitch,
			3u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_TagFromIntegerSwitchDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCTagFromStringSwitch = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TagFromStringSwitchDef> creatorTagFromStringSwitch;
		static SDataCoreFieldDesc defsTagFromStringSwitch[4] =
		{
			{ "values", offsetof(SBindingsOperations_TagFromStringSwitchDef, m_values), sizeof(DataCoreArray<SBindingsOperations_StringTagPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_TagFromStringSwitchDef, m_defaultValue), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_TagFromStringSwitchDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCTagFromStringSwitch->RegisterStruct(
			"BuildingBlocks_BindingsTagFromStringSwitch",
			&creatorTagFromStringSwitch,
			defsTagFromStringSwitch,
			3u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_TagFromStringSwitchDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCTagFromTagSwitch = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TagFromTagSwitchDef> creatorTagFromTagSwitch;
		static SDataCoreFieldDesc defsTagFromTagSwitch[4] =
		{
			{ "values", offsetof(SBindingsOperations_TagFromTagSwitchDef, m_values), sizeof(DataCoreArray<SBindingsOperations_TagTagPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_TagFromTagSwitchDef, m_defaultValue), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_TagFromTagSwitchDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_StringBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCTagFromTagSwitch->RegisterStruct(
			"BuildingBlocks_BindingsTagFromTagSwitch",
			&creatorTagFromTagSwitch,
			defsTagFromTagSwitch,
			3u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_TagFromTagSwitchDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCTagFromNumberCompare = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TagFromNumberCompareDef> creatorTagFromNumberCompare;
		static SDataCoreFieldDesc defsTagFromNumberCompare[4] =
		{
			{ "values", offsetof(SBindingsOperations_TagFromNumberCompareDef, m_values), sizeof(DataCoreArray<SBindingsOperations_NumberTagPairDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultValue", offsetof(SBindingsOperations_TagFromNumberCompareDef, m_defaultValue), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "input", offsetof(SBindingsOperations_TagFromNumberCompareDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_NumberBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCTagFromNumberCompare->RegisterStruct(
			"BuildingBlocks_BindingsTagFromNumberCompare",
			&creatorTagFromNumberCompare,
			defsTagFromNumberCompare,
			3u,
			"BuildingBlocks_BindingsStringBase",
			true,
			sizeof(SBindingsOperations_TagFromNumberCompareDef));
	}
};

static BindingsOperationsString_def_AutoRegister s__BindingsOperationsString_def_AutoRegister;
