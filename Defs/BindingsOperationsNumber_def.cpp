#include "StdAfx.h"
#include "Defs/BindingsOperationsTypeBases_def.inl"
#include "Defs/BindingsOperations_def.h"
#include "Defs/BuildingBlocksTimingFunctions_def.inl"
#include "BindingsOperationsNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsEnums.h>
#include <Bindings/BindingsVariant.h>
#include <Bindings/IBindingsNode.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/BezierCurve.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/TimeValue.h>
#include <ICIGUI/UIAnimation.h>
#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <vector>

struct SDCTag;

struct SBindingsOperations_IntegerNumberPairDef : public IDataCoreStructure
{
	virtual ~SBindingsOperations_IntegerNumberPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerNumberPair";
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
		static SRecordCreator<SBindingsOperations_IntegerNumberPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int64>("first", offsetof(SBindingsOperations_IntegerNumberPairDef, m_first)),
			SDataCoreFieldDesc::Create<float>("second", offsetof(SBindingsOperations_IntegerNumberPairDef, m_second)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("secondOverride", offsetof(SBindingsOperations_IntegerNumberPairDef, m_secondOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_IntegerNumberPairDef));
	}

	int64 m_first = 0;
	float m_second = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_secondOverride;
};

struct SBindingsOperations_TagNumberPairDef : public IDataCoreStructure
{
	virtual ~SBindingsOperations_TagNumberPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TagNumberPair";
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
		static SRecordCreator<SBindingsOperations_TagNumberPairDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("first", offsetof(SBindingsOperations_TagNumberPairDef, m_first)),
			SDataCoreFieldDesc::Create<float>("second", offsetof(SBindingsOperations_TagNumberPairDef, m_second)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("secondOverride", offsetof(SBindingsOperations_TagNumberPairDef, m_secondOverride)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_TagNumberPairDef));
	}

	DataCoreRecordRef<SDCTag> m_first;
	float m_second = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_secondOverride;
};

struct SBindingsOperations_WaveformShapeBaseDef : public IDataCoreStructure
{
	virtual ~SBindingsOperations_WaveformShapeBaseDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_WaveformShapeBase";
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

	virtual float PerformWaveOperation(float time) const
	{
		return 0.0f;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_WaveformShapeBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_WaveformShapeBaseDef));
	}
};

struct SBindingsOperations_WaveformShapeSineDef : public SBindingsOperations_WaveformShapeBaseDef
{
	virtual ~SBindingsOperations_WaveformShapeSineDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_WaveformShapeSine";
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
		return SBindingsOperations_WaveformShapeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_WaveformShapeBaseDef::TypeNameHash();
	}

	virtual float PerformWaveOperation(float time) const override
	{
		return (std::sinf(time * gf_PI2) + 1.0f) * 0.5f;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_WaveformShapeSineDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BindingsOperations_WaveformShapeBase", bDoPostLoad, sizeof(SBindingsOperations_WaveformShapeSineDef));
	}
};

struct SBindingsOperations_WaveformShapeTriangleDef : public SBindingsOperations_WaveformShapeBaseDef
{
	virtual ~SBindingsOperations_WaveformShapeTriangleDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_WaveformShapeTriangle";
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
		return SBindingsOperations_WaveformShapeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_WaveformShapeBaseDef::TypeNameHash();
	}

	virtual float PerformWaveOperation(float time) const override
	{
		float intPart = 0.0f;
		const float scaled = std::modff(time, &intPart) * 2.0f;
		return (scaled > 1.0f) ? (2.0f - scaled) : scaled;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_WaveformShapeTriangleDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BindingsOperations_WaveformShapeBase", bDoPostLoad, sizeof(SBindingsOperations_WaveformShapeTriangleDef));
	}
};

struct SBindingsOperations_WaveformShapeSquareDef : public SBindingsOperations_WaveformShapeBaseDef
{
	virtual ~SBindingsOperations_WaveformShapeSquareDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_WaveformShapeSquare";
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
		return SBindingsOperations_WaveformShapeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_WaveformShapeBaseDef::TypeNameHash();
	}

	virtual float PerformWaveOperation(float time) const override
	{
		float intPart = 0.0f;
		const float frac = std::modff(time, &intPart);
		return (frac > m_interval) ? 0.0f : 1.0f;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_WaveformShapeSquareDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<float>("interval", offsetof(SBindingsOperations_WaveformShapeSquareDef, m_interval)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BindingsOperations_WaveformShapeBase", bDoPostLoad, sizeof(SBindingsOperations_WaveformShapeSquareDef));
	}

	float m_interval = 0.0f;
};

struct SBindingsOperations_WaveformShapeSawtoothDef : public SBindingsOperations_WaveformShapeBaseDef
{
	virtual ~SBindingsOperations_WaveformShapeSawtoothDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_WaveformShapeSawtooth";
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
		return SBindingsOperations_WaveformShapeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_WaveformShapeBaseDef::TypeNameHash();
	}

	virtual float PerformWaveOperation(float time) const override
	{
		float intPart = 0.0f;
		const float frac = std::modff(time, &intPart);
		return m_isReversed ? (1.0f - frac) : frac;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_WaveformShapeSawtoothDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<bool>("isReversed", offsetof(SBindingsOperations_WaveformShapeSawtoothDef, m_isReversed)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BindingsOperations_WaveformShapeBase", bDoPostLoad, sizeof(SBindingsOperations_WaveformShapeSawtoothDef));
	}

	bool m_isReversed = false;
};

struct SBindingsOperations_WaveformShapeRandomDef : public SBindingsOperations_WaveformShapeBaseDef
{
	virtual ~SBindingsOperations_WaveformShapeRandomDef() override = default;

	static const char* TypeName()
	{
		return "BindingsOperations_WaveformShapeRandom";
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
		return SBindingsOperations_WaveformShapeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_WaveformShapeBaseDef::TypeNameHash();
	}

