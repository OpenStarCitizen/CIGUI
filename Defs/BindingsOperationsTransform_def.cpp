#include "StdAfx.h"

#include "Defs/BindingsOperationsTypeBases_def.inl"
#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Math.h>
#include <array>
#include <cstddef>
#include <vector>

struct IBuildingBlocksCanvasEnvironment;

struct SBindingsOperations_TransformMultiplyDef : public SBindingsOperations_TransformBaseDef
{
	enum ETargetArgs
	{
		eLeftHandSide = 0,
		eRightHandSide = 1,
		eArgCount = 2
	};

	DataCoreStructPtr<SBindingsOperations_TransformBaseDef> m_inputL;
	DataCoreStructPtr<SBindingsOperations_TransformBaseDef> m_inputR;
	std::array<SBindingsVariantVariable, 2> m_values;

	SBindingsOperations_TransformMultiplyDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTransformMultiply";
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
		return SBindingsOperations_TransformBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_TransformBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_opTargets.reserve(eArgCount);
		m_opTargets.push_back(m_inputL.get());
		m_opTargets.push_back(m_inputR.get());

		const std::array<SBindingsVariantVariable, 2> defaults =
		{
			SBindingsVariantVariable(QuatT(IDENTITY)),
			SBindingsVariantVariable(QuatT(IDENTITY))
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
		const QuatT lhsTransform = args[eLeftHandSide].AsTransform();
		const QuatT rhsTransform = args[eRightHandSide].AsTransform();
		const QuatT result = lhsTransform * rhsTransform;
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

struct SBindingsOperation_TransformInvertDef : public SBindingsOperations_TransformBaseDef
{
	DataCoreStructPtr<SBindingsOperations_TransformBaseDef> m_input;

	SBindingsOperation_TransformInvertDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTransformInvert";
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
		return SBindingsOperations_TransformBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_TransformBaseDef::TypeNameHash();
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
		const QuatT result = args[0].AsTransform().GetInverted();
		output = result;
	}
};

struct BindingsOperationsTransform_def_AutoRegister : public IDataCoreStructureAutoRegister
{
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCMultiply = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperations_TransformMultiplyDef> creatorMultiply;
		static SDataCoreFieldDesc defsMultiply[3] =
		{
			{ "inputA", offsetof(SBindingsOperations_TransformMultiplyDef, m_inputL), sizeof(DataCoreStructPtr<SBindingsOperations_TransformBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "inputB", offsetof(SBindingsOperations_TransformMultiplyDef, m_inputR), sizeof(DataCoreStructPtr<SBindingsOperations_TransformBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCMultiply->RegisterStruct(
			"BuildingBlocks_BindingsTransformMultiply",
			&creatorMultiply,
			defsMultiply,
			2u,
			"BuildingBlocks_BindingsTransformBase",
			true,
			sizeof(SBindingsOperations_TransformMultiplyDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCInvert = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBindingsOperation_TransformInvertDef> creatorInvert;
		static SDataCoreFieldDesc defsInvert[2] =
		{
			{ "input", offsetof(SBindingsOperation_TransformInvertDef, m_input), sizeof(DataCoreStructPtr<SBindingsOperations_TransformBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCInvert->RegisterStruct(
			"BuildingBlocks_BindingsTransformInvert",
			&creatorInvert,
			defsInvert,
			1u,
			"BuildingBlocks_BindingsTransformBase",
			true,
			sizeof(SBindingsOperation_TransformInvertDef));
	}
};

static BindingsOperationsTransform_def_AutoRegister s__BindingsOperationsTransform_def_AutoRegister;
