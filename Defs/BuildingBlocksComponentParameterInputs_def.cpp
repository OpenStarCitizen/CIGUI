#include "StdAfx.h"
#include "Defs/BuildingBlocksComponentParameterInputs_def.inl"

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryString.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

void SBuildingBlocks_ComponentParameterInputBooleanDef::InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	rSceneNode.InitializeBooleanParamField(m_parameter, m_value);
}

void SBuildingBlocks_ComponentParameterInputIntegerDef::InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	rSceneNode.InitializeIntegerParamField(m_parameter, m_value);
}

void SBuildingBlocks_ComponentParameterInputNumberDef::InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	rSceneNode.InitializeNumberParamField(m_parameter, m_value);
}

void SBuildingBlocks_ComponentParameterInputStringDef::InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	rSceneNode.InitializeStringParamField(m_parameter, CryStringT<char>(m_value.c_str()));
}

void SBuildingBlocks_ComponentParameterInputLocalizationDef::InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	rSceneNode.InitializeLocalizationParamField(m_parameter, CLocString(m_value));
}

void SBuildingBlocks_ComponentParameterInputColorDef::InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	rSceneNode.InitializeColorParamField(m_parameter, m_value.GetGammaB());
}

struct BuildingBlocksComponentParameterInputs_def_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputBaseDef> creatorBase;
		static SDataCoreFieldDesc defsBase[2] =
		{
			{ "parameter", offsetof(SBuildingBlocks_ComponentParameterInputBaseDef, m_parameter), sizeof(EBuildingBlocksComponentParameter::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputBase",
			&creatorBase,
			defsBase,
			1u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputBaseDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCBoolean = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputBooleanDef> creatorBoolean;
		static SDataCoreFieldDesc defsBoolean[2] =
		{
			{ "value", offsetof(SBuildingBlocks_ComponentParameterInputBooleanDef, m_value), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCBoolean->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputBoolean",
			&creatorBoolean,
			defsBoolean,
			1u,
			"BuildingBlocks_ComponentParameterInputBase",
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputBooleanDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCInteger = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputIntegerDef> creatorInteger;
		static SDataCoreFieldDesc defsInteger[2] =
		{
			{ "value", offsetof(SBuildingBlocks_ComponentParameterInputIntegerDef, m_value), sizeof(int64), static_cast<EDataCoreFieldType>(5), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCInteger->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputInteger",
			&creatorInteger,
			defsInteger,
			1u,
			"BuildingBlocks_ComponentParameterInputBase",
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputIntegerDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCNumber = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputNumberDef> creatorNumber;
		static SDataCoreFieldDesc defsNumber[2] =
		{
			{ "value", offsetof(SBuildingBlocks_ComponentParameterInputNumberDef, m_value), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCNumber->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputNumber",
			&creatorNumber,
			defsNumber,
			1u,
			"BuildingBlocks_ComponentParameterInputBase",
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputNumberDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCString = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputStringDef> creatorString;
		static SDataCoreFieldDesc defsString[2] =
		{
			{ "value", offsetof(SBuildingBlocks_ComponentParameterInputStringDef, m_value), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCString->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputString",
			&creatorString,
			defsString,
			1u,
			"BuildingBlocks_ComponentParameterInputBase",
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputStringDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCLoc = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputLocalizationDef> creatorLoc;
		static SDataCoreFieldDesc defsLoc[2] =
		{
			{ "value", offsetof(SBuildingBlocks_ComponentParameterInputLocalizationDef, m_value), sizeof(CLocIdentifier), static_cast<EDataCoreFieldType>(13), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCLoc->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputLocalization",
			&creatorLoc,
			defsLoc,
			1u,
			"BuildingBlocks_ComponentParameterInputBase",
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputLocalizationDef));

		CRY_ASSERT_MESSAGE(
			IDataCoreStructureAutoRegister::IsRegistering(),
			"Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(
			GetISystem() && GetISystem()->GetIDataCore(),
			"Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDCColor = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentParameterInputColorDef> creatorColor;
		static SDataCoreFieldDesc defsColor[2] =
		{
			{ "value", offsetof(SBuildingBlocks_ComponentParameterInputColorDef, m_value), sizeof(SSrgba8Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDCColor->RegisterStruct(
			"BuildingBlocks_ComponentParameterInputColor",
			&creatorColor,
			defsColor,
			1u,
			"BuildingBlocks_ComponentParameterInputBase",
			false,
			sizeof(SBuildingBlocks_ComponentParameterInputColorDef));
	}
};

static BuildingBlocksComponentParameterInputs_def_AutoRegister s__BuildingBlocksComponentParameterInputs_def_AutoRegister;