	virtual float PerformWaveOperation(float time) const override
	{
		static const uint8 kPermutation[256] =
		{
			151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225,
			140, 36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148,
			247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32,
			57, 177, 33, 88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175,
			74, 165, 71, 134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122,
			60, 211, 133, 230, 220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54,
			65, 25, 63, 161, 1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169,
			200, 196, 135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64,
			52, 217, 226, 250, 124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212,
			207, 206, 59, 227, 47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213,
			119, 248, 152, 2, 44, 154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9,
			129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, 185, 112, 104,
			218, 246, 97, 228, 251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241,
			81, 51, 145, 235, 249, 14, 239, 107, 49, 192, 214, 31, 181, 199, 106, 157,
			184, 84, 204, 176, 115, 121, 50, 45, 127, 4, 150, 254, 138, 236, 205, 93,
			222, 114, 67, 29, 24, 72, 243, 141, 128, 195, 78, 66, 215, 61, 156, 180
		};

		if (m_elementCount == 0)
		{
			return 0.0f;
		}

		float intPart = 0.0f;
		const float frac = std::modff(time / static_cast<float>(m_elementCount), &intPart);
		const float scaled = static_cast<float>(m_elementCount) * frac;

		if (m_startInterpolation < 1.0f && m_elementCount != 1)
		{
			const float startInterp = std::max(m_startInterpolation, 0.0f);
			const float floored = std::floorf(scaled);
			const int currentIdx = static_cast<int>(floored);
			const int nextIdx = (currentIdx + 1) % static_cast<int>(m_elementCount);
			const float t = std::max(scaled - floored - startInterp, 0.0f) / (1.0f - startInterp);
			const float v0 = static_cast<float>(kPermutation[static_cast<uint8>(currentIdx + static_cast<int>(m_elementOffset))]) / 255.0f;
			const float v1 = static_cast<float>(kPermutation[static_cast<uint8>(nextIdx + static_cast<int>(m_elementOffset))]) / 255.0f;
			return UIAnimation::DoEaseFunction<float>(m_easeType, v0, v1, t);
		}

		const uint8 idx = static_cast<uint8>(static_cast<int>(std::floorf(scaled)) + static_cast<int>(m_elementOffset));
		return static_cast<float>(kPermutation[idx]) / 255.0f;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_WaveformShapeRandomDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<float>("startInterpolation", offsetof(SBindingsOperations_WaveformShapeRandomDef, m_startInterpolation)),
			SDataCoreFieldDesc::Create<uint8>("elementCount", offsetof(SBindingsOperations_WaveformShapeRandomDef, m_elementCount)),
			SDataCoreFieldDesc::Create<uint8>("elementOffset", offsetof(SBindingsOperations_WaveformShapeRandomDef, m_elementOffset)),
			SDataCoreFieldDesc::Create<UIAnimation::EEaseType>("interpolation", offsetof(SBindingsOperations_WaveformShapeRandomDef, m_easeType)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BindingsOperations_WaveformShapeBase", bDoPostLoad, sizeof(SBindingsOperations_WaveformShapeRandomDef));
	}

	float m_startInterpolation = 0.0f;
	uint8 m_elementCount = 0;
	uint8 m_elementOffset = 0;
	UIAnimation::EEaseType m_easeType = static_cast<UIAnimation::EEaseType>(0);
};

struct SBindingsOperations_NumberArithmaticDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	SBindingsOperations_NumberArithmaticDef()
	{
		m_createdAtRuntime = false;
	}

	SBindingsOperations_NumberArithmaticDef(EBindingsArithmeticType::Enum type, double amount)
		: m_amount(static_cast<float>(amount))
		, m_arithmeticType(type)
	{
		m_createdAtRuntime = true;
		PostLoad();
	}

	virtual ~SBindingsOperations_NumberArithmaticDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberArithmatic";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(eArgCount);
		m_opTargets.push_back(m_inputL.Get());
		m_opTargets.push_back(m_inputR.Get());

