#pragma once

#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <cstddef>
#include <vector>

struct SBuildingBlocks_FieldModifierBaseDef;
struct SBuildingBlocks_TimelineDef;
struct SBuildingBlocks_TimingFunctionBaseDef;

template <typename T>
struct SBuildingBlocks_FieldAnimationKeyframeData
{
	const SBuildingBlocks_TimingFunctionBaseDef* m_pTimingFunction;
	T m_value;
	float m_percent;
};

template <typename T>
struct SBuildingBlocks_FieldAnimationData
{
	~SBuildingBlocks_FieldAnimationData()
	{
		for (SBuildingBlocks_FieldAnimationKeyframeData<T>* pKeyframeData : m_keyframeData)
		{
			delete pKeyframeData;
		}
		m_keyframeData.clear();
	}

	std::vector<SBuildingBlocks_FieldAnimationKeyframeData<T>*> m_keyframeData;
};

struct SBuildingBlocks_KeyframeModifierDataDef : public IDataCoreStructure
{
	DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef> m_timingFunction;
	DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef> m_modifier;

	static const char* TypeName()
	{
		return "BuildingBlocks_KeyframeModifierData";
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

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_KeyframeModifierDataDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef>>("timingFunction", offsetof(SBuildingBlocks_KeyframeModifierDataDef, m_timingFunction)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>("modifier", offsetof(SBuildingBlocks_KeyframeModifierDataDef, m_modifier)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			nullptr,
			doPostLoad,
			sizeof(SBuildingBlocks_KeyframeModifierDataDef));
	}
};

struct SBuildingBlocks_KeyframeDef : public IDataCoreStructure
{
	float m_percent = 0.0f;
	DataCoreArray<SBuildingBlocks_KeyframeModifierDataDef> m_modifiers;

	static const char* TypeName()
	{
		return "BuildingBlocks_Keyframe";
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

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_KeyframeDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<float>("percent", offsetof(SBuildingBlocks_KeyframeDef, m_percent)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_KeyframeModifierDataDef>>("modifiers", offsetof(SBuildingBlocks_KeyframeDef, m_modifiers)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			nullptr,
			doPostLoad,
			sizeof(SBuildingBlocks_KeyframeDef));
	}
};

struct SBuildingBlocks_TimelineTypeBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_TimelineTypeBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TimelineTypeBase";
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

	virtual const DataCoreArray<SBuildingBlocks_KeyframeDef>* GetKeyframes() const
	{
		return nullptr;
	}

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimelineTypeBaseDef> creator;
		static SDataCoreFieldDesc defs;
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			&defs,
			0u,
			nullptr,
			doPostLoad,
			sizeof(SBuildingBlocks_TimelineTypeBaseDef));
	}
};

struct SBuildingBlocks_TimelineTypeReferenceDef : public SBuildingBlocks_TimelineTypeBaseDef
{
	DataCoreRecordRef<SBuildingBlocks_TimelineDef> m_timelineRecord;

	static const char* TypeName()
	{
		return "BuildingBlocks_TimelineTypeReference";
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
		return SBuildingBlocks_TimelineTypeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TimelineTypeBaseDef::TypeNameHash();
	}

	virtual const DataCoreArray<SBuildingBlocks_KeyframeDef>* GetKeyframes() const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimelineTypeReferenceDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_TimelineDef>>("timelineRecord", offsetof(SBuildingBlocks_TimelineTypeReferenceDef, m_timelineRecord)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TimelineTypeBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TimelineTypeReferenceDef));
	}
};

struct SBuildingBlocks_TimelineTypeEmbeddedDef : public SBuildingBlocks_TimelineTypeBaseDef
{
	DataCoreArray<SBuildingBlocks_KeyframeDef> m_keyframes;

	static const char* TypeName()
	{
		return "BuildingBlocks_TimelineTypeEmbedded";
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
		return SBuildingBlocks_TimelineTypeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TimelineTypeBaseDef::TypeNameHash();
	}

	virtual const DataCoreArray<SBuildingBlocks_KeyframeDef>* GetKeyframes() const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimelineTypeEmbeddedDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_KeyframeDef>>("keyframes", offsetof(SBuildingBlocks_TimelineTypeEmbeddedDef, m_keyframes)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TimelineTypeBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TimelineTypeEmbeddedDef));
	}
};

struct SBuildingBlocks_TimelineDef : public IDataCoreStructure
{
	SBuildingBlocks_TimelineTypeEmbeddedDef m_timeline;

	static const char* TypeName()
	{
		return "BuildingBlocks_Timeline";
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

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TimelineDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_TimelineTypeEmbeddedDef>("timeline", offsetof(SBuildingBlocks_TimelineDef, m_timeline)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			nullptr,
			doPostLoad,
			sizeof(SBuildingBlocks_TimelineDef));
	}
};
