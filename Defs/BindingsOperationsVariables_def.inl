#pragma once

#include "BindingsDynamicURL.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BindingsOperationsTypeBases_def.inl"
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>

class CBindingsURL;

struct SBindingsOperations_PathBaseDef : public IDataCoreStructure
{
	virtual ~SBindingsOperations_PathBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsPathBase";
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

	virtual const char* GetValue() const;
	virtual EBindingsPathMethod GetMethod() const;
};

struct SBindingsOperations_PathStructureDef : public SBindingsOperations_PathBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsPathStructure";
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
		return SBindingsOperations_PathBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_PathBaseDef::TypeNameHash();
	}

	DCString m_name;
};

struct SBindingsOperations_PathArrayIndexNumberDef : public SBindingsOperations_PathBaseDef
{
	uint16 m_index = 0;
	CryStringT<char> m_value;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsPathArrayIndexNumber";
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
		return SBindingsOperations_PathBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_PathBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* GetValue() const override;

	virtual EBindingsPathMethod GetMethod() const override
	{
		return ePM_StaticValue;
	}
};

void BindingsOperations_CreateStaticBinding(
	const DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>>& path,
	const DCString& bindingName,
	CryStringT<char>& rOUT_fullPath);

bool BindingsOperations_BuildDynamicURL(
	const DCString& bindingName,
	const DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>>& path,
	bool inheritsNamespace,
	const CBindingsURL& rNamespaceURL,
	CBindingsDynamicURL& rOUT_dynamicURL);

void BindingsOperations_ModifyInheritsNamespaceByPath(
	const DCString& bindingName,
	const CryStringT<char>& fullPath,
	bool& rOUT_inheritsNamespace,
	const char*& rOUT_pBindingName);

struct SBindingsOperations_BooleanVariableDef : public SBindingsOperations_BooleanBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_BooleanVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanVariable";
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
		return SBindingsOperations_BooleanBaseDef::TypeName();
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_IntegerVariableDef : public SBindingsOperations_IntegerBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_IntegerVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerVariable";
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
		return SBindingsOperations_IntegerBaseDef::TypeName();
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_NumberVariableDef : public SBindingsOperations_NumberBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_NumberVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberVariable";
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
		return SBindingsOperations_NumberBaseDef::TypeName();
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_StringVariableDef : public SBindingsOperations_StringBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_StringVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringVariable";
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
		return SBindingsOperations_StringBaseDef::TypeName();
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_LocalizationVariableDef : public SBindingsOperations_LocalizationBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_LocalizationVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedVariable";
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
		return SBindingsOperations_LocalizationBaseDef::TypeName();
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_VectorVariableDef : public SBindingsOperations_VectorBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_VectorVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsVectorVariable";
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_RotationVariableDef : public SBindingsOperations_RotationBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_RotationVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsRotationVariable";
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
		return SBindingsOperations_RotationBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_RotationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_TransformVariableDef : public SBindingsOperations_TransformBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_TransformVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTransformVariable";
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_IntegerTimestampDef : public SBindingsOperations_IntegerBaseDef
{
	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;

	SBindingsOperations_IntegerTimestampDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerTimestamp";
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
		return SBindingsOperations_IntegerBaseDef::TypeName();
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
		BindingsOperations_CreateStaticBinding(m_path, m_bindingName, m_fullPath);
		BindingsOperations_ModifyInheritsNamespaceByPath(m_bindingName, m_fullPath, m_inheritsNamespace, m_pBindingName);
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOUT_dynamicURL, const CBindingsURL& rNamespaceURL) const override
	{
		return BindingsOperations_BuildDynamicURL(m_bindingName, m_path, m_inheritsNamespace, rNamespaceURL, rOUT_dynamicURL);
	}

	virtual const char* BindingGetName() const override
	{
		CRY_ASSERT(m_pBindingName != nullptr);
		return m_pBindingName;
	}

	virtual bool BindingIsTimeStamp() const override
	{
		return true;
	}

	virtual bool BindingIsPulled() const override
	{
		return m_isPulled;
	}

	virtual bool BindingIsWatched() const override
	{
		return m_isWatched;
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_inheritsNamespace;
	}
};

struct SBindingsOperations_ListIndexDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_ListIndexDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsListIndex";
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
		return SBindingsOperations_IntegerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual const char* BindingGetName() const override
	{
		return "__listindex__";
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return true;
	}
};

struct SBindingsOperations_BuiltInNumberVariableDef : public SBindingsOperations_NumberBaseDef
{
	EBuildingBlocks_BuiltInVariablesTypeNumber::Enum m_variableType = static_cast<EBuildingBlocks_BuiltInVariablesTypeNumber::Enum>(0);

	SBindingsOperations_BuiltInNumberVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberBuiltInVariable";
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
		return SBindingsOperations_NumberBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual const char* BindingGetName() const override
	{
		switch (static_cast<int>(m_variableType))
		{
		case 0:
			return "timerseconds";
		case 1:
			return "cameradistance";
		case 2:
			return "aspectratio";
		default:
			return "";
		}
	}
};

struct SBindingsOperations_BuiltInIntegerVariableDef : public SBindingsOperations_IntegerBaseDef
{
	EBuildingBlocks_BuiltInVariablesTypeInteger::Enum m_variableType = static_cast<EBuildingBlocks_BuiltInVariablesTypeInteger::Enum>(0);

	SBindingsOperations_BuiltInIntegerVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerBuiltInVariable";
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
		return SBindingsOperations_IntegerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual bool BindingInheritsNamespace() const override
	{
		return m_variableType == EBuildingBlocks_BuiltInVariablesTypeInteger::ListIndex;
	}

	virtual const char* BindingGetName() const override
	{
		switch (m_variableType)
		{
		case 0:
			return "servertime";
		case EBuildingBlocks_BuiltInVariablesTypeInteger::ListIndex:
			return "__listindex__";
		default:
			return "";
		}
	}
};