		const std::array<SBindingsVariantBase, eArgCount> initialValues =
		{
			SBindingsVariantBase(m_amount),
			SBindingsVariantBase(m_amount)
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
		const float lhs = args[eLeftHandSide].AsNumber();
		const float rhs = args[eRightHandSide].AsNumber();
		float result = 0.0f;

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
			if (std::fabs(rhs) > FLT_EPSILON)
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
			if (std::fabs(rhs) > FLT_EPSILON)
			{
				result = std::fmodf(lhs, rhs);
			}
			break;
		case EBindingsArithmeticType::Pow:
			result = std::powf(lhs, rhs);
			break;
		default:
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[Bindings] Arithmetic '%s' not handled", EBindingsArithmeticType::ToString(m_arithmeticType));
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
		const char* opName = EBindingsArithmeticType::ToString(m_arithmeticType);
		const float lhs = rArgs[eLeftHandSide].AsNumber();
		const float rhs = rArgs[eRightHandSide].AsNumber();
		const float outVal = rOutput.AsNumber();

		rNameResult.Format("Arithmetic (%s) =", opName);

		switch (m_arithmeticType)
		{
		case EBindingsArithmeticType::Add:
			rTooltipResult.Format("(%f + %f) = %f", lhs, rhs, outVal);
			break;
		case EBindingsArithmeticType::Sub:
			rTooltipResult.Format("(%f - %f) = %f", lhs, rhs, outVal);
			break;
		case EBindingsArithmeticType::Mul:
			rTooltipResult.Format("(%f * %f) = %f", lhs, rhs, outVal);
			break;
		case EBindingsArithmeticType::Div:
			rTooltipResult.Format("(%f / %f) = %f", lhs, rhs, outVal);
			break;
		default:
			rTooltipResult.Format("%s(%f, %f) = %f", opName, lhs, rhs, outVal);
			break;
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberArithmaticDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<float>("amount", offsetof(SBindingsOperations_NumberArithmaticDef, m_amount)),
			SDataCoreFieldDesc::Create<EBindingsArithmeticType::Enum>("type", offsetof(SBindingsOperations_NumberArithmaticDef, m_arithmeticType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberArithmaticDef, m_inputL)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputB", offsetof(SBindingsOperations_NumberArithmaticDef, m_inputR)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberArithmaticDef));
	}

	float m_amount = 0.0f;
	EBindingsArithmeticType::Enum m_arithmeticType = static_cast<EBindingsArithmeticType::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, eArgCount> m_values;
};

struct SBindingsOperations_NumberArithmeticMultiDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberArithmeticMultiDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberArithmeticMultiDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberArithmeticMulti";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_inputs.size());
		for (const DataCoreStructPtr<SBindingsOperations_NumberBaseDef>& inputPtr : m_inputs)
		{
			m_opTargets.push_back(inputPtr.Get());
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		float accumulator = args[0].AsNumber();
		for (size_t i = 1; i < args.size(); ++i)
		{
			switch (m_arithmeticType)
			{
			case EBindingsArithmeticType::Add:
				accumulator += args[i].AsNumber();
				break;
			case EBindingsArithmeticType::Sub:
				accumulator -= args[i].AsNumber();
				break;
			case EBindingsArithmeticType::Mul:
				accumulator *= args[i].AsNumber();
				break;
			case EBindingsArithmeticType::Div:
				if (std::fabs(args[i].AsNumber()) > 0.0f)
				{
					accumulator /= args[i].AsNumber();
				}
				else
				{
					accumulator /= 1.0f;
				}
				break;
			case EBindingsArithmeticType::Min:
				accumulator = std::min(accumulator, args[i].AsNumber());
				break;
			case EBindingsArithmeticType::Max:
				accumulator = std::max(accumulator, args[i].AsNumber());
				break;
			case EBindingsArithmeticType::Mod:
				if (args[i].AsNumber() > 0.0f)
				{
					accumulator = std::fmodf(accumulator, args[i].AsNumber());
				}
				else
				{
					accumulator = std::fmodf(accumulator, 1.0f);
				}
				break;
			case EBindingsArithmeticType::Pow:
				accumulator = std::powf(accumulator, args[i].AsNumber());
				break;
			default:
				break;
			}
			output = accumulator;
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberArithmeticMultiDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBindingsArithmeticType::Enum>("type", offsetof(SBindingsOperations_NumberArithmeticMultiDef, m_arithmeticType)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>>("inputs", offsetof(SBindingsOperations_NumberArithmeticMultiDef, m_inputs)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberArithmeticMultiDef));
	}

	EBindingsArithmeticType::Enum m_arithmeticType = static_cast<EBindingsArithmeticType::Enum>(0);
	DataCoreArray<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>> m_inputs;
};

struct SBindingsOperations_NumberWaveformFunction : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberWaveformFunction()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberWaveformFunction() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberWaveform";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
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
		const float inputVal = args[0].AsNumber();
		float normalized = 0.0f;

		if (m_frequency > FLT_EPSILON && m_shape.IsValid())
		{
			const float waveTime = (inputVal / m_frequency) + m_offset;
			const float waveValue = m_shape->PerformWaveOperation(waveTime);
			const float clampedWave = (m_min <= waveValue) ? std::min(waveValue, m_max) : m_min;
			const float minMaxDiff = m_max - m_min;
			if (minMaxDiff > FLT_EPSILON)
			{
				normalized = (clampedWave - m_min) / minMaxDiff;
			}
			else
			{
				normalized = clampedWave;
			}
		}

		output = (m_rangeHigh - m_rangeLow) * normalized + m_rangeLow;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberWaveformFunction> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			SDataCoreFieldDesc::Create<float>("frequency", offsetof(SBindingsOperations_NumberWaveformFunction, m_frequency)),
			SDataCoreFieldDesc::Create<float>("offset", offsetof(SBindingsOperations_NumberWaveformFunction, m_offset)),
			SDataCoreFieldDesc::Create<float>("min", offsetof(SBindingsOperations_NumberWaveformFunction, m_min)),
			SDataCoreFieldDesc::Create<float>("max", offsetof(SBindingsOperations_NumberWaveformFunction, m_max)),
			SDataCoreFieldDesc::Create<float>("rangeLow", offsetof(SBindingsOperations_NumberWaveformFunction, m_rangeLow)),
			SDataCoreFieldDesc::Create<float>("rangeHigh", offsetof(SBindingsOperations_NumberWaveformFunction, m_rangeHigh)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBindingsOperations_WaveformShapeBaseDef>>("shape", offsetof(SBindingsOperations_NumberWaveformFunction, m_shape)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberWaveformFunction, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberWaveformFunction));
	}

	float m_frequency = 0.0f;
	float m_offset = 0.0f;
	float m_min = 0.0f;
	float m_max = 0.0f;
	float m_rangeLow = 0.0f;
	float m_rangeHigh = 0.0f;
	DataCoreOptional<SBindingsOperations_WaveformShapeBaseDef> m_shape;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_NumberFunctionDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberFunctionDef()
	{
		m_createdAtRuntime = false;
	}

	explicit SBindingsOperations_NumberFunctionDef(EBindingsNumberFunctionType::Enum functionType)
		: m_functionType(functionType)
	{
		m_createdAtRuntime = true;
		PostLoad();
	}

	virtual ~SBindingsOperations_NumberFunctionDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFunction";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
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
		const float inputVal = args[0].AsNumber();
		float result = 0.0f;
		double intPart = 0.0;

		switch (static_cast<int>(m_functionType))
		{
		case 0:
			result = std::floorf(inputVal);
			break;
		case 1:
			result = std::ceilf(inputVal);
			break;
		case 2:
			result = std::roundf(inputVal);
			break;
		case 3:
			result = static_cast<float>(std::modf(static_cast<double>(inputVal), &intPart));
			break;
		case 4:
			std::modf(static_cast<double>(inputVal), &intPart);
			result = static_cast<float>(intPart);
			break;
		case 5:
			result = std::expf(inputVal);
			break;
		case 6:
			result = std::log10f(inputVal);
			break;
		case 7:
			result = std::sinf(inputVal);
			break;
		case 8:
			result = std::cosf(inputVal);
			break;
		case 9:
			result = std::fabs(inputVal);
			break;
		case 10:
			result = std::tanf(inputVal);
			break;
		case 11:
			result = std::asinf(inputVal);
			break;
		case 12:
			result = std::acosf(inputVal);
			break;
		case 13:
			result = std::atanf(inputVal);
			break;
		case 14:
			result = std::sqrtf(inputVal);
			break;
		case 15:
			result = inputVal * inputVal;
			break;
		case 16:
			result = inputVal * inputVal * inputVal;
			break;
		default:
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[Bindings] Function '%s' not handled", EBindingsNumberFunctionType::FromEnum(m_functionType, "UNDEFINED"));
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
		const char* funcName = EBindingsNumberFunctionType::FromEnum(m_functionType, "UNDEFINED");
		if (funcName != nullptr)
		{
			rNameResult.Format("Function (%s) =", funcName);
			const float outVal = rOutput.AsNumber();
			const float inVal = rArgs[0].AsNumber();
			rTooltipResult.Format("%s(%f) = %f", funcName, inVal, outVal);
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFunctionDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBindingsNumberFunctionType::Enum>("type", offsetof(SBindingsOperations_NumberFunctionDef, m_functionType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberFunctionDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFunctionDef));
	}

	EBindingsNumberFunctionType::Enum m_functionType = static_cast<EBindingsNumberFunctionType::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_NumberClampDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eMinValue = 0,
		eMaxValue = 1,
		eClampValue = 2
	};

