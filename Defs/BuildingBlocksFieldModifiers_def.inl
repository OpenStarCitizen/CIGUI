#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsEnums.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMovie/IMovieSystem.h>
#include <array>
#include <cstddef>

class CBuildingBlocks_SceneNode;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_ColorBaseDef;
struct SBuildingBlocks_FieldStyleData;
struct SBuildingBlocks_FontStyle;

namespace DebugGuiUser
{
	struct SBuildingBlocks_FieldModifierInfo;
}

namespace EFieldModifyReason
{
	enum Enum : int;
}

struct SBuildingBlocks_FieldModifierBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_FieldModifierBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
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

	virtual void ApplyStyleModifier(CBuildingBlocks_SceneNode& rSceneNode) const
	{
		ApplyModifier(rSceneNode, EFieldModifyReason::Styles);
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const {}
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const {}

	virtual EBindingsVariantType GetType() const
	{
		return static_cast<EBindingsVariantType>(0);
	}

	virtual uint16 GetSequentialField() const
	{
		return 380;
	}

	virtual void AddToBooleanFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 84>& rFieldArray, uint16 priority) const {}
	virtual void AddToIntegerFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 66>& rFieldArray, uint16 priority) const {}
	virtual void AddToNumberFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 147>& rFieldArray, uint16 priority) const {}
	virtual void AddToStringFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 57>& rFieldArray, uint16 priority) const {}
	virtual void AddToLocalizationFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 12>& rFieldArray, uint16 priority) const {}
	virtual void AddToColorFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 27>& rFieldArray, uint16 priority) const {}
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const {}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = {};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierBaseDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierEnumeratedTypeBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierEnumeratedTypeBase";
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

	virtual EBuildingBlocksIntegerField::Enum GetField() const
	{
		return EBuildingBlocksIntegerField::WidthBehavior;
	}

	virtual int64 GetValue() const
	{
		return 0;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = {};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef));
	}
};

struct SBuildingBlocks_FieldModifierRecordRefTypeBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_FieldModifierRecordRefTypeBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierRecordRefTypeBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierRecordRefTypeBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierRecordRefTypeBase";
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

	virtual EBuildingBlocksStringField::Enum GetField() const
	{
		return EBuildingBlocksStringField::FontStyleRecord;
	}

	virtual CryStringT<char> GetValue() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierRecordRefTypeBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = {};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierRecordRefTypeBaseDef));
	}
};

struct SBuildingBlocks_FieldModifierBooleanDef : public SBuildingBlocks_FieldModifierBaseDef
{
	EBuildingBlocksBooleanField::Enum m_field;
	bool m_value;

	virtual ~SBuildingBlocks_FieldModifierBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierBoolean";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierBoolean").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierBoolean";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyStyleModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;
	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Boolean;
	}

	virtual uint16 GetSequentialField() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual void AddToBooleanFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 84>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierBooleanDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksBooleanField::Enum>("field", offsetof(SBuildingBlocks_FieldModifierBooleanDef, m_field)),
			SDataCoreFieldDesc::Create<bool>("value", offsetof(SBuildingBlocks_FieldModifierBooleanDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierBooleanDef));
	}
};

struct SBuildingBlocks_FieldModifierIntegerDef : public SBuildingBlocks_FieldModifierBaseDef
{
	EBuildingBlocksIntegerField::Enum m_field;
	int64 m_value;

	virtual ~SBuildingBlocks_FieldModifierIntegerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierInteger";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierInteger").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierInteger";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Integer;
	}

	virtual uint16 GetSequentialField() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual void AddToIntegerFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 66>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierIntegerDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("field", offsetof(SBuildingBlocks_FieldModifierIntegerDef, m_field)),
			SDataCoreFieldDesc::Create<int64>("value", offsetof(SBuildingBlocks_FieldModifierIntegerDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierIntegerDef));
	}
};

struct SBuildingBlocks_FieldModifierNumberDef : public SBuildingBlocks_FieldModifierBaseDef
{
	EBuildingBlocksNumberField::Enum m_field;
	float m_value;

	virtual ~SBuildingBlocks_FieldModifierNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierNumber").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierNumber";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Number;
	}

	virtual uint16 GetSequentialField() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual void AddToNumberFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 147>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierNumberDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksNumberField::Enum>("field", offsetof(SBuildingBlocks_FieldModifierNumberDef, m_field)),
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBuildingBlocks_FieldModifierNumberDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierNumberDef));
	}
};

struct SBuildingBlocks_FieldModifierStringDef : public SBuildingBlocks_FieldModifierBaseDef
{
	EBuildingBlocksStringField::Enum m_field;
	DCString m_value;

