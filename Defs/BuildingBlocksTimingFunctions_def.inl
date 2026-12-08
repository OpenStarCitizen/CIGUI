#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/BezierCurve.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <ICIGUI/UIAnimation.h>
#include <cstddef>

struct SBezierCurveRecord;

struct SBuildingBlocks_TimingFunctionBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_TimingFunctionBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TimingFunctionBase";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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

	virtual float GetValue(float startValue, float endValue, float progress) const;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimingFunctionBaseDef> creator;
		static SDataCoreFieldDesc defs;
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			&defs,
			0u,
			nullptr,
			doPostLoad,
			sizeof(SBuildingBlocks_TimingFunctionBaseDef));
	}
};

struct SBuildingBlocks_TimingFunctionPresetDef : public SBuildingBlocks_TimingFunctionBaseDef
{
	UIAnimation::EEaseType m_preset = static_cast<UIAnimation::EEaseType>(0);

	static const char* TypeName()
	{
		return "BuildingBlocks_TimingFunctionPreset";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return SBuildingBlocks_TimingFunctionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TimingFunctionBaseDef::TypeNameHash();
	}

	virtual float GetValue(float startValue, float endValue, float progress) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimingFunctionPresetDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<UIAnimation::EEaseType>("preset", offsetof(SBuildingBlocks_TimingFunctionPresetDef, m_preset)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TimingFunctionBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TimingFunctionPresetDef));
	}
};

struct SBuildingBlocks_TimingFunctionCurveRecordDef : public SBuildingBlocks_TimingFunctionBaseDef
{
	DataCoreRecordRef<SBezierCurveRecord> m_curveRecord;

	static const char* TypeName()
	{
		return "BuildingBlocks_TimingFunctionCurveRecord";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return SBuildingBlocks_TimingFunctionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TimingFunctionBaseDef::TypeNameHash();
	}

	virtual float GetValue(float startValue, float endValue, float progress) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimingFunctionCurveRecordDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBezierCurveRecord>>("curveRecord", offsetof(SBuildingBlocks_TimingFunctionCurveRecordDef, m_curveRecord)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TimingFunctionBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TimingFunctionCurveRecordDef));
	}
};

struct SBuildingBlocks_TimingFunctionCustomCurveDef : public SBuildingBlocks_TimingFunctionBaseDef
{
	SBezierCurveDef m_curve;

	static const char* TypeName()
	{
		return "BuildingBlocks_TimingFunctionCustomCurve";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return SBuildingBlocks_TimingFunctionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TimingFunctionBaseDef::TypeNameHash();
	}

	virtual float GetValue(float startValue, float endValue, float progress) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimingFunctionCustomCurveDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<SBezierCurveDef>("curve", offsetof(SBuildingBlocks_TimingFunctionCustomCurveDef, m_curve)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TimingFunctionBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TimingFunctionCustomCurveDef));
	}
};

struct SBuildingBlocks_TimingFunctionStepsDef : public SBuildingBlocks_TimingFunctionBaseDef
{
	uint8 m_numSteps = 0;
	EBuildingBlocks_JumpTerm::Enum m_jumpTerm = static_cast<EBuildingBlocks_JumpTerm::Enum>(0);

	static const char* TypeName()
	{
		return "BuildingBlocks_TimingFunctionSteps";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return SBuildingBlocks_TimingFunctionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TimingFunctionBaseDef::TypeNameHash();
	}

	virtual float GetValue(float startValue, float endValue, float progress) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimingFunctionStepsDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<uint8>("numSteps", offsetof(SBuildingBlocks_TimingFunctionStepsDef, m_numSteps)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_JumpTerm::Enum>("jumpTerm", offsetof(SBuildingBlocks_TimingFunctionStepsDef, m_jumpTerm)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TimingFunctionBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TimingFunctionStepsDef));
	}
};