	SBindingsOperations_NumberClampDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberClampDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberClamp";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputMinValue.Get());
		m_opTargets.push_back(m_inputMaxValue.Get());
		m_opTargets.push_back(m_input.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(m_minValue),
			SBindingsVariantBase(m_maxValue),
			SBindingsVariantBase(1.0f)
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
		const float minValue = args[eMinValue].AsNumber();
		const float maxValue = args[eMaxValue].AsNumber();
		const float clampValue = args[eClampValue].AsNumber();
		float result = minValue;
		if (minValue <= clampValue)
		{
			result = std::min(clampValue, maxValue);
		}
		output = result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberClampDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			SDataCoreFieldDesc::Create<float>("minValue", offsetof(SBindingsOperations_NumberClampDef, m_minValue)),
			SDataCoreFieldDesc::Create<float>("maxValue", offsetof(SBindingsOperations_NumberClampDef, m_maxValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputMinValue", offsetof(SBindingsOperations_NumberClampDef, m_inputMinValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputMaxValue", offsetof(SBindingsOperations_NumberClampDef, m_inputMaxValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberClampDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 5u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberClampDef));
	}

	float m_minValue = 0.0f;
	float m_maxValue = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputMinValue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputMaxValue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_NumberEaseDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberEaseDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberEaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberEase";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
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
		const float rawT = args[0].AsNumber();
		float clampedT = m_startValue;
		if (m_startValue <= rawT)
		{
			clampedT = std::min(rawT, m_endValue);
		}
		output = UIAnimation::DoEaseFunction<float>(m_curveType, m_startValue, m_endValue, clampedT);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberEaseDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<float>("startValue", offsetof(SBindingsOperations_NumberEaseDef, m_startValue)),
			SDataCoreFieldDesc::Create<float>("endValue", offsetof(SBindingsOperations_NumberEaseDef, m_endValue)),
			SDataCoreFieldDesc::Create<UIAnimation::EEaseType>("type", offsetof(SBindingsOperations_NumberEaseDef, m_curveType)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberEaseDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberEaseDef));
	}

	float m_startValue = 0.0f;
	float m_endValue = 0.0f;
	UIAnimation::EEaseType m_curveType = static_cast<UIAnimation::EEaseType>(0);
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_NumberInterpolateDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eStartValue = 0,
		eEndValue = 1,
		eProgress = 2
	};

	SBindingsOperations_NumberInterpolateDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberInterpolateDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberInterpolate";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputStartValue.Get());
		m_opTargets.push_back(m_inputEndValue.Get());
		m_opTargets.push_back(m_input.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(m_startValue),
			SBindingsVariantBase(m_endValue),
			SBindingsVariantBase(1.0f)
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
		const float startValue = args[eStartValue].AsNumber();
		const float endValue = args[eEndValue].AsNumber();
		const float rawProgress = args[eProgress].AsNumber();
		float progress = 0.0f;
		if (0.0f <= rawProgress)
		{
			progress = std::min(rawProgress, 1.0f);
		}

		if (m_interpolationType.IsValid())
		{
			output = m_interpolationType->GetValue(startValue, endValue, progress);
		}
		else
		{
			output = (endValue - startValue) * progress + startValue;
		}
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		rNameResult.assign("Number Interpolate =");
		const float outVal = rOutput.AsNumber();
		const float progressVal = rArgs[eProgress].AsNumber();
		const float endVal = rArgs[eEndValue].AsNumber();
		const float startVal = rArgs[eStartValue].AsNumber();
		rTooltipResult.Format("interpolate(startValue=%f, endValue=%f, progress=%f) = %f", startVal, endVal, progressVal, outVal);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberInterpolateDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef>>("interpolationType", offsetof(SBindingsOperations_NumberInterpolateDef, m_interpolationType)),
			SDataCoreFieldDesc::Create<float>("startValue", offsetof(SBindingsOperations_NumberInterpolateDef, m_startValue)),
			SDataCoreFieldDesc::Create<float>("endValue", offsetof(SBindingsOperations_NumberInterpolateDef, m_endValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputStartValue", offsetof(SBindingsOperations_NumberInterpolateDef, m_inputStartValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputEndValue", offsetof(SBindingsOperations_NumberInterpolateDef, m_inputEndValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberInterpolateDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberInterpolateDef));
	}

	DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef> m_interpolationType;
	float m_startValue = 0.0f;
	float m_endValue = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputStartValue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputEndValue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_NumberRoundDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberRoundDef()
	{
		m_createdAtRuntime = false;
	}

	explicit SBindingsOperations_NumberRoundDef(uint8 amount)
		: m_amount(amount)
	{
		m_createdAtRuntime = true;
		PostLoad();
	}

	virtual ~SBindingsOperations_NumberRoundDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberRound";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.Get());
		m_scaler = std::powf(10.0f, static_cast<float>(m_amount));
	}

	virtual void OnPostLoad() override
	{
		m_scaler = std::powf(10.0f, static_cast<float>(m_amount));
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		if (std::fabs(m_scaler) > FLT_EPSILON)
		{
			output = std::roundf(args[0].AsNumber() * m_scaler) / m_scaler;
		}
		else
		{
			output = 0.0f;
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberRoundDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<uint8>("amount", offsetof(SBindingsOperations_NumberRoundDef, m_amount)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberRoundDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberRoundDef));
	}

	uint8 m_amount = 0;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	float m_scaler = 0.0f;
};