	virtual ~SBuildingBlocks_FieldModifierStringDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierString";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierString").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierString";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_String;
	}

	virtual uint16 GetSequentialField() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual void AddToStringFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 57>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierStringDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksStringField::Enum>("field", offsetof(SBuildingBlocks_FieldModifierStringDef, m_field)),
			SDataCoreFieldDesc::Create<DCString>("value", offsetof(SBuildingBlocks_FieldModifierStringDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierStringDef));
	}
};

struct SBuildingBlocks_FieldModifierLocalizationDef : public SBuildingBlocks_FieldModifierBaseDef
{
	EBuildingBlocksLocalizationField::Enum m_field;
	CLocIdentifier m_value;

	virtual ~SBuildingBlocks_FieldModifierLocalizationDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierLocalization";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierLocalization").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierLocalization";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Localization;
	}

	virtual uint16 GetSequentialField() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual void AddToLocalizationFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 12>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierLocalizationDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksLocalizationField::Enum>("field", offsetof(SBuildingBlocks_FieldModifierLocalizationDef, m_field)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("value", offsetof(SBuildingBlocks_FieldModifierLocalizationDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierLocalizationDef));
	}
};

struct SBuildingBlocks_FieldModifierColorDef : public SBuildingBlocks_FieldModifierBaseDef
{
	EBuildingBlocksColorField::Enum m_field;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;

