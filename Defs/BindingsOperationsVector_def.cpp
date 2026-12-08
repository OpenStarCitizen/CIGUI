#include "StdAfx.h"

#include "Defs/BindingsOperationsTypeBases_def.inl"
#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Math.h>
#include <cstddef>
#include <vector>

struct IBuildingBlocksCanvasEnvironment;

struct SBindingsOperation_VectorFromNumberDef : public SBindingsOperations_VectorBaseDef
{
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;

	SBindingsOperation_VectorFromNumberDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsVectorFromNumber";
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
		return SBindingsOperations_VectorBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_VectorBaseDef::TypeNameHash();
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
		const float value = static_cast<float>(args[0].AsNumber());
		const Vec3 result(value, value, value);
		output = result;
	}
};

struct BindingsOperationsVector_def_AutoRegister : public IDataCoreStructureAutoRegister
{
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperation_VectorFromNumberDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			{ "input", offsetof(SBindingsOperation_VectorFromNumberDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_NumberBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			"BuildingBlocks_BindingsVectorFromNumber",
			&creator,
			defs,
			1u,
			"BuildingBlocks_BindingsVectorBase",
			true,
			sizeof(SBindingsOperation_VectorFromNumberDef));
	}
};

static BindingsOperationsVector_def_AutoRegister s__BindingsOperationsVector_def_AutoRegister;