struct SBindingsOperations_NumberCurveDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberCurveDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberCurveDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberCurve";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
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
		output = m_curve.GetY(args[0].AsNumber());
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberCurveDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<SBezierCurveDef>("curve", offsetof(SBindingsOperations_NumberCurveDef, m_curve)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberCurveDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberCurveDef));
	}

	SBezierCurveDef m_curve;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_NumberAtan2Def : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eInputY = 0,
		eInputX = 1
	};

	SBindingsOperations_NumberAtan2Def()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberAtan2Def() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberAtan2";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(2);
		m_opTargets.push_back(m_inputY.Get());
		m_opTargets.push_back(m_inputX.Get());

		const std::array<SBindingsVariantBase, 2> initialValues =
		{
			SBindingsVariantBase(0.0f),
			SBindingsVariantBase(0.0f)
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
		const float y = args[eInputY].AsNumber();
		const float x = args[eInputX].AsNumber();
		if (std::fabs(y) <= FLT_EPSILON && std::fabs(x) <= FLT_EPSILON)
		{
			output = 0.0f;
		}
		else
		{
			output = (std::atan2f(y, x) * 180.0f) / gf_PI;
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberAtan2Def> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputY", offsetof(SBindingsOperations_NumberAtan2Def, m_inputY)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputX", offsetof(SBindingsOperations_NumberAtan2Def, m_inputX)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberAtan2Def));
	}

	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputY;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputX;
	std::array<SBindingsVariantVariable, 2> m_values;
};