	virtual ~SBuildingBlocks_FieldModifierColorDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierColor";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierColor").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierColor";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Color;
	}

	virtual uint16 GetSequentialField() const override
	{
		return BuildingBlocks_GetSequentialFieldFromType(m_field);
	}

	virtual void AddToColorFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 27>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierColorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksColorField::Enum>("field", offsetof(SBuildingBlocks_FieldModifierColorDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_FieldModifierColorDef, m_color)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierColorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeWidthBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeWidthBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeWidthBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeWidthBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeWidthBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::WidthBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeWidthBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeWidthBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeWidthBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeHeightBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeHeightBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeHeightBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeHeightBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeHeightBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::HeightBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeHeightBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeHeightBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeHeightBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeDepthBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeDepthBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeDepthBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeDepthBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeDepthBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::DepthBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeDepthBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeDepthBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeDepthBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::MinWidthBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::MinHeightBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::MaxWidthBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::MaxHeightBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::BorderTopLeftRadiusBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::BorderTopRightRadiusBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::BorderBottomRightRadiusBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SizeBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::BorderBottomLeftRadiusBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicyDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_LayoutPolicyType::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicyDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicy"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicy").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicy"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::LayoutPolicy; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicyDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_LayoutPolicyType::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicyDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicyDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeFlexDirectionDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_FlexDirection::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeFlexDirectionDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexDirection"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeFlexDirection").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexDirection"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::FlexDirection; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeFlexDirectionDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FlexDirection::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexDirectionDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexDirectionDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeFlexWrapDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_FlexWrap::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeFlexWrapDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexWrap"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeFlexWrap").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexWrap"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::FlexWrap; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeFlexWrapDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FlexWrap::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexWrapDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexWrapDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustificationDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_FlexAxisJustification::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustificationDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustification"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustification").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustification"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::FlexAxisJustification; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustificationDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FlexAxisJustification::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustificationDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustificationDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustificationDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_FlexAxisJustification::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustificationDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustification"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustification").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustification"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::FlexCrossAxisJustification; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustificationDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FlexAxisJustification::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustificationDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustificationDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignmentDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_FlexItemAlignment::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignmentDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignment"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignment").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignment"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::FlexItemAlignment; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignmentDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FlexItemAlignment::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignmentDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignmentDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeGridPackDirectionDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_GridPackDirection::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeGridPackDirectionDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeGridPackDirection"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeGridPackDirection").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeGridPackDirection"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::GridPackDirection; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeGridPackDirectionDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_GridPackDirection::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeGridPackDirectionDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeGridPackDirectionDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeScrollPolicyDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_ScrollPolicyType::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeScrollPolicyDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeScrollPolicy"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeScrollPolicy").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeScrollPolicy"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::ScrollPolicy; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeScrollPolicyDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_ScrollPolicyType::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeScrollPolicyDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeScrollPolicyDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeScrollBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_ScrollBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeScrollBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeScrollBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeScrollBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeScrollBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::ScrollBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeScrollBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_ScrollBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeScrollBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeScrollBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirectionDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_UnidirectionalScrollDirection::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirectionDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirection"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirection").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirection"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::ScrollDirection; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirectionDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_UnidirectionalScrollDirection::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirectionDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirectionDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::AutoScrollBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeScrollEasingTypeDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	UIAnimation::EEaseType m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeScrollEasingTypeDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeScrollEasingType"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeScrollEasingType").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeScrollEasingType"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::ScrollEasingType; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeScrollEasingTypeDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<UIAnimation::EEaseType>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeScrollEasingTypeDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeScrollEasingTypeDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicyDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_DropTargetPolicyType::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicyDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicy"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicy").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicy"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::DropTargetPolicy; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicyDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_DropTargetPolicyType::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicyDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicyDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicyDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_DraggablePolicyType::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicyDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicy"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicy").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicy"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::DraggablePolicy; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicyDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_DraggablePolicyType::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicyDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicyDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyleDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_StrokeCapStyle::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyleDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyle"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyle").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyle"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::StrokeCapStyle; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyleDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_StrokeCapStyle::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyleDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyleDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyleDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_StrokeJointStyle::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyleDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyle"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyle").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyle"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::StrokeJointStyle; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyleDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_StrokeJointStyle::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyleDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyleDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignmentDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_StrokeAlignment::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignmentDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignment"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignment").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignment"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::StrokeAlignment; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignmentDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_StrokeAlignment::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignmentDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignmentDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SegmentProgressBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::SegmentProgressBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SegmentProgressBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeSegmentEasingDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	UIAnimation::EEaseType m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeSegmentEasingDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeSegmentEasing"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeSegmentEasing").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeSegmentEasing"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::SegmentEasing; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeSegmentEasingDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<UIAnimation::EEaseType>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeSegmentEasingDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeSegmentEasingDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SVGScalingBehavior::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::SvgScalingBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SVGScalingBehavior::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehaviorDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_ImageScalingMethod::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehaviorDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehavior"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehavior").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehavior"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::ImageScalingBehavior; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehaviorDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_ImageScalingMethod::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehaviorDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehaviorDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignmentDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_TextAlignment::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignmentDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignment"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignment").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignment"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::HorizontalAlignment; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignmentDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignmentDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignmentDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignmentDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_VerticalTextAlignment::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignmentDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignment"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignment").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignment"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::VerticalAlignment; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignmentDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_VerticalTextAlignment::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignmentDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignmentDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeCaseModifierDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_CaseModifierType::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeCaseModifierDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeCaseModifier"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeCaseModifier").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeCaseModifier"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::CaseModifier; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeCaseModifierDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeCaseModifierDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeCaseModifierDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeSliderModeDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_SliderMode::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeSliderModeDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeSliderMode"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeSliderMode").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeSliderMode"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::SliderMode; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeSliderModeDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_SliderMode::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeSliderModeDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeSliderModeDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeTickBoxModeDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_BooleanWriteMode::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeTickBoxModeDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeTickBoxMode"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeTickBoxMode").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeTickBoxMode"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::TickBoxMode; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeTickBoxModeDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_BooleanWriteMode::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeTickBoxModeDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeTickBoxModeDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethodDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_CanvasWidgetSizingMethod::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethodDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethod"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethod").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethod"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::CanvasWidgetSizingMethod; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethodDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_CanvasWidgetSizingMethod::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethodDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethodDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestrictionDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_DustParticleMovementRestriction::Enum m_value;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestrictionDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestriction"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestriction").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestriction"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return EBuildingBlocksIntegerField::DustParticleMovementRestriction; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestrictionDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_DustParticleMovementRestriction::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestrictionDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestrictionDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_FillStyle::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeFillStyle"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeFillStyle").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeFillStyle"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FillStyle::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_ProgressMeterState::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeProgressMeterState"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeProgressMeterState").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeProgressMeterState"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_ProgressMeterState::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_ContentBoxPosition::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeContentBoxPosition"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeContentBoxPosition").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeContentBoxPosition"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_ContentBoxPosition::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_TextFieldWidgetStylePreset::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePreset"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePreset").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePreset"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_IconWidgetPreset::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPreset"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPreset").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPreset"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_IconWidgetPreset::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_TextAlignment::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignment"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignment").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignment"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_VerticalTextAlignment::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignment"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignment").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignment"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_VerticalTextAlignment::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef : public SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef
{
	EBuildingBlocks_CaseModifierType::Enum m_value;
	EBuildingBlocksIntegerField::Enum m_paramField;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifier"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifier").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifier"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierEnumeratedTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksIntegerField::Enum GetField() const override { return m_paramField; }
	virtual int64 GetValue() const override { return static_cast<int64>(m_value); }
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("value", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocksIntegerField::Enum>("paramField", offsetof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef, m_paramField)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_FieldModifierEnumeratedTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef));
	}
};

