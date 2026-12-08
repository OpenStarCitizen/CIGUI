#pragma once

#include <Bindings/BindingsEnums.h>
#include <Bindings/BindingsURL.h>
#include <CryCore/Containers/phmap/phmap.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponentPtr.h>
#include <CryLocalization/ILocalizationManager.h>
#include <cstddef>
#include <memory>
#include <vector>

class CBindingsLinearContainer;
struct IBindingsRegistry;
struct IComponent;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_FontStyle;
struct SBindingsServiceVariable;

struct SBuildingBlocks_StaticVariableBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StaticVariableBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableBase").GetHash();
		}
		return CStringHash(hashId);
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

	virtual void PostLoad() override {}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const {}

	virtual uint16 GetVariableCount() const
	{
		return 1;
	}

	virtual uint16 GetArrayCount() const
	{
		return 0;
	}

	virtual bool HasDuplicates() const
	{
		return false;
	}

	CBindingsURL GetURL(const CBindingsURL& rNamespace) const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableBaseDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_StaticVariableBaseDef, m_name)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableBaseDef));
	}

	DCString m_name;
};

struct SBuildingBlocks_StaticArrayDataBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StaticArrayDataBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataBase").GetHash();
		}
		return CStringHash(hashId);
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

	virtual void PostLoad() override {}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const {}

	virtual uint16 GetVariableCount() const;

	virtual uint16 GetArrayCount() const
	{
		return 0;
	}

	virtual bool HasDuplicates() const
	{
		return false;
	}

	virtual size_t GetArraySize() const
	{
		return 0;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataBaseDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_StaticArrayDataBaseDef, m_name)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataBaseDef));
	}

	DCString m_name;
};

struct SBuildingBlocks_StaticArrayEntryDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StaticArrayEntryDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayEntry";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayEntry").GetHash();
		}
		return CStringHash(hashId);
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

	virtual void PostLoad() override {}

	void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const;

	uint16 GetVariableCount() const;
	uint16 GetArrayCount() const;
	bool HasDuplicates() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayEntryDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StaticArrayDataBaseDef>>>("structureVariables", offsetof(SBuildingBlocks_StaticArrayEntryDef, m_structureVariables)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayEntryDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_StaticArrayDataBaseDef>> m_structureVariables;
};

struct SBuildingBlocks_StaticVariableBooleanDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableBoolean";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableBoolean").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableBooleanDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<bool>("value", offsetof(SBuildingBlocks_StaticVariableBooleanDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableBooleanDef));
	}

	bool m_value = false;
};

struct SBuildingBlocks_StaticVariableIntegerDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableIntegerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableInteger";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableInteger").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableIntegerDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<int64>("value", offsetof(SBuildingBlocks_StaticVariableIntegerDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableIntegerDef));
	}

	int64 m_value = 0;
};

struct SBuildingBlocks_StaticVariableNumberDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableNumber").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableNumberDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBuildingBlocks_StaticVariableNumberDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableNumberDef));
	}

	float m_value = 0.0f;
};

struct SBuildingBlocks_StaticVariableStringDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableStringDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableString";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableString").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableStringDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("value", offsetof(SBuildingBlocks_StaticVariableStringDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableStringDef));
	}

	DCString m_value;
};

struct SBuildingBlocks_StaticVariableLocalizationDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableLocalizationDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableLocalization";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableLocalization").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableLocalizationDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<CLocIdentifier>("value", offsetof(SBuildingBlocks_StaticVariableLocalizationDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableLocalizationDef));
	}

	CLocIdentifier m_value;
};

struct SBuildingBlocks_StaticVariableIntegerConstantDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableIntegerConstantDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableIntegerConstant";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableIntegerConstant").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableIntegerConstantDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBindingsIntegerConstants::Enum>("value", offsetof(SBuildingBlocks_StaticVariableIntegerConstantDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableIntegerConstantDef));
	}

	EBindingsIntegerConstants::Enum m_value = static_cast<EBindingsIntegerConstants::Enum>(0);
};

struct SBuildingBlocks_StaticVariableCanvasDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableCanvasDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableCanvas";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableCanvas").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableCanvasDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_CanvasDef>>("value", offsetof(SBuildingBlocks_StaticVariableCanvasDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableCanvasDef));
	}

	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_value;
};

struct SBuildingBlocks_StaticVariableFontStyleDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableFontStyleDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableFontStyle";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableFontStyle").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableFontStyleDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_FontStyle>>("value", offsetof(SBuildingBlocks_StaticVariableFontStyleDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableFontStyleDef));
	}

	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_value;
};

struct SBuildingBlocks_StaticVariableArrayDef : public SBuildingBlocks_StaticVariableBaseDef
{
	virtual ~SBuildingBlocks_StaticVariableArrayDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticVariableArray";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticVariableArray").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticVariableBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual uint16 GetVariableCount() const override;
	virtual uint16 GetArrayCount() const override;
	virtual bool HasDuplicates() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticVariableArrayDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_StaticArrayEntryDef>("value", offsetof(SBuildingBlocks_StaticVariableArrayDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticVariableBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticVariableArrayDef));
	}

	SBuildingBlocks_StaticArrayEntryDef m_value;
};

