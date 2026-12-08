#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsEnums.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/IDataCore.h>
#include <array>
#include <cstddef>

class CBuildingBlocks_SceneNode;
struct SBuildingBlocks_FieldStyleData;
struct SBuildingBlocks_TimingFunctionBaseDef;

struct SBuildingBlocks_FieldTransitionBaseDef : public IDataCoreStructure
{
	float m_duration = 0.0f;
	float m_delay = 0.0f;
	float m_delayRandomRange = 0.0f;
	bool m_tscaleIndependent = false;
	DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef> m_timingFunction;

	virtual ~SBuildingBlocks_FieldTransitionBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldTransitionBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldTransitionBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldTransitionBase";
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

	virtual void PostLoad() override {}
	virtual void ApplyTransition(CBuildingBlocks_SceneNode& rSceneNode) const {}
	virtual void InitializeTransition(CBuildingBlocks_SceneNode& rSceneNode) const {}

	virtual EBindingsVariantType GetType() const
	{
		return static_cast<EBindingsVariantType>(0);
	}

	virtual void AddToNumberFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 147>& rFieldArray, uint16 priority) const {}
	virtual void AddToColorFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 27>& rFieldArray, uint16 priority) const {}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldTransitionBaseDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<float>("duration", offsetof(SBuildingBlocks_FieldTransitionBaseDef, m_duration)),
			SDataCoreFieldDesc::Create<float>("delay", offsetof(SBuildingBlocks_FieldTransitionBaseDef, m_delay)),
			SDataCoreFieldDesc::Create<float>("delayRandomRange", offsetof(SBuildingBlocks_FieldTransitionBaseDef, m_delayRandomRange)),
			SDataCoreFieldDesc::Create<bool>("timescaleIndependent", offsetof(SBuildingBlocks_FieldTransitionBaseDef, m_tscaleIndependent)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef>>("timingFunction", offsetof(SBuildingBlocks_FieldTransitionBaseDef, m_timingFunction)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 5u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_FieldTransitionBaseDef));
	}
};

struct SBuildingBlocks_FieldTransitionNumberDef : public SBuildingBlocks_FieldTransitionBaseDef
{
	EBuildingBlocksNumberField::Enum m_field;

	virtual ~SBuildingBlocks_FieldTransitionNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldTransitionNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldTransitionNumber").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldTransitionNumber";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldTransitionBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldTransitionBaseDef::TypeNameHash();
	}

	virtual void ApplyTransition(CBuildingBlocks_SceneNode& rSceneNode) const override;
	virtual void InitializeTransition(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Number;
	}

	virtual void AddToNumberFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 147>& rFieldArray, uint16 priority) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldTransitionNumberDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksNumberField::Enum>("field", offsetof(SBuildingBlocks_FieldTransitionNumberDef, m_field)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldTransitionBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldTransitionNumberDef));
	}
};

struct SBuildingBlocks_FieldTransitionColorDef : public SBuildingBlocks_FieldTransitionBaseDef
{
	EBuildingBlocksColorField::Enum m_field;

	virtual ~SBuildingBlocks_FieldTransitionColorDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldTransitionColor";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldTransitionColor").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldTransitionColor";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldTransitionBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldTransitionBaseDef::TypeNameHash();
	}

	virtual void ApplyTransition(CBuildingBlocks_SceneNode& rSceneNode) const override;
	virtual void InitializeTransition(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Color;
	}

	virtual void AddToColorFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 27>& rFieldArray, uint16 priority) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldTransitionColorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksColorField::Enum>("field", offsetof(SBuildingBlocks_FieldTransitionColorDef, m_field)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldTransitionBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldTransitionColorDef));
	}
};
