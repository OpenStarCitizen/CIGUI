#include "StdAfx.h"
#include "Defs/BindingsOperations_def.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryFixedString.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

struct SBindingsOperations_FieldBaseDef : public SBuildingBlocks_NodeDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsFieldBase";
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
		return "BuildingBlocks_Node";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_NodeDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_FieldBaseDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("widget", offsetof(SBindingsOperations_FieldBaseDef, m_widget)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_Node", bDoPostLoad, sizeof(SBindingsOperations_FieldBaseDef));
	}

	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_widget;
};

struct SBindingsOperations_BooleanFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BooleanFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksBooleanField::Enum>("field", offsetof(SBindingsOperations_BooleanFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperations_BooleanFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_BooleanFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		rResult = EBuildingBlocksBooleanField::FromEnum(m_field, "UNDEFINED");
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsBoolean(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksBooleanField::Enum m_field = static_cast<EBuildingBlocksBooleanField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
};

struct SBindingsOperations_IntegerFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("field", offsetof(SBindingsOperations_IntegerFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_IntegerFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		rResult = EBuildingBlocksIntegerField::FromEnum(m_field, "UNDEFINED");
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsInteger(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksIntegerField::Enum m_field = static_cast<EBuildingBlocksIntegerField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_NumberFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksNumberField::Enum>("field", offsetof(SBindingsOperations_NumberFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_NumberFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_NumberFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		rResult = EBuildingBlocksNumberField::FromEnum(m_field, "UNDEFINED");
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsNumber(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksNumberField::Enum m_field = static_cast<EBuildingBlocksNumberField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
};

struct SBindingsOperations_StringFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_StringFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksStringField::Enum>("field", offsetof(SBindingsOperations_StringFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_StringFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_StringFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		rResult = EBuildingBlocksStringField::FromEnum(m_field, "UNDEFINED");
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, CryStringT<char>(rVariable.AsString()), EFieldModifyReason::Operation);
	}

	EBuildingBlocksStringField::Enum m_field = static_cast<EBuildingBlocksStringField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_LocalizationFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksLocalizationField::Enum>("field", offsetof(SBindingsOperations_LocalizationFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef>>("input", offsetof(SBindingsOperations_LocalizationFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		rResult = EBuildingBlocksLocalizationField::FromEnum(m_field, "UNDEFINED");
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsLocalization(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksLocalizationField::Enum m_field = static_cast<EBuildingBlocksLocalizationField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_LocalizationBaseDef> m_input;
};

struct SBindingsOperations_ColorFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksColorField::Enum>("field", offsetof(SBindingsOperations_ColorFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_ColorBaseDef>>("input", offsetof(SBindingsOperations_ColorFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		rResult = EBuildingBlocksColorField::FromEnum(m_field, "UNDEFINED");
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsColor(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksColorField::Enum m_field = static_cast<EBuildingBlocksColorField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_ColorBaseDef> m_input;
};

struct SBindingsOperations_VectorFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsVectorField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_VectorFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksVectorField::Enum>("field", offsetof(SBindingsOperations_VectorFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_VectorBaseDef>>("input", offsetof(SBindingsOperations_VectorFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_VectorFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		switch (m_field)
		{
		case EBuildingBlocksVectorField::Position:
			rResult = "Position";
			break;
		case EBuildingBlocksVectorField::PositionOffset:
			rResult = "PositionOffset";
			break;
		case EBuildingBlocksVectorField::Orientation:
			rResult = "Orientation";
			break;
		case EBuildingBlocksVectorField::OrientationOffset:
			rResult = "OrientationOffset";
			break;
		case EBuildingBlocksVectorField::Scale:
			rResult = "Scale";
			break;
		case EBuildingBlocksVectorField::Size:
			rResult = "Size";
			break;
		case EBuildingBlocksVectorField::Pivot:
			rResult = "Pivot";
			break;
		case EBuildingBlocksVectorField::Anchor:
			rResult = "Anchor";
			break;
		default:
			rResult = "UNDEFINED";
			break;
		}
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsVector(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksVectorField::Enum m_field = static_cast<EBuildingBlocksVectorField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_VectorBaseDef> m_input;
};

struct SBindingsOperations_RotationFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsRotationField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_RotationFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksRotationField::Enum>("field", offsetof(SBindingsOperations_RotationFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_RotationBaseDef>>("input", offsetof(SBindingsOperations_RotationFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_RotationFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		if (m_field == EBuildingBlocksRotationField::Orientation)
		{
			rResult = "Orientation";
		}
		else if (m_field == EBuildingBlocksRotationField::OrientationOffset)
		{
			rResult = "OrientationOffset";
		}
		else
		{
			rResult = "UNDEFINED";
		}
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsRotation(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksRotationField::Enum m_field = static_cast<EBuildingBlocksRotationField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_RotationBaseDef> m_input;
};

struct SBindingsOperations_TransformFieldDef : public SBindingsOperations_FieldBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTransformField";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_TransformFieldDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksTransformField::Enum>("field", offsetof(SBindingsOperations_TransformFieldDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_TransformBaseDef>>("input", offsetof(SBindingsOperations_TransformFieldDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_TransformFieldDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual bool HasOperationTargets() const override
	{
		return m_input.get() != nullptr;
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const override
	{
		if (m_field == EBuildingBlocksTransformField::PositionOrientation)
		{
			rResult = "PositionOrientation";
		}
		else if (m_field == EBuildingBlocksTransformField::PositionOrientationOffset)
		{
			rResult = "PositionOrientationOffset";
		}
		else
		{
			rResult = "UNDEFINED";
		}
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetField(m_field, rVariable.AsTransform(), EFieldModifyReason::Operation);
	}

	EBuildingBlocksTransformField::Enum m_field = static_cast<EBuildingBlocksTransformField::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_TransformBaseDef> m_input;
};

struct SBindingsOperations_AudioEventDef : public SBindingsOperations_FieldBaseDef
{
	SBindingsOperations_AudioEventDef()
	{
	}

	static const char* TypeName()
	{
		return "BindingsOperations_AudioEvent";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_AudioEventDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksAudioEvent::Enum>("triggerEvent", offsetof(SBindingsOperations_AudioEventDef, m_triggerEvent)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperations_AudioEventDef, m_input)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("soundTag", offsetof(SBindingsOperations_AudioEventDef, m_soundTag)),
			SDataCoreFieldDesc::Create<bool>("triggerOnInitialValue", offsetof(SBindingsOperations_AudioEventDef, m_triggerOnInitialValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_AudioEventDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return 0xFFFF;
	}

	virtual bool HasOperationTargets() const override
	{
		return false;
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		if (m_triggerOnInitialValue || rVariable.WasDefined())
		{
			if (m_triggerEvent == EBuildingBlocksAudioEvent::Change ||
				(m_triggerEvent == EBuildingBlocksAudioEvent::ChangeToTrue && rVariable.AsBoolean()) ||
				(m_triggerEvent == EBuildingBlocksAudioEvent::ChangeToFalse && !rVariable.AsBoolean()))
			{
				rSceneNode.TriggerAudioEvent(m_soundTag);
			}
		}
	}

	EBuildingBlocksAudioEvent::Enum m_triggerEvent = static_cast<EBuildingBlocksAudioEvent::Enum>(0);
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
	DataCoreRecordRef<SDCTag> m_soundTag;
	bool m_triggerOnInitialValue = false;
};

struct SBindingsOperations_AudioParameterDef : public SBindingsOperations_FieldBaseDef
{
	SBindingsOperations_AudioParameterDef()
	{
	}

	static const char* TypeName()
	{
		return "BindingsOperations_AudioParameter";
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
		return "BuildingBlocks_BindingsFieldBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_FieldBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_AudioParameterDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_AudioParameterDef, m_input)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("audioParameterTag", offsetof(SBindingsOperations_AudioParameterDef, m_audioParameterTag)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsFieldBase", bDoPostLoad, sizeof(SBindingsOperations_AudioParameterDef));
	}

	virtual size_t GetOperationTargetCount() const override
	{
		return 1;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override
	{
		return m_input.get();
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const override
	{
		return m_widget.get();
	}

	virtual uint16 GetFieldTargetModifierIndex() const override
	{
		return 0xFFFF;
	}

	virtual bool HasOperationTargets() const override
	{
		return false;
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		rSceneNode.SetAudioParameter(m_audioParameterTag, rVariable.AsNumber());
	}

	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	DataCoreRecordRef<SDCTag> m_audioParameterTag;
};

DC_DECLARE_AUTO_REGISTER(BindingsOperationsFields_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_Node", SBuildingBlocks_NodeDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsFieldBase", SBindingsOperations_FieldBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsBooleanField", SBindingsOperations_BooleanFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsIntegerField", SBindingsOperations_IntegerFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsNumberField", SBindingsOperations_NumberFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsStringField", SBindingsOperations_StringFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsLocalizedField", SBindingsOperations_LocalizationFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsColorField", SBindingsOperations_ColorFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsVectorField", SBindingsOperations_VectorFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsRotationField", SBindingsOperations_RotationFieldDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BindingsTransformField", SBindingsOperations_TransformFieldDef);
	DC_REGISTER_STRUCT("BindingsOperations_AudioEvent", SBindingsOperations_AudioEventDef);
	DC_REGISTER_STRUCT("BindingsOperations_AudioParameter", SBindingsOperations_AudioParameterDef);
}