struct SBuildingBlocks_FieldModifierEnumeratedDef : public SBuildingBlocks_FieldModifierBaseDef
{
	DataCoreOptional<SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef> m_field;

	virtual ~SBuildingBlocks_FieldModifierEnumeratedDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierEnumerated";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierEnumerated").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierEnumerated";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_Integer;
	}

	virtual uint16 GetSequentialField() const override;
	virtual void AddToIntegerFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 66>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierEnumeratedDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef>>("field", offsetof(SBuildingBlocks_FieldModifierEnumeratedDef, m_field)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierEnumeratedDef));
	}
};

struct SBuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecordDef : public SBuildingBlocks_FieldModifierRecordRefTypeBaseDef
{
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_value;

	virtual ~SBuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecordDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecord"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecord").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecord"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierRecordRefTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierRecordRefTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksStringField::Enum GetField() const override { return EBuildingBlocksStringField::CanvasReferenceRecord; }
	virtual CryStringT<char> GetValue() const override
	{
		return CryStringT<char>(m_value.GetGUIDString().c_str());
	}
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecordDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_CanvasDef>>("value", offsetof(SBuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecordDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierRecordRefTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecordDef));
	}
};

struct SBuildingBlocks_FieldModifierRecordRefTypeFontStyleRecordDef : public SBuildingBlocks_FieldModifierRecordRefTypeBaseDef
{
	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_value;

	virtual ~SBuildingBlocks_FieldModifierRecordRefTypeFontStyleRecordDef() override = default;

	static const char* TypeName() { return "BuildingBlocks_FieldModifierRecordRefTypeFontStyleRecord"; }
	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0) { hashId = CStringHash("BuildingBlocks_FieldModifierRecordRefTypeFontStyleRecord").GetHash(); }
		return CStringHash(hashId);
	}
	virtual const char* GetTypeName() const override { return "BuildingBlocks_FieldModifierRecordRefTypeFontStyleRecord"; }
	virtual const char* GetInheritsFromName() const override { return "BuildingBlocks_FieldModifierRecordRefTypeBase"; }
	virtual const CStringHash GetTypeNameHash() const override { return TypeNameHash(); }
	virtual const CStringHash GetInheritsFromNameHash() const override { return SBuildingBlocks_FieldModifierRecordRefTypeBaseDef::TypeNameHash(); }
	virtual EBuildingBlocksStringField::Enum GetField() const override { return EBuildingBlocksStringField::FontStyleRecord; }
	virtual CryStringT<char> GetValue() const override
	{
		return CryStringT<char>(m_value.GetGUIDString().c_str());
	}
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierRecordRefTypeFontStyleRecordDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_FontStyle>>("value", offsetof(SBuildingBlocks_FieldModifierRecordRefTypeFontStyleRecordDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierRecordRefTypeBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierRecordRefTypeFontStyleRecordDef));
	}
};

struct SBuildingBlocks_FieldModifierRecordRefDef : public SBuildingBlocks_FieldModifierBaseDef
{
	DataCoreOptional<SBuildingBlocks_FieldModifierRecordRefTypeBaseDef> m_field;

	virtual ~SBuildingBlocks_FieldModifierRecordRefDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FieldModifierRecordRef";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FieldModifierRecordRef").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FieldModifierRecordRef";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;

	virtual EBindingsVariantType GetType() const override
	{
		return eBVT_String;
	}

	virtual uint16 GetSequentialField() const override;
	virtual void AddToStringFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 57>& rFieldArray, uint16 priority) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FieldModifierRecordRefDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_FieldModifierRecordRefTypeBaseDef>>("field", offsetof(SBuildingBlocks_FieldModifierRecordRefDef, m_field)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_FieldModifierRecordRefDef));
	}
};

struct SBuidlingBlocks_FieldModifierAnimationDef : public SBuildingBlocks_FieldModifierBaseDef
{
	SBuildingBlocks_Animation m_value;

	virtual ~SBuidlingBlocks_FieldModifierAnimationDef() override = default;

	static const char* TypeName()
	{
		return "BuidlingBlocks_FieldModifierAnimation";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuidlingBlocks_FieldModifierAnimation").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuidlingBlocks_FieldModifierAnimation";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_FieldModifierBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_FieldModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const override;
	virtual void ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuidlingBlocks_FieldModifierAnimationDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_Animation>("value", offsetof(SBuidlingBlocks_FieldModifierAnimationDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_FieldModifierBase", bDoPostLoad, sizeof(SBuidlingBlocks_FieldModifierAnimationDef));
	}
};
