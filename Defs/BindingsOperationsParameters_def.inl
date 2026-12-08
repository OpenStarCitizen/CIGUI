#pragma once

#include "Defs/BindingsOperationsTypeBases_def.inl"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <cstddef>

class CBuildingBlocks_CanvasSceneNode;

struct SBuildingBlocks_BindingsBooleanComponentParameterDef : public SBindingsOperations_BooleanBaseDef
{
	SBuildingBlocks_BindingsBooleanComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanComponentParameter";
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
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_bindingName.Format("/Boolean.%s", EBuildingBlocksComponentParameter::FromEnum(m_parameter, "UNDEFINED"));
	}

	virtual const char* BindingGetName() const override
	{
		return m_bindingName.c_str();
	}

	virtual bool IsParameterNode() const override
	{
		return true;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsBooleanComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsBooleanComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsBooleanComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<bool>("defaultValue", offsetof(SBuildingBlocks_BindingsBooleanComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsBooleanComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	bool m_defaultValue = false;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsIntegerComponentParameterDef : public SBindingsOperations_IntegerBaseDef
{
	SBuildingBlocks_BindingsIntegerComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerComponentParameter";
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
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_bindingName.Format("/Integer.%s", EBuildingBlocksComponentParameter::FromEnum(m_parameter, "UNDEFINED"));
	}

	virtual const char* BindingGetName() const override
	{
		return m_bindingName.c_str();
	}

	virtual bool IsParameterNode() const override
	{
		return true;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsIntegerComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsIntegerComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsIntegerComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBuildingBlocks_BindingsIntegerComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsIntegerComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	int64 m_defaultValue = 0;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsNumberComponentParameterDef : public SBindingsOperations_NumberBaseDef
{
	SBuildingBlocks_BindingsNumberComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberComponentParameter";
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
		m_bindingName.Format("/Number.%s", EBuildingBlocksComponentParameter::FromEnum(m_parameter, "UNDEFINED"));
	}

	virtual const char* BindingGetName() const override
	{
		return m_bindingName.c_str();
	}

	virtual bool IsParameterNode() const override
	{
		return true;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsNumberComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsNumberComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsNumberComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<float>("defaultValue", offsetof(SBuildingBlocks_BindingsNumberComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsNumberComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	float m_defaultValue = 0.0f;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsStringComponentParameterDef : public SBindingsOperations_StringBaseDef
{
	SBuildingBlocks_BindingsStringComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringComponentParameter";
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
		return "BuildingBlocks_BindingsStringBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_bindingName.Format("/String.%s", EBuildingBlocksComponentParameter::FromEnum(m_parameter, "UNDEFINED"));
	}

	virtual const char* BindingGetName() const override
	{
		return m_bindingName.c_str();
	}

	virtual bool IsParameterNode() const override
	{
		return true;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsStringComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsStringComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsStringComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<DCString>("defaultValue", offsetof(SBuildingBlocks_BindingsStringComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsStringBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsStringComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	DCString m_defaultValue;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsLocalizationComponentParameterDef : public SBindingsOperations_LocalizationBaseDef
{
	SBuildingBlocks_BindingsLocalizationComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedComponentParameter";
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
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_bindingName.Format("/Localization.%s", EBuildingBlocksComponentParameter::FromEnum(m_parameter, "UNDEFINED"));
	}

	virtual const char* BindingGetName() const override
	{
		return m_bindingName.c_str();
	}

	virtual bool IsParameterNode() const override
	{
		return true;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsLocalizationComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsLocalizationComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsLocalizationComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("defaultValue", offsetof(SBuildingBlocks_BindingsLocalizationComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsLocalizationComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	CLocIdentifier m_defaultValue;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsColorComponentParameterDef : public SBindingsOperations_ColorBaseDef
{
	SBuildingBlocks_BindingsColorComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorComponentParameter";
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
		return "BuildingBlocks_BindingsColorBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_ColorBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		m_bindingName.Format("/Color.%s", EBuildingBlocksComponentParameter::FromEnum(m_parameter, "UNDEFINED"));
	}

	virtual const char* BindingGetName() const override
	{
		return m_bindingName.c_str();
	}

	virtual bool IsParameterNode() const override
	{
		return true;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsColorComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsColorComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsColorComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<SSrgba8Def>("defaultValue", offsetof(SBuildingBlocks_BindingsColorComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsColorComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	SSrgba8Def m_defaultValue;
	CryStringT<char> m_bindingName;
};
