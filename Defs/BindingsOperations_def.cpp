#include "StdAfx.h"
#include "Defs/BindingsOperations_def.h"
#include <Bindings/BindingsEnums.h>
#include <BuildingBlocks/BuildingBlocks_Enums.h>
#include <CryDataCore/IDataCore.h>

DC_DECLARE_AUTO_REGISTER(BindingOperations_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsOperationBase", SBindingsOperations_BaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsBooleanBase", SBindingsOperations_BooleanBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsIntegerBase", SBindingsOperations_IntegerBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsNumberBase", SBindingsOperations_NumberBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsStringBase", SBindingsOperations_StringBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsLocalizedBase", SBindingsOperations_LocalizationBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsColorBase", SBindingsOperations_ColorBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsVectorBase", SBindingsOperations_VectorBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsRotationBase", SBindingsOperations_RotationBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsTransformBase", SBindingsOperations_TransformBaseDef);

	RegisterDataCoreStructure<SBindingsOperations_BooleanVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_IntegerVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_NumberVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_IntegerTimestampDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_StringVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_LocalizationVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_VectorVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_RotationVariableDef>(true);
	RegisterDataCoreStructure<SBindingsOperations_TransformVariableDef>(true);

	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsNumberBuiltInVariable", SBindingsOperations_BuiltInNumberVariableDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerBuiltInVariable", SBindingsOperations_BuiltInIntegerVariableDef, true);

	DC_REGISTER_STRUCT("BuildingBlocks_BindingsPathBase", SBindingsOperations_PathBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsPathStructure", SBindingsOperations_PathStructureDef);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsPathArrayIndexNumber", SBindingsOperations_PathArrayIndexNumberDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsListIndex", SBindingsOperations_ListIndexDef, true);

	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsBooleanComponentParameter", SBuildingBlocks_BindingsBooleanComponentParameterDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsIntegerComponentParameter", SBuildingBlocks_BindingsIntegerComponentParameterDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsNumberComponentParameter", SBuildingBlocks_BindingsNumberComponentParameterDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsStringComponentParameter", SBuildingBlocks_BindingsStringComponentParameterDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsLocalizedComponentParameter", SBuildingBlocks_BindingsLocalizationComponentParameterDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorComponentParameter", SBuildingBlocks_BindingsColorComponentParameterDef, true);

	DC_REGISTER_ENUM("BB_ComparisonOperatorType", EBindingsComparisonType::Enum, sizeof(EBindingsComparisonType::Enum), "EBindingsComparisonType",
		{
			{ "Equal", EBindingsComparisonType::Equal },
			{ "NotEqual", EBindingsComparisonType::NotEqual },
			{ "Greater", EBindingsComparisonType::Greater },
			{ "GreaterOrEqual", EBindingsComparisonType::GreaterOrEqual },
			{ "Less", EBindingsComparisonType::Less },
			{ "LessOrEqual", EBindingsComparisonType::LessOrEqual },
			{ "UNDEFINED", EBindingsComparisonType::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsArithmeticType", EBindingsArithmeticType::Enum, sizeof(EBindingsArithmeticType::Enum), "EBindingsArithmeticType",
		{
			{ "Add", EBindingsArithmeticType::Add },
			{ "Sub", EBindingsArithmeticType::Sub },
			{ "Mul", EBindingsArithmeticType::Mul },
			{ "Div", EBindingsArithmeticType::Div },
			{ "Min", EBindingsArithmeticType::Min },
			{ "Max", EBindingsArithmeticType::Max },
			{ "Mod", EBindingsArithmeticType::Mod },
			{ "Pow", EBindingsArithmeticType::Pow },
			{ "UNDEFINED", EBindingsArithmeticType::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsIntegerFunctionType", EBindingsIntegerFunctionType::Enum, sizeof(EBindingsIntegerFunctionType::Enum), "EBindingsIntegerFunctionType",
		{
			{ "Abs", EBindingsIntegerFunctionType::Abs },
			{ "Squared", EBindingsIntegerFunctionType::Squared },
			{ "Cubed", EBindingsIntegerFunctionType::Cubed },
			{ "UNDEFINED", EBindingsIntegerFunctionType::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsFunctionType", EBindingsNumberFunctionType::Enum, sizeof(EBindingsNumberFunctionType::Enum), "EBindingsNumberFunctionType", EBindingsNumberFunctionType::DataCoreGetEnums());

	DC_REGISTER_ENUM("BB_ProgressType", EBindingsProgressType::Enum, sizeof(EBindingsProgressType::Enum), "EBindingsProgressType",
		{
			{ "Ratio", EBindingsProgressType::Ratio },
			{ "Percent", EBindingsProgressType::Percent },
			{ "UNDEFINED", EBindingsProgressType::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsIntegerConstants", EBindingsIntegerConstants::Enum, sizeof(EBindingsIntegerConstants::Enum), "EBindingsIntegerConstants",
		{
			{ "InvalidIndex", EBindingsIntegerConstants::InvalidIndex },
			{ "UNDEFINED", EBindingsIntegerConstants::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsCaseModifierType", EBuildingBlocks_CaseModifierType::Enum, sizeof(EBuildingBlocks_CaseModifierType::Enum), "EBuildingBlocks_CaseModifierType",
		{
			{ "None", EBuildingBlocks_CaseModifierType::None },
			{ "Upper", EBuildingBlocks_CaseModifierType::Upper },
			{ "Lower", EBuildingBlocks_CaseModifierType::Lower },
			{ "Pascal", EBuildingBlocks_CaseModifierType::Pascal },
			{ "Camel", EBuildingBlocks_CaseModifierType::Camel },
			{ "UNDEFINED", EBuildingBlocks_CaseModifierType::UNDEFINED }
		});

	RegisterDataCoreEnum<EBuildingBlocks_SIPrefix::Enum>();

	DC_REGISTER_ENUM("BB_SIUnit", EBuildingBlocks_SIUnit::Enum, sizeof(EBuildingBlocks_SIUnit::Enum), "EBuildingBlocks_SIUnit",
		{
			{ "None", EBuildingBlocks_SIUnit::None },
			{ "Acceleration", EBuildingBlocks_SIUnit::Acceleration },
			{ "Area", EBuildingBlocks_SIUnit::Area },
			{ "Distance", EBuildingBlocks_SIUnit::Distance },
			{ "Force", EBuildingBlocks_SIUnit::Force },
			{ "Percent", EBuildingBlocks_SIUnit::Percent },
			{ "Power", EBuildingBlocks_SIUnit::Power },
			{ "Speed", EBuildingBlocks_SIUnit::Speed },
			{ "Temperature", EBuildingBlocks_SIUnit::Temperature },
			{ "Volume", EBuildingBlocks_SIUnit::Volume },
			{ "Weight", EBuildingBlocks_SIUnit::Weight },
			{ "UNDEFINED", EBuildingBlocks_SIUnit::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_GrabBounds", EBuildingBlocks_GrabBounds::Enum, sizeof(EBuildingBlocks_GrabBounds::Enum), "EBuildingBlocks_GrabBounds",
		{
			{ "Sphere", EBuildingBlocks_GrabBounds::Sphere },
			{ "Box", EBuildingBlocks_GrabBounds::Box },
			{ "UNDEFINED", EBuildingBlocks_GrabBounds::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_GrabRotationMode", EGrabRotationMode::Enum, sizeof(EGrabRotationMode::Enum), "EGrabRotationMode",
		{
			{ "Orbital", EGrabRotationMode::Orbital },
			{ "Planar", EGrabRotationMode::Planar },
			{ "UNDEFINED", EGrabRotationMode::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsCurrencyType", EBindingsCurrencyType::Enum, sizeof(EBindingsCurrencyType::Enum), "EBindingsCurrencyType",
		{
			{ "CURRENCY_UEC", EBindingsCurrencyType::CURRENCY_UEC },
			{ "CURRENCY_REC", EBindingsCurrencyType::CURRENCY_REC },
			{ "CURRENCY_AUEC", EBindingsCurrencyType::CURRENCY_AUEC },
			{ "CURRENCY_MER", EBindingsCurrencyType::CURRENCY_MER },
			{ "UNDEFINED", EBindingsCurrencyType::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsBuiltInVariableTypeNumber", EBuildingBlocks_BuiltInVariablesTypeNumber::Enum, sizeof(EBuildingBlocks_BuiltInVariablesTypeNumber::Enum), "EBuildingBlocks_BuiltInVariablesTypeNumber",
		{
			{ "TimerSeconds", EBuildingBlocks_BuiltInVariablesTypeNumber::TimerSeconds },
			{ "CameraDistance", EBuildingBlocks_BuiltInVariablesTypeNumber::CameraDistance },
			{ "AspectRatio", EBuildingBlocks_BuiltInVariablesTypeNumber::AspectRatio },
			{ "UNDEFINED", EBuildingBlocks_BuiltInVariablesTypeNumber::UNDEFINED }
		});

	DC_REGISTER_ENUM("BB_BindingsBuiltInVariableTypeInteger", EBuildingBlocks_BuiltInVariablesTypeInteger::Enum, sizeof(EBuildingBlocks_BuiltInVariablesTypeInteger::Enum), "EBuildingBlocks_BuiltInVariablesTypeInteger",
		{
			{ "ServerTime", EBuildingBlocks_BuiltInVariablesTypeInteger::ServerTime },
			{ "ListIndex", EBuildingBlocks_BuiltInVariablesTypeInteger::ListIndex },
			{ "UNDEFINED", EBuildingBlocks_BuiltInVariablesTypeInteger::UNDEFINED }
		});
}