struct SBuildingBlocks_StaticArrayDataBooleanDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataBooleanDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataBoolean";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataBoolean").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return m_values.m_Count;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataBooleanDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<bool>>("values", offsetof(SBuildingBlocks_StaticArrayDataBooleanDef, m_values)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataBooleanDef));
	}

	DataCoreArray<bool> m_values;
};

struct SBuildingBlocks_StaticArrayDataIntegerDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataIntegerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataInteger";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataInteger").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return m_values.m_Count;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataIntegerDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<int64>>("values", offsetof(SBuildingBlocks_StaticArrayDataIntegerDef, m_values)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataIntegerDef));
	}

	DataCoreArray<int64> m_values;
};

struct SBuildingBlocks_StaticArrayDataNumberDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataNumberDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataNumber").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return m_values.m_Count;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataNumberDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<float>>("values", offsetof(SBuildingBlocks_StaticArrayDataNumberDef, m_values)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataNumberDef));
	}

	DataCoreArray<float> m_values;
};

struct SBuildingBlocks_StaticArrayDataStringDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataStringDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataString";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataString").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return m_values.m_Count;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataStringDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DCString>>("values", offsetof(SBuildingBlocks_StaticArrayDataStringDef, m_values)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataStringDef));
	}

	DataCoreArray<DCString> m_values;
};

struct SBuildingBlocks_StaticArrayDataLocalizationDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataLocalizationDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataLocalization";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataLocalization").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return m_values.m_Count;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataLocalizationDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<CLocIdentifier>>("values", offsetof(SBuildingBlocks_StaticArrayDataLocalizationDef, m_values)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataLocalizationDef));
	}

	DataCoreArray<CLocIdentifier> m_values;
};

struct SBuildingBlocks_StaticArrayDataArrayDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataArrayDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataArray";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataArray").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual uint16 GetVariableCount() const override;
	virtual uint16 GetArrayCount() const override;
	virtual bool HasDuplicates() const override;

	virtual size_t GetArraySize() const override
	{
		return m_values.m_Count;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataArrayDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_StaticArrayEntryDef>>("values", offsetof(SBuildingBlocks_StaticArrayDataArrayDef, m_values)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataArrayDef));
	}

	DataCoreArray<SBuildingBlocks_StaticArrayEntryDef> m_values;
};

struct SBuildingBlocks_StaticArrayDataIntegerRangeDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataIntegerRangeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataIntegerRange";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataIntegerRange").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return static_cast<size_t>(m_numElements);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataIntegerRangeDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<int>("numElements", offsetof(SBuildingBlocks_StaticArrayDataIntegerRangeDef, m_numElements)),
			SDataCoreFieldDesc::Create<int>("rangeStart", offsetof(SBuildingBlocks_StaticArrayDataIntegerRangeDef, m_rangeStart)),
			SDataCoreFieldDesc::Create<int>("rangeEnd", offsetof(SBuildingBlocks_StaticArrayDataIntegerRangeDef, m_rangeEnd)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataIntegerRangeDef));
	}

	int m_numElements = 0;
	int m_rangeStart = 0;
	int m_rangeEnd = 0;
};

struct SBuildingBlocks_StaticArrayDataNumberRangeRandomDef : public SBuildingBlocks_StaticArrayDataBaseDef
{
	virtual ~SBuildingBlocks_StaticArrayDataNumberRangeRandomDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StaticArrayDataNumberRangeRandom";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StaticArrayDataNumberRangeRandom").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StaticArrayDataBaseDef::TypeNameHash();
	}

	virtual void GetVariables(
		const std::shared_ptr<IBindingsRegistry>& rRegistry,
		const CBindingsURL& rArrayNamespaceURL,
		cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>& rVariableStorage,
		std::vector<CBindingsLinearContainer>& rArrayStorage,
		size_t fixedCount,
		TComponentPtr<const IComponent>& targetPtr) const override;

	virtual size_t GetArraySize() const override
	{
		return static_cast<size_t>(m_numElements);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StaticArrayDataNumberRangeRandomDef> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			SDataCoreFieldDesc::Create<int>("numElements", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_numElements)),
			SDataCoreFieldDesc::Create<float>("rangeStart", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_rangeStart)),
			SDataCoreFieldDesc::Create<float>("rangeEnd", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_rangeEnd)),
			SDataCoreFieldDesc::Create<int>("randomSeed", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_randomSeed)),
			SDataCoreFieldDesc::Create<float>("randomVariance", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_randomVariance)),
			SDataCoreFieldDesc::Create<float>("falloff", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_falloff)),
			SDataCoreFieldDesc::Create<bool>("allowOverlap", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_allowOverlap)),
			SDataCoreFieldDesc::Create<bool>("allowOutsideRange", offsetof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef, m_allowOutsideRange)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_StaticArrayDataBase", bDoPostLoad, sizeof(SBuildingBlocks_StaticArrayDataNumberRangeRandomDef));
	}

	int m_numElements = 0;
	float m_rangeStart = 0.0f;
	float m_rangeEnd = 0.0f;
	int m_randomSeed = 0;
	float m_randomVariance = 0.0f;
	float m_falloff = 0.0f;
	bool m_allowOverlap = false;
	bool m_allowOutsideRange = false;
};
