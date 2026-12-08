#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>

class CBuildingBlocks_CanvasSceneNode;

struct SBuildingBlocks_ComponentParameterInputBaseDef : public IDataCoreStructure
{
	EBuildingBlocksComponentParameter::Enum m_parameter = EBuildingBlocksComponentParameter::UNDEFINED;

	virtual ~SBuildingBlocks_ComponentParameterInputBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputBase";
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

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const {}
};

struct SBuildingBlocks_ComponentParameterInputBooleanDef : public SBuildingBlocks_ComponentParameterInputBaseDef
{
	bool m_value = false;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputBoolean";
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
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeNameHash();
	}

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_ComponentParameterInputIntegerDef : public SBuildingBlocks_ComponentParameterInputBaseDef
{
	int64 m_value = 0;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputInteger";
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
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeNameHash();
	}

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_ComponentParameterInputNumberDef : public SBuildingBlocks_ComponentParameterInputBaseDef
{
	float m_value = 0.0f;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputNumber";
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
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeNameHash();
	}

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_ComponentParameterInputStringDef : public SBuildingBlocks_ComponentParameterInputBaseDef
{
	DCString m_value;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputString";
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
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeNameHash();
	}

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_ComponentParameterInputLocalizationDef : public SBuildingBlocks_ComponentParameterInputBaseDef
{
	CLocIdentifier m_value;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputLocalization";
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
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeNameHash();
	}

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_ComponentParameterInputColorDef : public SBuildingBlocks_ComponentParameterInputBaseDef
{
	SSrgba8Def m_value;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentParameterInputColor";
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
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ComponentParameterInputBaseDef::TypeNameHash();
	}

	virtual void InitializeInputValue(CBuildingBlocks_CanvasSceneNode& rSceneNode) const override;
};