struct SBindingsOperations_NumberFromBooleanDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eInputTrue = 0,
		eInputFalse = 1,
		eInputBool = 2
	};

	SBindingsOperations_NumberFromBooleanDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberFromBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFromBoolean";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputTrue.Get());
		m_opTargets.push_back(m_inputFalse.Get());
		m_opTargets.push_back(m_input.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(m_isTrue),
			SBindingsVariantBase(m_isFalse),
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
		output = args[resultIndex].AsNumber();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFromBooleanDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			SDataCoreFieldDesc::Create<float>("isTrue", offsetof(SBindingsOperations_NumberFromBooleanDef, m_isTrue)),
			SDataCoreFieldDesc::Create<float>("isFalse", offsetof(SBindingsOperations_NumberFromBooleanDef, m_isFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputTrue", offsetof(SBindingsOperations_NumberFromBooleanDef, m_inputTrue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputFalse", offsetof(SBindingsOperations_NumberFromBooleanDef, m_inputFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperations_NumberFromBooleanDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 5u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFromBooleanDef));
	}

	float m_isTrue = 0.0f;
	float m_isFalse = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputTrue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_BindingsNumberFromIntegerDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_BindingsNumberFromIntegerDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_BindingsNumberFromIntegerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFromInteger";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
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
		const int64 intVal = args[0].AsInteger();
		if (m_asSeconds)
		{
			const CTimeValue timeVal(intVal);
			output = static_cast<float>(timeVal.GetSecondsAsDouble());
		}
		else
		{
			output = static_cast<float>(intVal);
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BindingsNumberFromIntegerDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<bool>("asSeconds", offsetof(SBindingsOperations_BindingsNumberFromIntegerDef, m_asSeconds)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_BindingsNumberFromIntegerDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_BindingsNumberFromIntegerDef));
	}

	bool m_asSeconds = false;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_NumberFromIntegerSwitchDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eTA_Input = 0
	};

	SBindingsOperations_NumberFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberFromIntegerSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFromIntegerSwitch";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_pairs.size() + 2);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_defaultOverride.Get());
		for (const SBindingsOperations_IntegerNumberPairDef& pair : m_pairs)
		{
			m_opTargets.push_back(pair.m_secondOverride.Get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = 0.0f;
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
		const int64 key = args[0].AsInteger();
		size_t valueIndex = 2;
		for (const SBindingsOperations_IntegerNumberPairDef& pair : m_pairs)
		{
			if (key == pair.m_first)
			{
				output = args[valueIndex].AsNumber();
				return;
			}
			++valueIndex;
		}
		output = args[1].AsNumber();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFromIntegerSwitchDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("defaultOverride", offsetof(SBindingsOperations_NumberFromIntegerSwitchDef, m_defaultOverride)),
			SDataCoreFieldDesc::Create<float>("defaultValue", offsetof(SBindingsOperations_NumberFromIntegerSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_IntegerNumberPairDef>>("values", offsetof(SBindingsOperations_NumberFromIntegerSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_NumberFromIntegerSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFromIntegerSwitchDef));
	}

	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_defaultOverride;
	float m_defaultValue = 0.0f;
	DataCoreArray<SBindingsOperations_IntegerNumberPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_NumberFromTagSwitchDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eTA_Input = 0
	};

	SBindingsOperations_NumberFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberFromTagSwitchDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFromTagSwitch";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(m_pairs.size() + 2);
		m_opTargets.push_back(m_input.Get());
		m_opTargets.push_back(m_defaultOverride.Get());
		for (const SBindingsOperations_TagNumberPairDef& pair : m_pairs)
		{
			m_opTargets.push_back(pair.m_secondOverride.Get());
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value = 0.0f;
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
		output = args[1].AsNumber();

		const CryStringT<char>& tagGuidString = args[0].AsString();
		CryGUID targetGuid = CryGUID::Null();
		if (CryGUID::IsValidGUIDFormat(tagGuidString.c_str()))
		{
			targetGuid = CryGUID::Construct(tagGuidString.c_str());
		}

		if (targetGuid != CryGUID::Null() && (targetGuid.hipart != static_cast<uint64>(-1) || targetGuid.lopart != static_cast<uint64>(-1)))
		{
			size_t valueIndex = 2;
			for (const SBindingsOperations_TagNumberPairDef& pair : m_pairs)
			{
				if (targetGuid == pair.m_first.GetGUID())
				{
					output = args[valueIndex].AsNumber();
					return;
				}
				++valueIndex;
			}
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFromTagSwitchDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("defaultOverride", offsetof(SBindingsOperations_NumberFromTagSwitchDef, m_defaultOverride)),
			SDataCoreFieldDesc::Create<float>("defaultValue", offsetof(SBindingsOperations_NumberFromTagSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_TagNumberPairDef>>("values", offsetof(SBindingsOperations_NumberFromTagSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_NumberFromTagSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFromTagSwitchDef));
	}

	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_defaultOverride;
	float m_defaultValue = 0.0f;
	DataCoreArray<SBindingsOperations_TagNumberPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_NumberProgressDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eStart = 0,
		eEnd = 1,
		eCurrent = 2
	};

	SBindingsOperations_NumberProgressDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberProgressDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberProgress";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputStart.Get());
		m_opTargets.push_back(m_inputEnd.Get());
		m_opTargets.push_back(m_inputCurrent.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(m_startValue),
			SBindingsVariantBase(m_endValue),
			SBindingsVariantBase(0.0f)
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
		const float startVal = args[eStart].AsNumber();
		const float endVal = args[eEnd].AsNumber();
		const float currentVal = args[eCurrent].AsNumber();
		const float diff = endVal - startVal;

		float result = (m_progressType == EBindingsProgressType::Percent) ? 100.0f : 1.0f;
		if (std::fabs(diff) > FLT_EPSILON)
		{
			const float rawRatio = (currentVal - startVal) / diff;
			result = (0.0f <= rawRatio) ? std::min(rawRatio, 1.0f) : 0.0f;
			if (m_progressType == EBindingsProgressType::Percent)
			{
				result *= 100.0f;
			}
		}
		output = result;
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		const char* typeName = "UNDEFINED";
		if (m_progressType == EBindingsProgressType::Ratio)
		{
			typeName = "Ratio";
		}
		else if (m_progressType == EBindingsProgressType::Percent)
		{
			typeName = "Percent";
		}

		rNameResult.Format("Number Progress (%s) =", typeName);
		const float outVal = rOutput.AsNumber();
		const float currentVal = rArgs[eCurrent].AsNumber();
		const float endVal = rArgs[eEnd].AsNumber();
		const float startVal = rArgs[eStart].AsNumber();
		rTooltipResult.Format("progress(%s): start=%f end=%f current=%f = %f", typeName, startVal, endVal, currentVal, outVal);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberProgressDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<EBindingsProgressType::Enum>("progressType", offsetof(SBindingsOperations_NumberProgressDef, m_progressType)),
			SDataCoreFieldDesc::Create<float>("startValue", offsetof(SBindingsOperations_NumberProgressDef, m_startValue)),
			SDataCoreFieldDesc::Create<float>("endValue", offsetof(SBindingsOperations_NumberProgressDef, m_endValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputStart", offsetof(SBindingsOperations_NumberProgressDef, m_inputStart)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputEnd", offsetof(SBindingsOperations_NumberProgressDef, m_inputEnd)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("currentInput", offsetof(SBindingsOperations_NumberProgressDef, m_inputCurrent)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberProgressDef));
	}

	EBindingsProgressType::Enum m_progressType = static_cast<EBindingsProgressType::Enum>(0);
	float m_startValue = 0.0f;
	float m_endValue = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputStart;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputEnd;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputCurrent;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_NumberFromIntegerProgressDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eStart = 0,
		eEnd = 1,
		eCurrent = 2
	};

	SBindingsOperations_NumberFromIntegerProgressDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberFromIntegerProgressDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFromIntegerProgress";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputStart.Get());
		m_opTargets.push_back(m_inputEnd.Get());
		m_opTargets.push_back(m_inputCurrent.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(m_startValue),
			SBindingsVariantBase(m_endValue),
			SBindingsVariantBase(static_cast<int64>(0))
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
		const int64 startVal = args[eStart].AsInteger();
		const int64 endVal = args[eEnd].AsInteger();
		const int64 currentVal = args[eCurrent].AsInteger();
		const double diff = static_cast<double>(endVal - startVal);

		float result = (m_progressType == EBindingsProgressType::Percent) ? 100.0f : 1.0f;
		if (std::fabs(diff) > DBL_EPSILON)
		{
			const double rawRatio = static_cast<double>(currentVal - startVal) / diff;
			double clampedRatio = 0.0;
			if (0.0 <= rawRatio)
			{
				clampedRatio = std::min(rawRatio, 1.0);
			}
			result = static_cast<float>(clampedRatio);
			if (m_progressType == EBindingsProgressType::Percent)
			{
				result *= 100.0f;
			}
		}
		output = result;
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		const char* typeName = "UNDEFINED";
		if (m_progressType == EBindingsProgressType::Ratio)
		{
			typeName = "Ratio";
		}
		else if (m_progressType == EBindingsProgressType::Percent)
		{
			typeName = "Percent";
		}

		rNameResult.Format("Integer Progress (%s) =", typeName);
		const float outVal = rOutput.AsNumber();
		const int64 currentVal = rArgs[eCurrent].AsInteger();
		const int64 endVal = rArgs[eEnd].AsInteger();
		const int64 startVal = rArgs[eStart].AsInteger();
		rTooltipResult.Format("progress(%s): start=%lli end=%lli current=%lli = %f", typeName, startVal, endVal, currentVal, outVal);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFromIntegerProgressDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<EBindingsProgressType::Enum>("progressType", offsetof(SBindingsOperations_NumberFromIntegerProgressDef, m_progressType)),
			SDataCoreFieldDesc::Create<int64>("startValue", offsetof(SBindingsOperations_NumberFromIntegerProgressDef, m_startValue)),
			SDataCoreFieldDesc::Create<int64>("endValue", offsetof(SBindingsOperations_NumberFromIntegerProgressDef, m_endValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputStart", offsetof(SBindingsOperations_NumberFromIntegerProgressDef, m_inputStart)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputEnd", offsetof(SBindingsOperations_NumberFromIntegerProgressDef, m_inputEnd)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("currentInput", offsetof(SBindingsOperations_NumberFromIntegerProgressDef, m_inputCurrent)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFromIntegerProgressDef));
	}

	EBindingsProgressType::Enum m_progressType = static_cast<EBindingsProgressType::Enum>(0);
	int64 m_startValue = 0;
	int64 m_endValue = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputStart;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputEnd;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputCurrent;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_NumberFromIntegerTimestampArithmeticDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eTimestampA = 0,
		eOffset = 1,
		eTimestampB = 2
	};

	SBindingsOperations_NumberFromIntegerTimestampArithmeticDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberFromIntegerTimestampArithmeticDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberFromIntegerTimestampArithmetic";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(3);
		m_opTargets.push_back(m_inputTimestampA.Get());
		m_opTargets.push_back(m_inputOffsetA.Get());
		m_opTargets.push_back(m_inputTimestampB.Get());

		const std::array<SBindingsVariantBase, 3> initialValues =
		{
			SBindingsVariantBase(static_cast<int64>(0)),
			SBindingsVariantBase(m_valueOffsetA),
			SBindingsVariantBase(static_cast<int64>(0))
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
		const CTimeValue timeA(args[eTimestampA].AsInteger());
		const CTimeValue timeB(args[eTimestampB].AsInteger());
		const CTimeValue offsetTime(static_cast<int64>(static_cast<double>(args[eOffset].AsNumber()) * 10000000.0));
		const CTimeValue adjustedA = timeA + offsetTime;
		output = static_cast<float>((adjustedA - timeB).GetSecondsAsDouble());
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		rNameResult.assign("Integer Timestamp Arithmetic =");
		const float outVal = rOutput.AsNumber();
		const int64 timeB = rArgs[eTimestampB].AsInteger();
		const float offsetVal = rArgs[eOffset].AsNumber();
		const int64 timeA = rArgs[eTimestampA].AsInteger();
		rTooltipResult.Format("(A(%lli) + offset(%f)s) - B(%lli) = %fs", timeA, offsetVal, timeB, outVal);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFromIntegerTimestampArithmeticDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("timestampA", offsetof(SBindingsOperations_NumberFromIntegerTimestampArithmeticDef, m_inputTimestampA)),
			SDataCoreFieldDesc::Create<float>("offsetValueA", offsetof(SBindingsOperations_NumberFromIntegerTimestampArithmeticDef, m_valueOffsetA)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("offsetInputA", offsetof(SBindingsOperations_NumberFromIntegerTimestampArithmeticDef, m_inputOffsetA)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("timestampB", offsetof(SBindingsOperations_NumberFromIntegerTimestampArithmeticDef, m_inputTimestampB)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFromIntegerTimestampArithmeticDef));
	}

	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputTimestampA;
	float m_valueOffsetA = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputOffsetA;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputTimestampB;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBindingsOperations_NumberRangeRemapDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eInput = 0
	};

	SBindingsOperations_NumberRangeRemapDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberRangeRemapDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberRangeRemap";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(1);
		m_opTargets.push_back(m_inputValue.Get());

		const SBindingsVariantBase defaultVal(1.0f);
		m_values[0].CopyValue(defaultVal);
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value.CopyValue(m_values[0]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const float inputVal = args[eInput].AsNumber();
		const float inSpan = m_rangeInB - m_rangeInA;
		if (std::fabs(inSpan) > FLT_EPSILON)
		{
			const float normalized = (inputVal - m_rangeInA) / inSpan;
			float remapped = normalized * (m_rangeOutB - m_rangeOutA) + m_rangeOutA;
			if (m_clampOutput)
			{
				const float outMin = std::min(m_rangeOutA, m_rangeOutB);
				const float outMax = std::max(m_rangeOutA, m_rangeOutB);
				remapped = std::clamp(remapped, outMin, outMax);
			}
			output = remapped;
		}
		else
		{
			output = (m_rangeOutB + m_rangeOutA) * 0.5f;
		}
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		rNameResult.assign("Number Remapping Range =");
		const float outVal = rOutput.AsNumber();
		const char* clampedStr = m_clampOutput ? " (clamped)" : "";
		const float inVal = rArgs[eInput].AsNumber();
		rTooltipResult.Format("remap(%f): [%f, %f] -> [%f, %f]%s = %f", inVal, m_rangeInA, m_rangeInB, m_rangeOutA, m_rangeOutB, clampedStr, outVal);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberRangeRemapDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<float>("rangeInA", offsetof(SBindingsOperations_NumberRangeRemapDef, m_rangeInA)),
			SDataCoreFieldDesc::Create<float>("rangeInB", offsetof(SBindingsOperations_NumberRangeRemapDef, m_rangeInB)),
			SDataCoreFieldDesc::Create<float>("rangeOutA", offsetof(SBindingsOperations_NumberRangeRemapDef, m_rangeOutA)),
			SDataCoreFieldDesc::Create<float>("rangeOutB", offsetof(SBindingsOperations_NumberRangeRemapDef, m_rangeOutB)),
			SDataCoreFieldDesc::Create<bool>("clampOutput", offsetof(SBindingsOperations_NumberRangeRemapDef, m_clampOutput)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberRangeRemapDef, m_inputValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberRangeRemapDef));
	}

	float m_rangeInA = 0.0f;
	float m_rangeInB = 0.0f;
	float m_rangeOutA = 0.0f;
	float m_rangeOutB = 0.0f;
	bool m_clampOutput = false;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputValue;
	std::array<SBindingsVariantVariable, 1> m_values;
};

struct SBindingsOperations_NumberBoxFalloffDef : public SBindingsOperations_NumberBaseDef
{
	enum ETargetArgs : int
	{
		eInput = 0
	};

	SBindingsOperations_NumberBoxFalloffDef()
	{
		m_createdAtRuntime = false;
	}

	virtual ~SBindingsOperations_NumberBoxFalloffDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberBoxFalloff";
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
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(1);
		m_opTargets.push_back(m_inputValue.Get());

		const SBindingsVariantBase defaultVal(0.0f);
		m_values[0].CopyValue(defaultVal);
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index == 0)
		{
			value.CopyValue(m_values[0]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const float inputVal = args[eInput].AsNumber();
		const float distFromCenter = std::fabs(inputVal - m_center);
		const float innerHalf = std::max(0.0f, m_innerBoxSize) * 0.5f;
		const float outerHalf = std::max(innerHalf, m_outerBoxSize) * 0.5f;
		const float falloffWidth = outerHalf - innerHalf;

		float edgeAlpha = 0.0f;
		if (std::fabs(falloffWidth) > FLT_EPSILON)
		{
			const float normalized = (distFromCenter - innerHalf) / falloffWidth;
			const float clamped = (0.0f <= normalized) ? std::min(normalized, 1.0f) : 0.0f;
			edgeAlpha = 1.0f - clamped;
		}
		else
		{
			edgeAlpha = (distFromCenter <= innerHalf) ? 1.0f : 0.0f;
		}

		output = edgeAlpha;
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const override
	{
		rNameResult.assign("Number Box Falloff =");
		const float outVal = rOutput.AsNumber();
		const float inVal = rArgs[eInput].AsNumber();
		rTooltipResult.Format(
			"edgeAlpha: input=%f center=%f innerBoxSize=%f outerBoxSize=%f = %f",
			inVal,
			m_center,
			m_innerBoxSize,
			m_outerBoxSize,
			outVal);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberBoxFalloffDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<float>("center", offsetof(SBindingsOperations_NumberBoxFalloffDef, m_center)),
			SDataCoreFieldDesc::Create<float>("innerBoxSize", offsetof(SBindingsOperations_NumberBoxFalloffDef, m_innerBoxSize)),
			SDataCoreFieldDesc::Create<float>("outerBoxSize", offsetof(SBindingsOperations_NumberBoxFalloffDef, m_outerBoxSize)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberBoxFalloffDef, m_inputValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_NumberBoxFalloffDef));
	}

	float m_center = 0.0f;
	float m_innerBoxSize = 0.0f;
	float m_outerBoxSize = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputValue;
	std::array<SBindingsVariantVariable, 1> m_values;
};

class BindingsOperationsNumber_def_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();

		SBindingsOperations_IntegerNumberPairDef::Register("BuildingBlocks_IntegerNumberPair", pDC, false);
		SBindingsOperations_TagNumberPairDef::Register("BuildingBlocks_TagNumberPair", pDC, false);
		SBindingsOperations_WaveformShapeBaseDef::Register("BindingsOperations_WaveformShapeBase", pDC, false);
		SBindingsOperations_WaveformShapeSineDef::Register("BindingsOperations_WaveformShapeSine", pDC, false);
		SBindingsOperations_WaveformShapeTriangleDef::Register("BindingsOperations_WaveformShapeTriangle", pDC, false);
		SBindingsOperations_WaveformShapeSquareDef::Register("BindingsOperations_WaveformShapeSquare", pDC, false);
		SBindingsOperations_WaveformShapeSawtoothDef::Register("BindingsOperations_WaveformShapeSawtooth", pDC, false);
		SBindingsOperations_WaveformShapeRandomDef::Register("BindingsOperations_WaveformShapeRandom", pDC, false);
		SBindingsOperations_NumberArithmaticDef::Register("BuildingBlocks_BindingsNumberArithmatic", pDC, true);
		SBindingsOperations_NumberArithmeticMultiDef::Register("BuildingBlocks_BindingsNumberArithmeticMulti", pDC, true);
		SBindingsOperations_NumberWaveformFunction::Register("BuildingBlocks_BindingsNumberWaveform", pDC, true);
		SBindingsOperations_NumberFunctionDef::Register("BuildingBlocks_BindingsNumberFunction", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_NumberClampDef>(true);
		SBindingsOperations_NumberEaseDef::Register("BuildingBlocks_BindingsNumberEase", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_NumberInterpolateDef>(true);
		SBindingsOperations_NumberRoundDef::Register("BuildingBlocks_BindingsNumberRound", pDC, true);
		SBindingsOperations_NumberCurveDef::Register("BuildingBlocks_BindingsNumberCurve", pDC, true);
		SBindingsOperations_NumberAtan2Def::Register("BuildingBlocks_BindingsNumberAtan2", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_NumberFromBooleanDef>(true);
		SBindingsOperations_BindingsNumberFromIntegerDef::Register("BuildingBlocks_BindingsNumberFromInteger", pDC, true);
		SBindingsOperations_NumberFromIntegerSwitchDef::Register("BuildingBlocks_BindingsNumberFromIntegerSwitch", pDC, true);
		SBindingsOperations_NumberFromTagSwitchDef::Register("BuildingBlocks_BindingsNumberFromTagSwitch", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_NumberProgressDef>(true);
		RegisterDataCoreStructure<SBindingsOperations_NumberFromIntegerProgressDef>(true);
		SBindingsOperations_NumberFromIntegerTimestampArithmeticDef::Register("BuildingBlocks_BindingsNumberFromIntegerTimestampArithmetic", pDC, true);
		RegisterDataCoreStructure<SBindingsOperations_NumberRangeRemapDef>(true);
		SBindingsOperations_NumberBoxFalloffDef::Register("BuildingBlocks_BindingsNumberBoxFalloff", pDC, true);
	}
};

static BindingsOperationsNumber_def_AutoRegister s__BindingsOperationsNumber_def_AutoRegister;

IBindingsNode* ConstructBindingsOp_NumberArithmatic(EBindingsArithmeticType::Enum type, double amount)
{
	SBindingsOperations_NumberArithmaticDef* pOpDef = new SBindingsOperations_NumberArithmaticDef(type, amount);
	return pOpDef->CreateOperation(CBindingsURL(), nullptr);
}

IBindingsNode* ConstructBindingsOp_NumberRound(uint8 amount)
{
	SBindingsOperations_NumberRoundDef* pOpDef = new SBindingsOperations_NumberRoundDef(amount);
	return pOpDef->CreateOperation(CBindingsURL(), nullptr);
}

IBindingsNode* ConstructBindingsOp_NumberFunction(EBindingsNumberFunctionType::Enum functionType)
{
	SBindingsOperations_NumberFunctionDef* pOpDef = new SBindingsOperations_NumberFunctionDef(functionType);
	return pOpDef->CreateOperation(CBindingsURL(), nullptr);
}
